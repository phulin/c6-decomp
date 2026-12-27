#include "GameEffects/Effects/AdjustUnitOwner.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitOwner.cpp.h"

// Linux XP2 RVA 0x2359f60
bool GameEffects::Effects::AdjustUnitOwner::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2359ec0
const char * AdjustUnitOwner::GetTypeName() { return "EFFECT_ADJUST_UNIT_OWNER"; }

// Linux XP2 RVA 0x2359ed0
void AdjustUnitOwner::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2359ee0
bool AdjustUnitOwner::Initialize(const GameEffects::EffectParameters & parameters) {
    const auto* owner = parameters.Owner ? parameters.Owner->TryQueryInterface<IPlayerInterface>() : nullptr;
    if (!owner) return false;
    m_OwnerID = owner->GetPlayerId();
    return true;
}

// Linux XP2 RVA 0x2359f10
bool AdjustUnitOwner::Apply(GameEffects::UnitReference object) {
    GameCore::Unit::Manager::Edit().ChangeOwner(object, m_OwnerID, false, false, nullptr);
    return true;
}

// Linux XP2 RVA 0x2359f50
bool AdjustUnitOwner::Remove(GameEffects::UnitReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitOwner.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitOwner>> autoregAdjustUnitOwner;
}
