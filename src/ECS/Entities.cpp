#include "Entities.hpp"

Entity World::createEntity(){
    Entity newEntity = {entityCounter++,0};
    entities.push_back(newEntity);
    return newEntity;
}

Entity& World::getEntity(int id){
    if(id < 0  && id >= int(entities.size())){
        throw std::out_of_range("Invalid Entity ID");
    }
    return entities[id];
}


