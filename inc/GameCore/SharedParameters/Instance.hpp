#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace Data { class TypedVariantMap; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "uint.hpp"

namespace GameCore::SharedParameters {

struct Instance {
    uint uiModifiers;
    // XP2 declaration 0x2d51cb0
    Instance();
    // XP2 declaration 0x2d51cd0
    // XP2 declaration 0x2d51fd0
    virtual ~Instance() = default;
    // XP2 declaration 0x2d9c430
    uint GetModifiers() const;
    // XP2 declaration 0x21a3950
    void SetModifiers(uint uiValue);
    virtual bool Read(::Serialization::IStream &) = 0;
    virtual bool Write(::Serialization::OStream &) const = 0;
    virtual bool Read(const ::Data::TypedVariantMap &) = 0;
    // XP2 declaration 0x28199e0
    virtual bool Write(::Data::TypedVariantMap & kParameters) const;
    // XP2 declaration 0x2d51fe0
    virtual AutoVariableString toString() const;
};

} // namespace GameCore::SharedParameters
