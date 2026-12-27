#include "FixedPointT.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/Effects/AdjustCityGreatWorkYield.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/GreatWorkSlotType.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustCityGreatWorkYield.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2346980
const char * AdjustCityGreatWorkYield::GetTypeName() { return "EFFECT_ADJUST_CITY_GREATWORK_YIELD"; }

// Linux XP2 RVA 0x2346990
void AdjustCityGreatWorkYield::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23469a0
bool AdjustCityGreatWorkYield::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_iYieldChange = args.GetNumericValue("YieldChange", 0).AsInt();
    m_iScalingFactor = args.GetNumericValue("ScalingFactor", 0).AsInt();
    m_eGreatWorkObject = GameCore::GreatWorkObjectTypes(GameCore::Definition::Utility::NameToGreatWorkObjectType(
        GameCore::Utilities::MakeHash(args.GetStringValue("GreatWorkObjectType", "").c_str())));
    m_eYieldType = GameCore::YieldTypes(GameCore::Definition::Utility::NameToYieldType(
        GameCore::Utilities::MakeHash(args.GetStringValue("YieldType", "").c_str())));
    if (m_iYieldChange != 0)
        m_iScalingFactor = 0;
    return true;
}

// Linux XP2 RVA 0x2346b50
bool AdjustCityGreatWorkYield::Apply(GameEffects::CityReference object) {
    object->EditCulture().ChangeGreatWorkYieldModifier(m_eGreatWorkObject, m_eYieldType, m_iYieldChange, m_iScalingFactor);
    return true;
}

// Linux XP2 RVA 0x2346b80
bool AdjustCityGreatWorkYield::Remove(GameEffects::CityReference object) {
    object->EditCulture().ChangeGreatWorkYieldModifier(m_eGreatWorkObject, m_eYieldType, static_cast<int>(0u - m_iYieldChange), static_cast<int>(0u - m_iScalingFactor));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityGreatWorkYield.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreatWorkYield>> autoregAdjustCityGreatWorkYield;
}
