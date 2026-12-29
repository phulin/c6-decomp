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

class DiplomacyEspionage final : public GameEffects::Effects::DiplomacySimpleEffect {
    uint m_ModifierPerTransgression;
public:
    // XP2 declaration 0x2366bf0
    static const char * GetTypeName();
    // XP2 declaration 0x2366c00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2366db0
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2366e40
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2366e50
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x2366e60
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
protected:
    // XP2 declaration 0x24340f0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
    // XP2 declaration 0x2366cf0
    virtual bool CanSendStatement(GameCore::PlayerTypes otherPlayer, int modifierId);
private:
    // XP2 declaration 0x2366c10
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2366ca0
    bool HasNewIncursions(GameCore::PlayerTypes otherPlayer, uint SinceTurn) const;
};

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2366ca0
inline bool DiplomacyEspionage::HasNewIncursions(GameCore::PlayerTypes otherPlayer, uint sinceTurn) const {
    const auto owner = GetOwner();
    const GameCore::PlayerTypes ownerPlayer = owner->GetID();
    const auto & diplomacy = GameCore::Context::Globals::GetPlayer(ownerPlayer).GetDiplomacy();
    return diplomacy.GetIncursionsSince(otherPlayer, GameCore::PromiseTypes::PROMISE_DONT_SPY_ON_ME,
                                        sinceTurn, nullptr) > 0;
}

} // namespace GameEffects::Effects
