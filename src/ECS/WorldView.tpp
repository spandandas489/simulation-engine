#include "WorldView.hpp"
template <typename T>
const T& WorldView::getComponent(Entity& entity) const {
    return m_world.getComponent<T>(entity);
}

template <typename T>
bool WorldView::hasComponent(Entity& entity) const {
    return m_world.hasComponent<T>(entity);
};

template<typename T>
const ComponentStorage<T>* WorldView::getComponentStorage() const{
    int id = getComponentID<T>();
    auto* baseStorage = storage[id].get();
    ComponentStorage<T>* typedStorage = static_cast<ComponentStorage<T>*>(baseStorage);
    return typedStorage;
}