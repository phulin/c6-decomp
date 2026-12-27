#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustCityTourism.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/GreatWorkSlotType.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustCityTourism.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a3c10
const char * AdjustCityTourism::GetTypeName() { return "EFFECT_ADJUST_CITY_TOURISM"; }

// Linux XP2 RVA 0x23a3c20
void AdjustCityTourism::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a3c30
bool AdjustCityTourism::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iScalingFactor = args.GetNumericValue("ScalingFactor", 0).AsInt();
    m_bAffectsWonders = args.GetBooleanValue("BoostsWonders", false);
    m_bAffectsReligiousTourism = args.GetBooleanValue("Religious", false);
    m_eImprovement = GameCore::ImprovementTypes(args.GetDefinitionIndex(
        "ImprovementType", GameCore::Definitions::GetImprovementDefinitions(), UINT32_MAX));
    m_eGreatWorkObject = GameCore::Definition::Utility::NameToGreatWorkObjectType(
        GameCore::Utilities::MakeHash(args.GetStringValue("GreatWorkObjectType", "").c_str()));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityTourism.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourism>> autoregAdjustCityTourism;
}
