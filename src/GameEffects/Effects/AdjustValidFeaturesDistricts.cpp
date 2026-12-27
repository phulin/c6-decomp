#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustValidFeaturesDistricts.hpp"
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
#include "au/GameEffects/Effects/AdjustValidFeaturesDistricts.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235c260
const char * AdjustValidFeaturesDistricts::GetTypeName() { return "EFFECT_ADJUST_VALID_FEATURES_DISTRICTS"; }

// Linux XP2 RVA 0x235c270
void AdjustValidFeaturesDistricts::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235c280
bool AdjustValidFeaturesDistricts::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_District = GameCore::DistrictTypes(
        args.GetDefinitionIndex("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), -1));
    m_Feature = GameCore::FeatureTypes(
        args.GetDefinitionIndex("FeatureType", GameCore::Definitions::GetFeatureDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x235c330
bool AdjustValidFeaturesDistricts::Apply(GameEffects::CityReference object) {
    object->EditBuildQueue().SetModifierValidFeatureDistricts(m_District, m_Feature);
    return true;
}

// Linux XP2 RVA 0x235c350
bool AdjustValidFeaturesDistricts::Remove(GameEffects::CityReference object) {
    object->EditBuildQueue().RemoveModifierValidFeatureDistricts(m_District, m_Feature);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustValidFeaturesDistricts.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustValidFeaturesDistricts>> autoregAdjustValidFeaturesDistricts;
}
