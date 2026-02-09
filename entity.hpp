#pragma once
#include <cstddef>
#include <iostream>
#include <utility>
#include "capabilities.hpp"

constexpr size_t MaxSizeof = 128;
constexpr size_t MaxAlignof = alignof(std::max_align_t);
constexpr size_t MaxEntities = 16;

using Amount = std::size_t;

class Entity;

struct VTable {
    void (*destroy)(void *);
    void (*on_touch)(void *, Entity *);
    void (*take_ammo)(void *, Amount);
};

template <typename T>
inline constexpr VTable vtable_for{
    [](void *p) { std::destroy_at(static_cast<T *>(p)); },
    make_on_touch<T>(),
    make_take_ammo<T>()
};

class Entity {
public:
    template <typename T>
    requires (sizeof(T) <= MaxSizeof && alignof(T) <= MaxAlignof)
    Entity(T obj) : vtable_(&vtable_for<T>) {
        std::construct_at<T>(reinterpret_cast<T *>(storage_), std::move(obj));
    }

    ~Entity() { vtable_->destroy(storage_); }

    void on_touch(Entity &other) {
        if (vtable_->on_touch) {
            std::cout << "Entity::on_touch" << std::endl;
            vtable_->on_touch(storage_, &other);
        } else {
            std::cout << "Useless touch, skip..." << std::endl;
        }
    }

    void take_ammo(Amount amount) {
        if (vtable_->take_ammo) {
            std::cout << "Entity::take_ammo " << amount << std::endl;
            vtable_->take_ammo(storage_, amount);
        }
    }

private:
    alignas(MaxAlignof) std::byte storage_[MaxSizeof];
    const VTable *vtable_;
};
