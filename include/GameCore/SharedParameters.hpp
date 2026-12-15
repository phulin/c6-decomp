#pragma once

#include "XP2/Types.hpp"

#include <cstdint>
#include <string>

namespace GameCore::SharedParameters {
struct Instance {
    std::uint32_t modifiers = 0;
    Instance() = default;
    virtual std::string toString() const;
    virtual ~Instance() = default;
    // Linux XP2 RVA 0x270c0c0
    Instance(const Instance&) = default;
    // Linux XP2 RVA 0x2861ac0
    Instance& operator=(const Instance&) = default;
    void SetModifiers(std::uint32_t value);

public:
    virtual bool Write(::Data::TypedVariantMap&) const;
    // XP2 declaration 0x2d51cd0
    // XP2 declaration 0x2d51fd0
    void Destruct();
};
}
