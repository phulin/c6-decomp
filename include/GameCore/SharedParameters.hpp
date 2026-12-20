#pragma once

#include "XP2/Types.hpp"

#include <cstdint>
#include <string>

namespace GameCore::SharedParameters {
struct Instance {
    std::uint32_t modifiers = 0;
    Instance() = default;
    // Linux XP2 RVA 0x270c0c0
    Instance(const Instance&) = default;
    // Linux XP2 RVA 0x2861ac0
    Instance& operator=(const Instance&) = default;
    void SetModifiers(std::uint32_t value);

    // XP2 declaration 0x2d51cd0
    // XP2 declaration 0x2d51fd0
    virtual ~Instance();
    virtual bool Read(Serialization::IStream&) = 0;
    virtual bool Write(Serialization::OStream&) const = 0;
    virtual bool Read(const ::Data::TypedVariantMap&) = 0;
    virtual bool Write(::Data::TypedVariantMap&) const;
    virtual std::string toString() const;
};
}
