#include "FixedPointT.inl"
#include "GameCore/City/BuildQueue.hpp"
#include "GameEffects/Effects/AdjustAllUnitProductionModifier.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustAllUnitProductionModifier.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a1960
const char * AdjustAllUnitProductionModifier::GetTypeName() { return "EFFECT_ADJUST_ALL_UNIT_PRODUCTION_MODIFIER"; }

// Linux XP2 RVA 0x23a1970
void AdjustAllUnitProductionModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a1980
bool AdjustAllUnitProductionModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23a1a00
bool AdjustAllUnitProductionModifier::Apply(GameEffects::CityReference object) {
    object->EditBuildQueue().ChangeCityUnitProductionModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a1a20
bool AdjustAllUnitProductionModifier::Remove(GameEffects::CityReference object) {
    object->EditBuildQueue().ChangeCityUnitProductionModifier(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustAllUnitProductionModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllUnitProductionModifier>> autoregAdjustAllUnitProductionModifier;
}
