#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustUnitExperienceLevel.hpp"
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
#include "au/GameEffects/Effects/AdjustUnitExperienceLevel.cpp.h"

// Linux XP2 RVA 0x2357590
bool GameEffects::Effects::AdjustUnitExperienceLevel::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2357490
const char * AdjustUnitExperienceLevel::GetTypeName() { return "EFFECT_ADJUST_UNIT_EXPERIENCE_LEVEL"; }

// Linux XP2 RVA 0x23574a0
void AdjustUnitExperienceLevel::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23574b0
bool AdjustUnitExperienceLevel::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2357580
bool AdjustUnitExperienceLevel::Remove(GameEffects::UnitReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitExperienceLevel.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExperienceLevel>> autoregAdjustUnitExperienceLevel;
}
