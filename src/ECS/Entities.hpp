#ifndef ENTITIES_HPP
#define ENTITIES_HPP

#include <bitset>
#include <vector>
#include <memory>
#include <cstddef>

constexpr std::size_t MAX_COMPONENTS = 32;

struct Entity{
    int id;
    std::bitset<MAX_COMPONENTS> componentMask;
};

struct Position{
    float x;
    float y;
};

struct Velocity{
    float x;
    float y;
};

struct Health{
    int health;
};

struct IComponentStorage{
    virtual ~IComponentStorage() = default;
};

template<typename T>
struct ComponentStorage : IComponentStorage{
    std::vector<T> data;
};

class World{
public:
    World() : storage(MAX_COMPONENTS) {}

    Entity createEntity();
    bool destroyEntity(Entity entity);

    template<typename T>
    void createComponentStorage();

    template<typename T>
    void addComponent(Entity& entity, const T& component);

    template<typename T>
    bool destroyComponent(Entity& entity);

    template<typename T>
    bool hasComponent(Entity& entity);

    bool isAlive(Entity& entity);

    template<typename T>
    T& getComponent(Entity& entity);

    template<typename T>
    ComponentStorage<T>* getComponentStorage(int id);

    template<typename T>
    int getComponentID();

private:
    int entityCounter = 0;
    int nextComponentID = 0;

    std::vector<Entity> entities;

    std::bitset<MAX_COMPONENTS> storageMask;
    std::vector<std::unique_ptr<IComponentStorage>> storage;
};

#include "Entities.tpp"

#endif