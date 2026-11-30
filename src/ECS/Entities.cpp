#include "Entities.hpp"

Entity World::createEntity(){
    Entity newEntity = {entityCounter++};
    entities.push_back(newEntity);
    return newEntity;
}



