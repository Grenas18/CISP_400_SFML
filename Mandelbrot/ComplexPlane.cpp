#include "ComplexPlane.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <thread>
#include <vector>

namespace
{
constexpr double MIN_WIDTH = 1e-12;
constexpr double MAX_WIDTH = 1e6;
}

ComplexPlane::ComplexPlane(int pixelWidth, int pixelHeight)
    : m_pixelSize(pixelWidth, pixelHeight),
      m_aspectRatio(static_cast<double>(pixelHeight) / pixelWidth),
      m_planeSize(BASE_WIDTH, BASE_HEIGHT * m_aspectRatio),
      m_vertices(sf::Points, static_cast<std::size_t>(pixelWidth) * pixelHeight)
{
    for (int y = 0; y < pixelHeight; ++y)
    {
        for (int x = 0; x < pixelWidth; ++x)
        {
            const auto index = static_cast<std::size_t>(y) * pixelWidth + x;
            m_vertices[index].position = {static_cast<float>(x), static_cast<float>(y)};
        }
    }
}

void ComplexPlane::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
    target.draw(m_vertices, states);
}

sf::Vector2<double> ComplexPlane::mapPixelToCoords(sf::Vector2i pixel) const
{
    const double x = static_cast<double>(pixel.x) / m_pixelSize.x - 0.5;
    // Screen y increases downward, so invert it for the imaginary axis.
    const double y = 0.5 - static_cast<double>(pixel.y) / m_pixelSize.y;
    return {m_planeCenter.x + x * m_planeSize.x, m_planeCenter.y + y * m_planeSize.y};
}

std::size_t ComplexPlane::countIterations(sf::Vector2<double> coord)
{
    double real = 0.0;
    double imaginary = 0.0;
    for (std::size_t step = 1; step <= MAX_ITER; ++step)
    {
        const double nextReal = real * real - imaginary * imaginary + coord.x;
        imaginary = 2.0 * real * imaginary + coord.y;
        real = nextReal;
        if (real * real + imaginary * imaginary > 4.0)
            return step;
    }

    // Reserve a separate value for points that never escaped within the limit.
    return MAX_ITER + 1;
}

void ComplexPlane::iterationsToRGB(std::size_t count, sf::Uint8& red,
                                  sf::Uint8& green, sf::Uint8& blue)
{
    if (count > MAX_ITER)
    {
        red = green = blue = 0;
        return;
    }

    // Blend from midnight blue through teal and gold to warm coral.
    static const std::array<sf::Color, 5> palette{{
        {12, 20, 53}, {32, 70, 134}, {42, 201, 186}, {251, 216, 130}, {255, 104, 82}
    }};
    const double position = std::sqrt(static_cast<double>(count - 1) / MAX_ITER)
                            * (palette.size() - 1);
    const auto index = static_cast<std::size_t>(position);
    const double fraction = position - index;
    const auto blend = [fraction](sf::Uint8 start, sf::Uint8 end)
    {
        return static_cast<sf::Uint8>(std::lround(start + (end - start) * fraction));
    };
    red = blend(palette[index].r, palette[index + 1].r);
    green = blend(palette[index].g, palette[index + 1].g);
    blue = blend(palette[index].b, palette[index + 1].b);
}

void ComplexPlane::updateRender()
{
    if (m_state == State::DISPLAYING)
        return;

    const unsigned int available = std::max(1u, std::thread::hardware_concurrency());
    const int workerCount = static_cast<int>(
        std::min({available, 8u, static_cast<unsigned int>(m_pixelSize.y)}));
    sf::Vertex* const pixels = &m_vertices[0];
    const auto renderRows = [this, pixels, workerCount](int firstRow)
    {
        // Interleave rows so workers share the expensive parts of the image.
        for (int y = firstRow; y < m_pixelSize.y; y += workerCount)
        {
            for (int x = 0; x < m_pixelSize.x; ++x)
            {
                const auto index = static_cast<std::size_t>(y) * m_pixelSize.x + x;
                const auto count = countIterations(mapPixelToCoords({x, y}));
                sf::Uint8 red, green, blue;
                iterationsToRGB(count, red, green, blue);
                pixels[index].color = {red, green, blue};
            }
        }
    };

    std::vector<std::jthread> workers;
    workers.reserve(workerCount - 1);
    for (int row = 1; row < workerCount; ++row)
        workers.emplace_back(renderRows, row);
    renderRows(0);
    for (auto& worker : workers)
        worker.join();

    m_state = State::DISPLAYING;
}

void ComplexPlane::setPlaneSize(double width)
{
    m_planeSize = {width, width * m_aspectRatio};
    m_state = State::CALCULATING;
}

void ComplexPlane::zoomIn()
{
    setPlaneSize(std::max(MIN_WIDTH, m_planeSize.x * BASE_ZOOM));
}

void ComplexPlane::zoomOut()
{
    setPlaneSize(std::min(MAX_WIDTH, m_planeSize.x / BASE_ZOOM));
}

void ComplexPlane::setCenter(sf::Vector2i mousePixel)
{
    m_planeCenter = mapPixelToCoords(mousePixel);
    m_state = State::CALCULATING;
}

bool ComplexPlane::setView(double real, double imaginary, double width)
{
    if (!std::isfinite(real) || !std::isfinite(imaginary) || !std::isfinite(width)
        || width < MIN_WIDTH || width > MAX_WIDTH)
        return false;

    m_planeCenter = {real, imaginary};
    setPlaneSize(width);
    return true;
}

void ComplexPlane::setMouseLocation(sf::Vector2i mousePixel)
{
    m_mousePixel = mousePixel;
    m_mouseOnPlane = true;
}

void ComplexPlane::clearMouseLocation()
{
    m_mouseOnPlane = false;
}

void ComplexPlane::loadText(sf::Text& text) const
{
    std::ostringstream out;
    out << std::setprecision(13)
        << "Center (" << m_planeCenter.x << ", " << m_planeCenter.y << ")\n";
    if (m_mouseOnPlane)
    {
        const auto mouse = mapPixelToCoords(m_mousePixel);
        out << "Cursor (" << mouse.x << ", " << mouse.y << ')';
    }
    else
    {
        out << "Cursor outside the plot";
    }
    out << "\nSize " << m_planeSize.x << " x " << m_planeSize.y;
    text.setString(out.str());
}
