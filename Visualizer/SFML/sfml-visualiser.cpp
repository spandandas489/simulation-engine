#include "sfml-visualiser.hpp"

Visualizer::Visualizer() : m_window(sf::VideoMode({800, 600}), "SFML-Visualizer"){
    m_window.setFramerateLimit(60);
}

void Visualizer::renderComponents(const WorldView& world){
    Entity entity;

    const auto& pos = world.getComponent<Position>(entity);
    sf::CircleShape circle(5.f);
    circle.setPosition({pos.x, pos.y});

    m_window.draw(circle);
}

void Visualizer::handleEvents(){
    while(const std::optional event = m_window.pollEvent()){
        if (event->is<sf::Event::Closed>()){
            m_window.close();
        }
    }
}