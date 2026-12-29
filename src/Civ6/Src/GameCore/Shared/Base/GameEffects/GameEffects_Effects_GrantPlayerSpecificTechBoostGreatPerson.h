#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Effects {

class GrantPlayerSpecificTechBoostGreatPerson final : public GameEffects::IModifierEffect {
    GameEffects::ModifierObjectReference m_Owner;
    GameCore::TechTypes m_TechType;
    bool m_bGrantTechIfBoosted;
public:
    // XP2 declaration 0x236bf90
    static const char * GetTypeName();
    // XP2 declaration 0x236bfa0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236bfb0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236c0a0
    virtual void AttachModifier(int modifierId);
    // XP2 declaration 0x236c0b0
    virtual void DetachModifier(int modifierId);
    // XP2 declaration 0x236c0c0
    virtual void BeforeUpdate(int modifierId);
    // XP2 declaration 0x236c0d0
    virtual void AfterUpdate(int modifierId);
    // XP2 declaration 0x236c0e0
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x236c1a0
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x236c1b0
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x236c1c0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x236c1d0
    virtual bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    // XP2 declaration 0x236c1e0
    virtual bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const;
};

} // namespace GameEffects::Effects
