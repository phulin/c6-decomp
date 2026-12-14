#pragma once

#include "xp2/types.hpp"

#include <cstdint>
#include <string>

namespace GameCore::SharedParameters {
struct Instance {
    std::uint32_t modifiers = 0;
    Instance() = default;
    // Linux XP2 RVA 0x2d51fe0
    virtual std::string toString() const {
        std::string text;
        text.reserve(128);
        text = "uiModifiers: ";
        text += std::to_string(modifiers);
        return text;
    }
    virtual ~Instance() = default;
    // Linux XP2 RVA 0x270c0c0
    Instance(const Instance&) = default;
    // Linux XP2 RVA 0x2861ac0
    Instance& operator=(const Instance&) = default;
    // Linux XP2 RVA 0x21a3950
    void SetModifiers(std::uint32_t value) { modifiers = value; }

public:
    // XP2 declaration 0x28199e0
    // DWARF: virtual bool Write(Data::TypedVariantMap & kParameters) const;
    bool Write(::xp2::Type<"Data::TypedVariantMap"> & kParameters) const;
    // XP2 declaration 0x2d51cd0
    // XP2 declaration 0x2d51fd0
    void Destruct();
};
}
