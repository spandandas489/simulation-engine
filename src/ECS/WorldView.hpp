// Read-only version of World - mainly for visualiser
#pragma once
#include "Entities.hpp"
class WorldView{
private:
    const World& m_world;

public:
    /* use explicit keyword to prevent implicit type conversion from World to WorldView while using WorldView properties
    * if anyone uses visualiser and calls World, we want to make sure it doesn't get implicitly converted to World
    */
    explicit WorldView(const World& world) : m_world(world) {}

    template<typename T>
    bool hasComponent(Entity& entity) const;

    template<typename T>
    const T& getComponent(Entity& entity) const;

    template<typename T>
    const ComponentStorage<T>* getComponentStorage() const;
};

#include "WorldView.tpp";