#include "ComplexPlane.h"

#include <algorithm>
#include <filesystem>
#include <iostream>
#include <sstream>
#include <string>

int main()
{
    constexpr int panelHeight = 144;
    const sf::VideoMode desktop = sf::VideoMode::getDesktopMode();
    const int side = std::min({900, static_cast<int>(desktop.width) - 24,
                               static_cast<int>(desktop.height) - panelHeight - 64});
    if (side < 360)
    {
        std::cerr << "The Mandelbrot viewer needs a larger desktop resolution.\n";
        return 1;
    }

    sf::RenderWindow window(sf::VideoMode(side, side + panelHeight), "Mandelbrot Explorer",
                            sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);

    // Draw the square plane below the controls without stretching the points.
    sf::View planeView(sf::FloatRect(0, 0, side, side));
    const float panelFraction = static_cast<float>(panelHeight) / (side + panelHeight);
    planeView.setViewport({0.f, panelFraction, 1.f, 1.f - panelFraction});
    ComplexPlane plane(side, side);

    sf::Font font;
    const char* fontPaths[] = {
        "/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf",
        "/usr/share/fonts/truetype/liberation2/LiberationMono-Regular.ttf",
        "/usr/share/fonts/truetype/liberation/LiberationMono-Regular.ttf"
    };
    bool fontLoaded = false;
    for (const auto* path : fontPaths)
    {
        if (std::filesystem::exists(path) && font.loadFromFile(path))
        {
            fontLoaded = true;
            break;
        }
    }
    if (!fontLoaded)
    {
        std::cerr << "Install fonts-dejavu-core to display the controls.\n";
        return 1;
    }

    const sf::Color textColor(222, 234, 246);
    const sf::Color accentColor(135, 224, 213);

    sf::Text status("", font, 14);
    status.setPosition(12, 7);
    status.setFillColor(textColor);

    sf::Text instructions("Left zoom in | Right zoom out | Esc exit", font, 13);
    instructions.setPosition(12, 64);
    instructions.setFillColor(accentColor);

    sf::Text inputLabel("Enter real, imaginary, width (space separated)", font, 12);
    inputLabel.setPosition(12, 88);
    inputLabel.setFillColor(textColor);

    sf::RectangleShape inputBox({static_cast<float>(side - 90), 25.f});
    inputBox.setPosition(12, 108);
    inputBox.setOutlineThickness(1.f);

    sf::Text inputText("", font, 14);
    inputText.setPosition(17, 111);
    inputText.setFillColor(textColor);

    sf::RectangleShape nextButton({56.f, 25.f});
    nextButton.setPosition(static_cast<float>(side - 68), 108);
    nextButton.setFillColor(accentColor);

    sf::Text nextLabel("Next", font, 14);
    nextLabel.setPosition(static_cast<float>(side - 57), 111);
    nextLabel.setFillColor(sf::Color(14, 27, 39));

    std::string input = "0 0 4";
    bool editing = false;
    bool invalidInput = false;
    const auto applyView = [&]
    {
        std::istringstream values(input);
        double real, imaginary, width;
        char extra;
        invalidInput = !(values >> real >> imaginary >> width)
                       || static_cast<bool>(values >> extra)
                       || !plane.setView(real, imaginary, width);
        editing = invalidInput;
    };

    while (window.isOpen())
    {
        sf::Event event{};
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed
                || (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape))
                window.close();
            else if (event.type == sf::Event::MouseButtonPressed)
            {
                const sf::Vector2i pixel(event.mouseButton.x, event.mouseButton.y);
                const sf::Vector2f pointer(static_cast<float>(pixel.x), static_cast<float>(pixel.y));
                const auto button = event.mouseButton.button;
                if (pixel.y >= panelHeight && pixel.y < panelHeight + side
                    && pixel.x >= 0 && pixel.x < side
                    && (button == sf::Mouse::Left || button == sf::Mouse::Right))
                {
                    editing = false;
                    invalidInput = false;
                    // Read the clicked coordinate in the old view before changing the scale.
                    plane.setCenter({pixel.x, pixel.y - panelHeight});
                    if (button == sf::Mouse::Left)
                        plane.zoomIn();
                    else
                        plane.zoomOut();
                }
                else if (button == sf::Mouse::Left && nextButton.getGlobalBounds().contains(pointer))
                    applyView();
                else if (button == sf::Mouse::Left)
                    editing = inputBox.getGlobalBounds().contains(pointer);
            }
            else if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Tab)
                editing = !editing;
            else if (editing && event.type == sf::Event::KeyPressed
                     && event.key.code == sf::Keyboard::Enter)
                applyView();
            else if (editing && event.type == sf::Event::KeyPressed && event.key.control
                     && event.key.code == sf::Keyboard::A)
                input.clear();
            else if (editing && event.type == sf::Event::TextEntered)
            {
                const auto character = event.text.unicode;
                const auto capacity = static_cast<std::size_t>((side - 104) / 9);
                if (character == 8 && !input.empty())
                    input.pop_back();
                if (character >= 32 && character <= 126 && input.size() < capacity)
                    input += static_cast<char>(character);
            }
        }
        if (!window.isOpen())
            break;

        const sf::Vector2i mousePixel = sf::Mouse::getPosition(window);
        if (mousePixel.x >= 0 && mousePixel.x < side
            && mousePixel.y >= panelHeight && mousePixel.y < panelHeight + side)
            plane.setMouseLocation({mousePixel.x, mousePixel.y - panelHeight});
        else
            plane.clearMouseLocation();

        plane.updateRender();
        plane.loadText(status);
        const float statusWidth = status.getLocalBounds().width;
        const float statusScale = std::min(1.f, (side - 24.f) / statusWidth);
        status.setScale(statusScale, 1.f);
        inputLabel.setString(invalidInput ? "Enter three numbers. Width: 1e-12 to 1e6."
                                         : "Enter real, imaginary, width (space separated)");
        inputBox.setFillColor(sf::Color(28, 43, 61));
        inputBox.setOutlineColor(editing ? accentColor : sf::Color(84, 107, 130));
        inputText.setString(input + (editing ? "_" : ""));

        window.clear(sf::Color(14, 27, 39));
        window.setView(planeView);
        window.draw(plane);
        window.setView(window.getDefaultView());
        window.draw(status);
        window.draw(instructions);
        window.draw(inputLabel);
        window.draw(inputBox);
        window.draw(inputText);
        window.draw(nextButton);
        window.draw(nextLabel);
        window.display();
    }
}
