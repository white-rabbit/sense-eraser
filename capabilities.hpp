#pragma once
#include <concepts>

using Amount = std::size_t;
class Entity;

// Paired Capabilities

template <typename T>
concept Touchable = requires(T t, Entity *e) {
    { t.on_touch(e) } -> std::same_as<void>;
};

template <typename T>
constexpr auto make_on_touch() {
    if constexpr (Touchable<T>) {
        return +[](void *p, Entity *other) {
            static_cast<T *>(p)->on_touch(other);
        };
    } else {
        return nullptr;
    }
}

template <typename T>
concept TakeAmmoble = requires(T t, Amount a) {
    { t.take_ammo(a) } -> std::same_as<void>;
};

template <typename T>
constexpr auto make_take_ammo() {
    if constexpr (TakeAmmoble<T>) {
        return +[](void *p, Amount amount) {
            static_cast<T *>(p)->take_ammo(amount);
        };
    } else {
        return nullptr;
    }
}

