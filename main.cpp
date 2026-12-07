#include <SFML/Graphics.hpp>

#include <algorithm>
#include <filesystem>
#include <format>
#include <iostream>
#include <optional>
#include <string>
#include <vector>

#include "Solar_System.h"

namespace
{
    constexpr unsigned WINDOW_SIZE  = 1000;   // square window, 2x2 grid of 500px panels
    constexpr float    WORLD_SIZE   = 12.0f;  // AU visible across each panel
    constexpr std::size_t TRAIL_LEN = 600;    // points kept per trail

    // Simulation y is "up", screen y is "down", so flip it.
    sf::Vector2f to_world(const Vec3& p)
    {
        return {static_cast<float>(p.x), static_cast<float>(-p.y)};
    }

    void push_trail(std::vector<sf::Vertex>& trail, const Vec3& p, sf::Color colour)
    {
        trail.push_back(sf::Vertex{to_world(p), colour});
        if (trail.size() > TRAIL_LEN)
            trail.erase(trail.begin());
    }

    void draw_body(sf::RenderWindow& window, sf::Vector2f pos, float radius, sf::Color colour)
    {
        sf::CircleShape shape(radius);
        shape.setOrigin({radius, radius});
        shape.setPosition(pos);
        shape.setFillColor(colour);
        window.draw(shape);
    }

    struct Panel
    {
        Solar_System system;
        sf::View view;
        std::vector<sf::Vertex> earth_trail;
        std::vector<sf::Vertex> jupiter_trail;

        Panel(Solar_System sys, int index)
            : system(std::move(sys)),
              view(sf::Vector2f{0.f, 0.f}, sf::Vector2f{WORLD_SIZE, WORLD_SIZE})
        {
            const float x = (index % 2) * 0.5f;
            const float y = (index / 2) * 0.5f;
            view.setViewport(sf::FloatRect({x, y}, {0.5f, 0.5f}));
        }

        void step()
        {
            system.update();
            push_trail(earth_trail,   system.get_Earth_pos(),   sf::Color(80, 160, 255));
            push_trail(jupiter_trail, system.get_Jupiter_pos(), sf::Color(230, 170, 90));
        }
    };
}

int main()
{
    const double M_Sun     = 1.0;
    const double M_Jupiter = 9.54588e-4;
    const double M_Earth   = 3.00270e-6;

    // Panels, left-to-right / top-to-bottom: Jupiter x1, x10, x100, x1000
    // (logging disabled: we only need the current state, not the full history)
    std::vector<Panel> panels;
    panels.reserve(4);
    const double multipliers[4] = {1.0, 10.0, 100.0, 1000.0};
    for (int i = 0; i < 4; i++)
        panels.emplace_back(Solar_System(M_Sun, M_Jupiter * multipliers[i], M_Earth, 0.0, false), i);

    sf::RenderWindow window(sf::VideoMode({WINDOW_SIZE, WINDOW_SIZE}), "Sun / Earth / Jupiter");
    window.setFramerateLimit(60);

    // Font for labels (macOS system fonts)
    sf::Font font;
    const char* font_paths[] = {
        "/System/Library/Fonts/Supplemental/Arial.ttf",
        "/System/Library/Fonts/Helvetica.ttc"
    };
    bool have_font = false;
    for (const char* path : font_paths)
    {
        if (font.openFromFile(path)) { have_font = true; break; }
    }
    if (!have_font)
        std::cerr << "Could not load a font; labels will be hidden.\n";

    const char* labels[4] = {"Jupiter x1", "Jupiter x10", "Jupiter x100", "Jupiter x1000"};

    int  steps_per_frame = 5;   // dt = 0.01 yr per step
    bool paused = false;

    // GIF recording: press G to toggle, frames are saved to ./frames
    bool recording = false;
    int  frame_count = 0;
    std::filesystem::create_directories("frames");

    std::cout << "Panels: Jupiter x1 (top-left), x10 (top-right), x100 (bottom-left), x1000 (bottom-right)\n"
                 "Controls: Space = pause, Up/Down = speed, R = reset, G = record frames, Esc = quit\n";

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
            else if (const auto* key = event->getIf<sf::Event::KeyPressed>())
            {
                switch (key->code)
                {
                    case sf::Keyboard::Key::Escape: window.close(); break;
                    case sf::Keyboard::Key::Space:  paused = !paused; break;
                    case sf::Keyboard::Key::Up:     steps_per_frame = std::min(steps_per_frame * 2, 640); break;
                    case sf::Keyboard::Key::Down:   steps_per_frame = std::max(steps_per_frame / 2, 1); break;
                    case sf::Keyboard::Key::G:
                        recording = !recording;
                        std::cout << (recording ? "Recording...\n" : "Stopped.\n");
                        break;
                    case sf::Keyboard::Key::R:
                        for (int i = 0; i < 4; i++)
                        {
                            panels[i].system = Solar_System(M_Sun, M_Jupiter * multipliers[i], M_Earth, 0.0, false);
                            panels[i].earth_trail.clear();
                            panels[i].jupiter_trail.clear();
                        }
                        break;
                    default: break;
                }
            }
        }

        if (!paused)
        {
            for (auto& panel : panels)
                for (int s = 0; s < steps_per_frame; s++)
                    panel.step();
        }

        window.clear(sf::Color(8, 8, 18));

        for (auto& panel : panels)
        {
            window.setView(panel.view);

            if (!panel.earth_trail.empty())
                window.draw(panel.earth_trail.data(), panel.earth_trail.size(), sf::PrimitiveType::LineStrip);
            if (!panel.jupiter_trail.empty())
                window.draw(panel.jupiter_trail.data(), panel.jupiter_trail.size(), sf::PrimitiveType::LineStrip);

            draw_body(window, {0.f, 0.f}, 0.18f, sf::Color(255, 220, 80));                               // Sun
            draw_body(window, to_world(panel.system.get_Earth_pos()),   0.08f, sf::Color(80, 160, 255)); // Earth
            draw_body(window, to_world(panel.system.get_Jupiter_pos()), 0.14f, sf::Color(230, 170, 90)); // Jupiter
        }

        // Panel dividers
        window.setView(window.getDefaultView());
        sf::RectangleShape vline({2.f, static_cast<float>(WINDOW_SIZE)});
        vline.setPosition({WINDOW_SIZE / 2.f - 1.f, 0.f});
        vline.setFillColor(sf::Color(90, 90, 110));
        sf::RectangleShape hline({static_cast<float>(WINDOW_SIZE), 2.f});
        hline.setPosition({0.f, WINDOW_SIZE / 2.f - 1.f});
        hline.setFillColor(sf::Color(90, 90, 110));
        window.draw(vline);
        window.draw(hline);

        // Labels and simulated-time readout
        if (have_font)
        {
            const float half = WINDOW_SIZE / 2.f;
            for (int i = 0; i < 4; i++)
            {
                sf::Text label(font, labels[i], 20);
                label.setFillColor(sf::Color(220, 220, 230));
                label.setPosition({(i % 2) * half + 10.f, (i / 2) * half + 8.f});
                window.draw(label);
            }

            sf::Text clock(font, std::format("t = {:.1f} yr", panels[0].system.get_time()), 18);
            clock.setFillColor(sf::Color(160, 160, 175));
            clock.setPosition({10.f, WINDOW_SIZE - 30.f});
            window.draw(clock);
        }

        window.display();

        if (recording)
        {
            sf::Texture capture(window.getSize());
            capture.update(window);
            capture.copyToImage().saveToFile(std::format("frames/frame_{:04d}.png", frame_count++));
        }
    }

    return 0;
}
