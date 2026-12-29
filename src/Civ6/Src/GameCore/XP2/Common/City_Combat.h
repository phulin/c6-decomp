#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace GameCore::City { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

namespace GameCore::City { class Combat; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::City::Combat &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::City::Combat &);
}

namespace GameCore::City {

class Combat {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::City::Combat &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::City::Combat &);
    GameCore::ParentPtr<GameCore::City::Instance> m_pkCity;
    int m_iOuterDefenseStrengthModifier;
    int m_iInnerDefenseStrengthModifier;
    int m_iRangedStrikeStrengthModifier;
    int m_iHitPointsModifier;
    bool m_bSiegeProtection;
    int m_iAntiAirDefenseBonus;
    int m_iCityCombatBonus;
    int m_iCityFriendlyCombatBonus;
    int m_iAttackRangeModifier;
public:
    // XP2 declaration 0x2871b60
    void Initialize(GameCore::City::Instance * pkCity);
    // XP2 declaration 0x2871ba0
    void Restore();
    // XP2 declaration 0x28720e0
    GameCore::City::Instance & EditCity();
    // XP2 declaration 0x28720f0
    const GameCore::City::Instance & GetCity() const;
    // XP2 declaration 0x2871c20
    int GetOuterDefenseHitPoints() const;
    // XP2 declaration 0x2871d60
    int GetHighestOuterDefenseDamage() const;
    // XP2 declaration 0x2871e30
    int GetLastTurnAnyDistrictDamaged() const;
    // XP2 declaration 0x2871ef0
    bool ApplyOuterDefenseHealing(GameCore::FixedPoint iHPHealed);
    void SetOuterDefenseStrengthModifier(int);
    // XP2 declaration 0x2420290
    void ChangeOuterDefenseStrengthModifier(int iDelta);
    // XP2 declaration 0x2921a70
    int GetOuterDefenseStrengthModifier() const;
    void SetInnerDefenseStrengthModifier(int);
    // XP2 declaration 0x2420270
    void ChangeInnerDefenseStrengthModifier(int iDelta);
    // XP2 declaration 0x2921aa0
    int GetInnerDefenseStrengthModifier() const;
    void SetRangedStrikeStrengthModifier(int);
    // XP2 declaration 0x2420410
    void ChangeRangedStrikeStrengthModifier(int iDelta);
    // XP2 declaration 0x2921ab0
    int GetRangedStrikeStrengthModifier() const;
    void SetHitPointsModifier(int);
    // XP2 declaration 0x241f760
    void ChangeHitPointsModifier(int iDelta);
    // XP2 declaration 0x2872100
    int GetHitPointsModifier() const;
    void SetAttackRangeModifier(int);
    // XP2 declaration 0x242b690
    void ChangeAttackRangeModifier(int iDelta);
    // XP2 declaration 0x2921b00
    int GetAttackRangeModifier() const;
    // XP2 declaration 0x2871fe0
    void SetSiegeProtection(bool bProtected);
    // XP2 declaration 0x2921ac0
    bool HasSiegeProtection() const;
    // XP2 declaration 0x2428440
    void ChangeAntiAirDefenseBonus(int iDelta);
    // XP2 declaration 0x2be23a0
    int GetAntiAirDefenseBonus() const;
    // XP2 declaration 0x2428520
    void ChangeCityCombatBonus(int iDelta);
    // XP2 declaration 0x2be23f0
    int GetCityCombatBonus() const;
    // XP2 declaration 0x242b330
    void ChangeCityFriendlyCombatBonus(int iDelta);
    // XP2 declaration 0x2be2430
    int GetCityFriendlyCombatBonus() const;
    // XP2 declaration 0x2872030
    AutoVariableString toString() const;
};

} // namespace GameCore::City
