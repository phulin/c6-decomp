#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustCityGreatWorkYield.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkSlotType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreatWorkYield>> autoregAdjustCityGreatWorkYield;
}
