#pragma once
#include "WorldView.hpp"
#include <SFML/Graphics.hpp>

class Visualizer{
private:
    sf::RenderWindow m_window;

public:
    Visualizer();

    void renderComponents(const WorldView& world);
    void handleEvents();

    bool isOpen() const;
};