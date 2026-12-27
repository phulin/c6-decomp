#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FixedPointT.hpp"
#include "GameCore/DiplomaticVisibilityTypes.hpp"
#include "GameCore/FixedPoint.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"

namespace GameCore::Player { class DiplomaticModifierTracker; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Player::DiplomaticModifierTracker &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Player::DiplomaticModifierTracker &);
}

namespace GameCore::Player {

class DiplomaticModifierTracker {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Player::DiplomaticModifierTracker &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Player::DiplomaticModifierTracker &);
    bool m_isActive;
    GameCore::FixedPoint m_currentValue;
    int m_accumulationTurnCount;
    ::String::Basic m_modifierName;
    GameCore::DiplomaticVisibilityTypes m_visibility;
    GameCore::FixedPoint m_initialValue;
    GameCore::FixedPoint m_maxValue;
    GameCore::FixedPoint m_increment;
    int m_incrementTurns;
    GameCore::FixedPoint m_reduction;
    int m_cooldownTurns;
public:
    // XP2 declaration 0x2adaef0
    DiplomaticModifierTracker();
    // XP2 declaration 0x2adaf80
    bool Initialize(GameCore::FixedPoint value, GameCore::FixedPoint max, GameCore::FixedPoint accumulateAmount, int accumulateTurns, int cooldownTurns, GameCore::FixedPoint reduction, const char * modifierName, GameCore::DiplomaticVisibilityTypes visibility);
    // XP2 declaration 0x2adb2f0
    void Activate();
    // XP2 declaration 0x2adb390
    void Deactivate();
    // XP2 declaration 0x2adccc0
    bool IsActive() const;
    // XP2 declaration 0x2adb110
    void Update();
    // XP2 declaration 0x2adcd70
    GameCore::DiplomaticVisibilityTypes Visibility() const;
    // XP2 declaration 0x20a0960
    GameCore::FixedPoint Value() const;
    // XP2 declaration 0x2adcce0
    const ::String::Basic & GetName() const;
    // XP2 declaration 0x2adae60
    AutoVariableString toString() const;
};

} // namespace GameCore::Player
