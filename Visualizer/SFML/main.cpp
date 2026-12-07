#include "sfml-visualiser.cpp"

int main(){
    Visualizer visualizer;

    World world_original;
    WorldView world(world_original);

    while(visualizer.isOpen()){
        visualizer.renderComponents(world);
        visualizer.handleEvents();
    }
}