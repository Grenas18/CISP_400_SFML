#include "Engine.h"
#include <cstdlib>
#include <ctime>

Engine::Engine()
{
    srand(static_cast<unsigned>(time(nullptr)));
    m_Window.create(VideoMode(960, 600), "Particles | Left click to launch | Esc to exit",
                    Style::Titlebar | Style::Close);
    m_Window.setFramerateLimit(60);
}

void Engine::run()
{
    Clock clock;
    cout << "Starting Particle unit tests..." << endl;
    Particle p(m_Window, 4, { (int)m_Window.getSize().x / 2, (int)m_Window.getSize().y / 2 });
    p.unitTests();
    cout << "Unit tests complete.  Starting engine..." << endl;

    while (m_Window.isOpen())
    {
        float dt = clock.restart().asSeconds();
        input();
        if (!m_Window.isOpen()) break;
        update(dt);
        draw();
    }
}

void Engine::input()
{
    Event event;
    while (m_Window.pollEvent(event))
    {
        if (event.type == Event::Closed ||
            (event.type == Event::KeyPressed && event.key.code == Keyboard::Escape))
        {
            m_Window.close();
            return;
        }
        if (event.type == Event::MouseButtonPressed && event.mouseButton.button == Mouse::Left)
        {
            Vector2i click(event.mouseButton.x, event.mouseButton.y);
            for (int i = 0; i < 5; ++i)
                m_particles.emplace_back(m_Window, 25 + rand() % 26, click);
        }
    }
}

void Engine::update(float dtAsSeconds)
{
    for (auto it = m_particles.begin(); it != m_particles.end(); )
    {
        if (it->getTTL() > 0) it->update(dtAsSeconds);
        if (it->getTTL() <= 0)
            it = m_particles.erase(it);
        else
            ++it;
    }
}

void Engine::draw()
{
    m_Window.clear(Color(9, 12, 30));
    for (const Particle& particle : m_particles)
        m_Window.draw(particle);
    m_Window.display();
}
