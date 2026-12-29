#include <cstring>
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustCityAllMilitaryUnitsProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustCityAllMilitaryUnitsProduction.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23459d0
const char * AdjustCityAllMilitaryUnitsProduction::GetTypeName() { return "EFFECT_ADJUST_CITY_ALL_MILITARY_UNITS_PRODUCTION"; }

// Linux XP2 RVA 0x23459e0
void AdjustCityAllMilitaryUnitsProduction::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23459f0
bool AdjustCityAllMilitaryUnitsProduction::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_StartEra = static_cast<int>(
        args.GetDefinitionIndex("StartEra", GameCore::Definitions::GetEraDefinitions(), UINT32_MAX));
    m_EndEra = static_cast<int>(
        args.GetDefinitionIndex("EndEra", GameCore::Definitions::GetEraDefinitions(), UINT32_MAX));
    m_PromotionClass = args.GetStringValue("PromotionClass", "XXX_NO_PROMOTION_CLASS_GIVEN_XXX");
    return true;
}

// Linux XP2 RVA 0x2345ba0
bool AdjustCityAllMilitaryUnitsProduction::Apply(GameEffects::CityReference city) {
    auto & cityBuildQueue = city->EditBuildQueue();
    const auto & Eras = GameCore::Definitions::GetEraDefinitions();
    const int endEraIndex = Eras.GetCount() ? Eras.GetCount() - 1 : 0;
    const int startChronologyIndex =
        (m_StartEra == -1 ? Eras.At(0) : Eras.Find(m_StartEra))->GetChronologyIndex();
    const int endChronologyIndex =
        (m_EndEra == -1 ? Eras.At(endEraIndex) : Eras.Find(m_EndEra))->GetChronologyIndex();

    const auto & units = GameCore::Definitions::GetUnitDefinitions();
    for (auto & unitInfo : units) {
        GameCore::UnitTypes eUnit = static_cast<GameCore::UnitTypes>(unitInfo->GetCollectionIndex());
        const char * szFormationClass = unitInfo->GetFormationClass();
        if (!szFormationClass || GameCore::Definition::Utility::NameToFormationClassType(
                GameCore::Utilities::MakeHash(szFormationClass)) == GameCore::FormationClassTypes::FORMATION_CLASS_CIVILIAN)
            continue;

        bool bIsValid = false;
        if (!unitInfo->GetPrereqCivicReference()) {
            bIsValid = true;
        } else {
            int iCivicEra = unitInfo->GetPrereqCivicReference()->GetEraReference()->GetChronologyIndex();
            bIsValid = startChronologyIndex <= iCivicEra && endChronologyIndex >= iCivicEra;
        }
        if (unitInfo->GetPrereqTechReference()) {
            int iTechEra = unitInfo->GetPrereqTechReference()->GetEraReference()->GetChronologyIndex();
            int techMatches = 0;
            if (endChronologyIndex >= iTechEra) techMatches = bIsValid;
            if (startChronologyIndex <= iTechEra) bIsValid = techMatches;
            else bIsValid = false;
        }
        if (unitInfo->GetPromotionClass()) {
            if (std::strcmp(m_PromotionClass.c_str(), "XXX_NO_PROMOTION_CLASS_GIVEN_XXX") != 0) {
                const char * szPromotionClass = unitInfo->GetPromotionClass();
                if (std::strcmp(m_PromotionClass.c_str(), szPromotionClass) != 0) bIsValid = false;
            }
        }
        if (bIsValid) cityBuildQueue.ChangeProductionModifier(eUnit, m_Amount);
    }
    return true;
}

// Linux XP2 RVA 0x2345de0
bool AdjustCityAllMilitaryUnitsProduction::Remove(GameEffects::CityReference city) {
    auto & cityBuildQueue = city->EditBuildQueue();
    const auto & Eras = GameCore::Definitions::GetEraDefinitions();
    const int endEraIndex = Eras.GetCount() ? Eras.GetCount() - 1 : 0;
    const int startChronologyIndex =
        (m_StartEra == -1 ? Eras.At(0) : Eras.Find(m_StartEra))->GetChronologyIndex();
    const int endChronologyIndex =
        (m_EndEra == -1 ? Eras.At(endEraIndex) : Eras.Find(m_EndEra))->GetChronologyIndex();

    const auto & units = GameCore::Definitions::GetUnitDefinitions();
    for (auto & unitInfo : units) {
        GameCore::UnitTypes eUnit = static_cast<GameCore::UnitTypes>(unitInfo->GetCollectionIndex());
        const char * szFormationClass = unitInfo->GetFormationClass();
        if (!szFormationClass || GameCore::Definition::Utility::NameToFormationClassType(
                GameCore::Utilities::MakeHash(szFormationClass)) == GameCore::FormationClassTypes::FORMATION_CLASS_CIVILIAN)
            continue;

        bool bIsValid = false;
        if (!unitInfo->GetPrereqCivicReference()) {
            bIsValid = true;
        } else {
            int iCivicEra = unitInfo->GetPrereqCivicReference()->GetEraReference()->GetChronologyIndex();
            bIsValid = startChronologyIndex <= iCivicEra && endChronologyIndex >= iCivicEra;
        }
        if (unitInfo->GetPrereqTechReference()) {
            int iTechEra = unitInfo->GetPrereqTechReference()->GetEraReference()->GetChronologyIndex();
            int techMatches = 0;
            if (endChronologyIndex >= iTechEra) techMatches = bIsValid;
            if (startChronologyIndex <= iTechEra) bIsValid = techMatches;
            else bIsValid = false;
        }
        if (unitInfo->GetPromotionClass()) {
            if (std::strcmp(m_PromotionClass.c_str(), "XXX_NO_PROMOTION_CLASS_GIVEN_XXX") != 0) {
                const char * szPromotionClass = unitInfo->GetPromotionClass();
                if (std::strcmp(m_PromotionClass.c_str(), szPromotionClass) != 0) bIsValid = false;
            }
        }
        if (bIsValid) cityBuildQueue.ChangeProductionModifier(eUnit,
            static_cast<int>(0u - static_cast<unsigned int>(m_Amount)));
    }
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllMilitaryUnitsProduction>> autoregAdjustCityAllMilitaryUnitsProduction;
}
