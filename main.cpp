#include "entity.hpp"
#include <vector>
#include <iostream>

struct Ammo {
    int amount = 10;
    void on_touch(Entity *other) {
        std::cout << "Someone touches Ammo, immediate reward!" << std::endl;
        other->take_ammo(amount);
    }
};

struct Useless {};

struct Player {
    void take_ammo(Amount amount) {
        std::cout << "Player gets some ammo... " << amount << std::endl;
    }
};

int main() {
    std::vector<Entity> entities;
    entities.reserve(MaxEntities);

    entities.push_back(Player{});
    entities.push_back(Ammo{42});
    entities.push_back(Ammo{37});
    entities.push_back(Useless{});

    entities[1].on_touch(entities[0]);
    entities[2].on_touch(entities[0]);
    entities[3].on_touch(entities[0]);

    return 0;
}
