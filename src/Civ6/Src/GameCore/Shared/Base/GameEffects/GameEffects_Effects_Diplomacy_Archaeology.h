#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_SimpleEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameEffects::Effects {

class DiplomacyArchaeology final : public GameEffects::Effects::DiplomacySimpleEffect {
    uint m_ModifierPerTransgression;
public:
    // XP2 declaration 0x2365be0
    static const char * GetTypeName();
    // XP2 declaration 0x2365bf0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2365da0
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2365e20
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2365e30
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x2365e40
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
protected:
    // XP2 declaration 0x2434040
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
    // XP2 declaration 0x2365ce0
    virtual bool CanSendStatement(GameCore::PlayerTypes otherPlayer, int modifierId);
private:
    // XP2 declaration 0x2365c00
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2365c90
    bool HasNewIncursions(GameCore::PlayerTypes otherPlayer, uint SinceTurn) const;
};

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2365c90
inline bool DiplomacyArchaeology::HasNewIncursions(GameCore::PlayerTypes otherPlayer, uint sinceTurn) const {
    const GameCore::PlayerTypes owner = GetOwner()->GetID();
    const int count = GameCore::Context::Globals::GetPlayer(owner).GetDiplomacy().GetIncursionsSince(
        otherPlayer, GameCore::PromiseTypes::PROMISE_DONT_DIG_UP_MY_ARTIFACTS, sinceTurn, nullptr);
    return count > 0;
}

} // namespace GameEffects::Effects
