#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/FixedPoint.hpp"
#include "TrackedValue.hpp"
#include "uint.hpp"

class GameAttribute {
    friend ::Serialization::OStream & operator<<(::Serialization::OStream &, const GameAttribute &);
    friend ::Serialization::IStream & operator>>(::Serialization::IStream &, GameAttribute &);
    TrackedValue m_Base;
    TrackedValue m_Modifier;
public:
    static const uint GameAttributeSerializationVersion = 1;
    // XP2 declaration 0x2126a00
    GameAttribute(bool includeSteps = true, GameCore::FixedPoint baseValue = 0, GameCore::FixedPoint modifier = 0);
    operator GameCore::FixedPoint();
    // XP2 declaration 0x1fe53a0
    GameCore::FixedPoint Value() const;
    // XP2 declaration 0x2126a70
    TrackedValue & Base();
    // XP2 declaration 0x271be90
    const TrackedValue & Base() const;
    // XP2 declaration 0x1fe5460
    TrackedValue & Modifier();
    // XP2 declaration 0x271c0e0
    const TrackedValue & Modifier() const;
    // XP2 declaration 0x271b370
    std::string GenerateToolTip() const;
    // XP2 declaration 0x2d562c0
    AutoVariableString toString() const;
protected:
    // XP2 declaration 0x271bd10
    void GenerateBaseToolTip(const TrackedValue & tv, uint32_t depth, std::string & tooltip) const;
    // XP2 declaration 0x271bea0
    void GenerateModifierToolTip(const TrackedValue & tv, uint32_t depth, std::string & tooltip, GameCore::FixedPoint total_value) const;
    // XP2 declaration 0x2d509b0
    void save(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2d509f0
    void load(::Serialization::IStream & loadFrom);
};
