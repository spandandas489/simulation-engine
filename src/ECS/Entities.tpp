template<typename T>
int World::getComponentID(){
    static int id = nextComponentID++;
    return id;
}

template<typename T>
ComponentStorage<T>* World::getComponentStorage(){
    int id = getComponentID<T>();
    auto* baseStorage = storage[id].get();
    ComponentStorage<T>* typedStorage = static_cast<ComponentStorage<T>*>(baseStorage);
    return typedStorage;
}

template<typename T>
void World::addComponent(Entity& entity, const T& component){
    int id = getComponentID<T>();

    if(!storageMask.test(id)){
        createComponentStorage<T>();
    }

    //.get() to get base pointer of smart pointer
    auto* baseStorage = storage[id].get();

    ComponentStorage<T>* typedStorage = static_cast<ComponentStorage<T>*>(baseStorage);

    while(typedStorage -> data.size() <= entity.id){
        typedStorage -> data.emplace_back();
    }

    typedStorage -> data[entity.id] = component;

    entity.componentMask.set(getComponentID<T>());
}

template<typename T>
bool World::destroyComponent(Entity& entity){
    int compID = getComponentID<T>();
    if(!hasComponent<T>(entity)){
        return false;
    }
    std::vector<T> typedStorage = getComponentStorage<T>();

    typedStorage -> data[entity.id] = T{};
    entity.componentMask.reset(getComponentID<T>());

    return true;
}

template<typename T>
bool World::hasComponent(Entity& entity){
    return entity.componentMask.test(getComponentID<T>());
}

template<typename T>
void World::createComponentStorage(){
    int id = getComponentID<T>();
    if(!storageMask.test(id)){
        storage.push_back(std::make_unique<ComponentStorage<T>>());
        storageMask.set(id);
    }
}

template<typename T>
T* World::getComponent(Entity& entity){
    int compID = getComponentID<T>();

    auto* baseStorage = storage[compID].get();

    if(!hasComponent<T>(entity)){
        return nullptr;
    }

    ComponentStorage<T>* typedStorage = static_cast<ComponentStorage<T>*>(baseStorage);

    return &(typedStorage -> data[entity.id]);
}