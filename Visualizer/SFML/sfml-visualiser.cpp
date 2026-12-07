#include "sfml-visualiser.hpp"

Visualizer::Visualizer() : m_window(sf::VideoMode({800, 600}), "SFML-Visualizer"){
    m_window.setFramerateLimit(60);
}

// TODO: doing for rough entity, but have to make sure its done for all the entities
void Visualizer::renderComponents(const WorldView& world){
    const auto& positions = world.getComponentStorage<Position>();

    for(const Position& position : positions -> data){
        sf::CircleShape circle(5.f);
        circle.setPosition({position.x, position.y});

        m_window.draw(circle);
    }
}

void Visualizer::handleEvents(){
    while(const std::optional event = m_window.pollEvent()){
        if (event->is<sf::Event::Closed>()){
            m_window.close();
        }
    }
}

bool Visualizer::isOpen() const{
    return m_window.isOpen();
}