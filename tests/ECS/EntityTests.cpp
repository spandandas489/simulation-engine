#include <gtest/gtest.h>
#include "Entities.hpp"

// assert terminates current test on failure
// expect just reports failures
TEST(SingleEntity, Creation){
    World world;
    Entity testEntity = world.createEntity();

    EXPECT_EQ(testEntity.id, 0) << "ID Mismatch";
    EXPECT_EQ(testEntity.componentMask, 0) << "Bitmask Mismatch";

    const Entity& storedEntity = world.getEntity(testEntity.id);

    EXPECT_EQ(storedEntity.id, testEntity.id);
}

TEST(MultipleEntities, Creation1){
    World world;

    for(int i = 0; i < 5; i++){
        Entity currEntity = world.createEntity();
        EXPECT_EQ(currEntity.id, i);
        EXPECT_EQ(currEntity.componentMask, 0);
    }

    for(int i = 0; i < 5; i++){
        const Entity& storedEntity = world.getEntity(i);
        EXPECT_EQ(storedEntity.id, i);
        EXPECT_EQ(storedEntity.componentMask, 0);
    }
}

TEST(MultipleEntities, Creation2){
    World world;

    for(int i = 0; i < 10000; i++){
        Entity currEntity = world.createEntity();
        EXPECT_EQ(currEntity.id, i);
        EXPECT_EQ(currEntity.componentMask, 0);
    }

    for(int i = 0; i < 10000; i++){
        const Entity& storedEntity = world.getEntity(i);
        EXPECT_EQ(storedEntity.id, i);
        EXPECT_EQ(storedEntity.componentMask, 0);
    }
}

TEST(SingleEntity, SingleComponentTest){
    World world;

    Position testPosition = {5.0f, 5.0f};
    world.createEntity();

    Entity& testEntity = world.getEntity(0);
    world.addComponent(testEntity, testPosition);

    Entity& storedEntity = world.getEntity(0);


    EXPECT_EQ(storedEntity.componentMask, 1) << "Stored Entity test failure";
    EXPECT_EQ(testEntity.componentMask, 1);

    Position* storedPosition = world.getComponent<Position>(testEntity);

    EXPECT_EQ(storedPosition -> x, 5.0f);
    EXPECT_EQ(storedPosition -> y, 5.0f);
}

TEST(SingleEntity, SingleComponent_MultipleEntity){
    World world;
    world.createEntity();

    Position testPosition = {5.0f, 5.0f};
    Velocity testVelocity = {25.0f, 25.0f};

    Entity& testEntity = world.getEntity(0);

    world.addComponent(testEntity, testPosition);
    world.addComponent(testEntity, testVelocity);

    Position* storedPosition = world.getComponent<Position>(testEntity);
    Velocity* storedVelocity = world.getComponent<Velocity>(testEntity);

    EXPECT_FLOAT_EQ(storedPosition -> x, 5.0f);
    EXPECT_FLOAT_EQ(storedVelocity -> x, 25.0f);
}

TEST(MultipleEntities, SingleComponent_SingleEntity){
    World world;

    for(int i = 0; i < 3; i++){
        world.createEntity();
    }

    Entity& testEntity = world.getEntity(1);

    Position testPosition = {25.0f, 25.0f};
    world.addComponent(testEntity, testPosition);

    for(int i = 0; i < 3; i++){
        Entity& storedEntity = world.getEntity(i);
        Position* storedPosition = world.getComponent<Position>(storedEntity);
        if(i == 1){
            EXPECT_EQ(storedEntity.componentMask, 1);
            ASSERT_NE(storedPosition, nullptr);
            EXPECT_FLOAT_EQ(storedPosition->x, 25.0f);
            EXPECT_FLOAT_EQ(storedPosition->y, 25.0f);
        }
        else{
           EXPECT_EQ(storedEntity.componentMask, 0);
           EXPECT_EQ(storedPosition, nullptr);
        }
    }
}

