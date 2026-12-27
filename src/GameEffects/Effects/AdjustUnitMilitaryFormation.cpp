#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/Effects/AdjustUnitMilitaryFormation.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitMilitaryFormation.cpp.h"

// Linux XP2 RVA 0x23597e0
bool GameEffects::Effects::AdjustUnitMilitaryFormation::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23596e0
const char * AdjustUnitMilitaryFormation::GetTypeName() { return "EFFECT_ADJUST_UNIT_MILITARY_FORMATION"; }

// Linux XP2 RVA 0x23596f0
void AdjustUnitMilitaryFormation::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23597d0
bool AdjustUnitMilitaryFormation::Remove(GameEffects::UnitReference object) { return false; }

// Linux XP2 RVA 0x2359700
bool AdjustUnitMilitaryFormation::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    const auto name = args.GetStringValue("MilitaryFormationType", "NO_MILITARY_FORMATION");
    m_eFormationType = GameCore::Definition::Utility::NameToMilitaryFormationType(GameCore::Utilities::MakeHash(name.c_str()));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitMilitaryFormation.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMilitaryFormation>> autoregAdjustUnitMilitaryFormation;
}
