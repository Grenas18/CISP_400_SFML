#ifndef COMPLEX_PLANE_H
#define COMPLEX_PLANE_H

#include <SFML/Graphics.hpp>
#include <cstddef>

constexpr unsigned int MAX_ITER = 64;
constexpr double BASE_WIDTH = 4.0;
constexpr double BASE_HEIGHT = 4.0;
constexpr double BASE_ZOOM = 0.5;

enum class State { CALCULATING, DISPLAYING };

class ComplexPlane : public sf::Drawable
{
public:
    ComplexPlane(int pixelWidth, int pixelHeight);

    void updateRender();
    void zoomIn();
    void zoomOut();
    void setCenter(sf::Vector2i mousePixel);
    bool setView(double real, double imaginary, double width);
    void setMouseLocation(sf::Vector2i mousePixel);
    void clearMouseLocation();
    void loadText(sf::Text& text) const;

private:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
    void setPlaneSize(double width);
    sf::Vector2<double> mapPixelToCoords(sf::Vector2i pixel) const;
    static std::size_t countIterations(sf::Vector2<double> coord);
    static void iterationsToRGB(std::size_t count, sf::Uint8& red,
                                sf::Uint8& green, sf::Uint8& blue);

    sf::Vector2i m_pixelSize;
    double m_aspectRatio;
    sf::Vector2<double> m_planeCenter{0.0, 0.0};
    sf::Vector2<double> m_planeSize;
    sf::Vector2i m_mousePixel;
    bool m_mouseOnPlane = false;
    State m_state = State::CALCULATING;
    sf::VertexArray m_vertices;
};

#endif
