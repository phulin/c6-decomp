#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustCityTourism.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "au/GameEffects/Effects/CityModifiers.cpp.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkSlotType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourism>> autoregAdjustCityTourism;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a3dc0
bool AdjustCityTourism::Apply(GameEffects::CityReference object, int modifierId) {
    object->EditCulture().ChangeTourism(m_eImprovement, m_eGreatWorkObject, m_bAffectsWonders,
                                       m_bAffectsReligiousTourism, m_iScalingFactor, modifierId);
    return true;
}

// Linux XP2 RVA 0x23a3e00
bool AdjustCityTourism::Remove(GameEffects::CityReference object, int modifierId) {
    object->EditCulture().ChangeTourism(m_eImprovement, m_eGreatWorkObject, m_bAffectsWonders,
                                       m_bAffectsReligiousTourism, -m_iScalingFactor, modifierId);
    return true;
}

// Linux XP2 RVA 0x23a3e40
bool AdjustCityTourism::Apply(const GameEffects::ModifierObjectReference & object, int modifierId) {
    auto* subject = object->QueryInterface<ICityInterface>();
    auto* city = subject ? subject->EditCity() : nullptr;
    if (!city) return false;
    Apply(city, modifierId);
    return true;
}

// Linux XP2 RVA 0x23a3e80
bool AdjustCityTourism::Remove(const GameEffects::ModifierObjectReference & object, int modifierId) {
    auto* subject = object->QueryInterface<ICityInterface>();
    auto* city = subject ? subject->EditCity() : nullptr;
    if (!city) return false;
    Remove(city, modifierId);
    return true;
}

} // namespace GameEffects::Effects
