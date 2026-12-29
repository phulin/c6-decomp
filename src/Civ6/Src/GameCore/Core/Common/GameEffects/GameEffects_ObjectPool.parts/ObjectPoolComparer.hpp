#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { class IModifierObject; }

class ObjectPoolComparer {
    using IndexedObject = std::tuple<int, std::weak_ptr<GameEffects::IModifierObject> >;
public:
    bool operator()(const ObjectPoolComparer::IndexedObject &, const ObjectPoolComparer::IndexedObject &) const;
    // XP2 declaration 0x2449040
    bool operator()(const ObjectPoolComparer::IndexedObject & a, int b) const;
    // XP2 declaration 0x2449050
    bool operator()(int a, const ObjectPoolComparer::IndexedObject & b) const;
};
