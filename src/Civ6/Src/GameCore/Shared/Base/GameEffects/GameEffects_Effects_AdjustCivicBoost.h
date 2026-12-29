#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Effects {

class AdjustCivicBoost final : public GameEffects::IModifierEffect {
    GameEffects::ModifierObjectReference m_Owner;
    int m_Amount;
public:
    // XP2 declaration 0x247f840
    AdjustCivicBoost() = default;
    AdjustCivicBoost(const GameEffects::Effects::AdjustCivicBoost &);
    AdjustCivicBoost(GameEffects::Effects::AdjustCivicBoost &&);
    GameEffects::Effects::AdjustCivicBoost & operator=(const GameEffects::Effects::AdjustCivicBoost &);
    GameEffects::Effects::AdjustCivicBoost & operator=(GameEffects::Effects::AdjustCivicBoost &&);
    // XP2 declaration 0x2431790
    // XP2 declaration 0x24317b0
    virtual ~AdjustCivicBoost() = default;
    // XP2 declaration 0x23499d0
    static const char * GetTypeName();
    // XP2 declaration 0x23499e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23499f0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2349ac0
    virtual void AttachModifier(int modifierId);
    // XP2 declaration 0x2349ad0
    virtual void DetachModifier(int modifierId);
    // XP2 declaration 0x2349ae0
    virtual void BeforeUpdate(int modifierId);
    // XP2 declaration 0x2349af0
    virtual void AfterUpdate(int modifierId);
    // XP2 declaration 0x2349b00
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x2349b40
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x2431780
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x2349b80
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2349b90
    virtual bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    // XP2 declaration 0x2349ba0
    virtual bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const;
};

} // namespace GameEffects::Effects
