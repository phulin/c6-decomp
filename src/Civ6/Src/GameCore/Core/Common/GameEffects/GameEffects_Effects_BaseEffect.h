#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Effects {

class BaseEffect : public GameEffects::IModifierEffect {
public:
    // XP2 declaration 0x243bc60
    BaseEffect() = default;
    BaseEffect(const GameEffects::Effects::BaseEffect &);
    BaseEffect(GameEffects::Effects::BaseEffect &&);
    GameEffects::Effects::BaseEffect & operator=(const GameEffects::Effects::BaseEffect &);
    GameEffects::Effects::BaseEffect & operator=(GameEffects::Effects::BaseEffect &&);
    // XP2 declaration 0x2430a30
    // XP2 declaration 0x2431c70
    virtual ~BaseEffect() = default;
    // XP2 declaration 0x2327cd0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2327ce0
    virtual void AttachModifier(int modifierId);
    // XP2 declaration 0x2327cf0
    virtual void DetachModifier(int modifierId);
    // XP2 declaration 0x2327d00
    virtual void BeforeUpdate(int modifierId);
    // XP2 declaration 0x2327d10
    virtual void AfterUpdate(int modifierId);
    // XP2 declaration 0x2327d20
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x2327d30
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x2327d40
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2327d50
    virtual bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    // XP2 declaration 0x2327d60
    virtual bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const;
};

} // namespace GameEffects::Effects
