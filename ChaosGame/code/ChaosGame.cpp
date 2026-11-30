#include <SFML/Graphics.hpp>
#include <array>
#include <cstddef>
#include <iostream>
#include <random>
#include <string>
#include <vector>

int main()
{
    constexpr std::size_t pointsPerFrame = 2000;
    constexpr std::size_t maxPoints = 150000;
    constexpr std::array<float, 8> ratios{
        0.5f, 0.5f, 0.618f, 2.0f / 3.0f, 0.692f, 0.707f, 0.742f, 0.764f
    };

    sf::Font font;
    if (!font.loadFromFile("fonts/DejaVuSans.ttf"))
    {
        std::cerr << "Start the game from the ChaosGame folder to load its font.\n";
        return 1;
    }

    sf::RenderWindow window(sf::VideoMode(1000, 700), "Chaos Game",
                            sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);

    sf::Text instructions("", font, 22);
    instructions.setPosition(20.0f, 14.0f);
    sf::Text controls("3-9: choose vertex count   0: choose 10   R: reset   Esc: quit",
                      font, 15);
    controls.setPosition(20.0f, 47.0f);
    controls.setFillColor(sf::Color(174, 190, 210));

    sf::RectangleShape instructionBand(sf::Vector2f(1000.0f, 76.0f));
    instructionBand.setFillColor(sf::Color(26, 37, 56));

    sf::CircleShape marker(5.0f);
    marker.setOrigin(5.0f, 5.0f);
    marker.setFillColor(sf::Color(255, 190, 105));

    std::vector<sf::Vector2f> vertices;
    std::vector<sf::Vertex> points;
    vertices.reserve(10);
    points.reserve(maxPoints);

    int vertexCount = 3;
    int previousVertex = -1;
    std::mt19937 randomEngine{std::random_device{}()};
    const sf::Color pointColor(116, 231, 208);

    while (window.isOpen())
    {
        // Store the clicked positions before generating any points.
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed ||
                (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape))
            {
                window.close();
                break;
            }

            if (event.type == sf::Event::KeyPressed)
            {
                const auto key = event.key.code;
                const bool numberSelected = key == sf::Keyboard::Num0 ||
                    (key >= sf::Keyboard::Num3 && key <= sf::Keyboard::Num9);
                if (numberSelected || key == sf::Keyboard::R)
                {
                    if (numberSelected)
                    {
                        vertexCount = key == sf::Keyboard::Num0 ? 10 : key - sf::Keyboard::Num0;
                    }
                    vertices.clear();
                    points.clear();
                    previousVertex = -1;
                }
            }

            if (event.type == sf::Event::MouseButtonPressed &&
                event.mouseButton.button == sf::Mouse::Left)
            {
                const sf::Vector2f click = window.mapPixelToCoords(
                    sf::Vector2i(event.mouseButton.x, event.mouseButton.y));

                if (vertices.size() < static_cast<std::size_t>(vertexCount))
                {
                    vertices.push_back(click);
                }
                else if (points.empty())
                {
                    points.emplace_back(click, sf::Color::White);
                }
            }
        }

        if (!window.isOpen())
        {
            break;
        }

        if (!points.empty() && points.size() < maxPoints)
        {
            const float ratio = ratios[vertexCount - 3];
            const bool skipPrevious = vertexCount > 3;
            std::uniform_int_distribution<int> anyVertex(0, vertexCount - 1);
            std::uniform_int_distribution<int> otherVertex(0, vertexCount - 2);

            for (std::size_t i = 0; i < pointsPerFrame && points.size() < maxPoints; ++i)
            {
                int chosenVertex;
                if (skipPrevious && previousVertex >= 0)
                {
                    // Draw uniformly from all indices except the previous one.
                    chosenVertex = otherVertex(randomEngine);
                    if (chosenVertex >= previousVertex)
                    {
                        ++chosenVertex;
                    }
                }
                else
                {
                    chosenVertex = anyVertex(randomEngine);
                }

                const sf::Vector2f current = points.back().position;
                const sf::Vector2f next = current + (vertices[chosenVertex] - current) * ratio;
                points.emplace_back(next, pointColor);
                previousVertex = chosenVertex;
            }
        }

        const std::string mode = vertexCount == 3 ? "Triangle" : std::to_string(vertexCount) + "-vertex polygon";
        if (vertices.size() < static_cast<std::size_t>(vertexCount))
        {
            instructions.setString(mode + " | Click vertex " +
                std::to_string(vertices.size() + 1) + " of " + std::to_string(vertexCount));
        }
        else if (points.empty())
        {
            instructions.setString(mode + " | Click anywhere to choose the starting point");
        }
        else
        {
            instructions.setString(mode + " | " + std::to_string(points.size() - 1) +
                                   " points generated");
        }

        window.clear(sf::Color(12, 20, 34));
        window.draw(instructionBand);
        if (!points.empty())
        {
            // Send the entire point vector to SFML in one draw call.
            window.draw(points.data(), points.size(), sf::Points);
        }
        for (const sf::Vector2f& vertex : vertices)
        {
            marker.setPosition(vertex);
            window.draw(marker);
        }
        window.draw(instructions);
        window.draw(controls);
        window.display();
    }
}
