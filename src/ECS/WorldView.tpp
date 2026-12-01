#include "WorldView.hpp"
template <typename T>
const T& WorldView::getComponent(Entity& entity) const {
    return m_world.getComponent<T>(entity);
}

template <typename T>
bool WorldView::hasComponent(Entity& entity) const {
    return m_world.hasComponent<T>(entity);
};