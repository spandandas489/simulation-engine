#pragma once
#include "WorldView.hpp"
#include <SFML/Graphics.hpp>

class Visualizer{
public:
    sf::RenderWindow m_window;

private:
    Visualizer();

    void renderComponents(const WorldView& world);
    void handleEvents();

    bool isOpen() const;
};