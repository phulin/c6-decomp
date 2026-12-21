#include <cstring>
#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustCityAllMilitaryUnitsProduction.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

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
    auto & buildQueue = city->EditBuildQueue();
    const auto & eras = GameCore::Definitions::GetEraDefinitions();
    int lastEra = 0;
    if (eras.GetCount()) lastEra = eras.GetCount() - 1;
    const auto * startEra = m_StartEra == -1 ? eras.At(0) : eras.Find(m_StartEra);
    const int startChronology = startEra->GetChronologyIndex();
    const auto * endEra = m_EndEra == -1 ? eras.At(lastEra) : eras.Find(m_EndEra);
    const int endChronology = endEra->GetChronologyIndex();

    const auto & units = GameCore::Definitions::GetUnitDefinitions();
    auto it = units.begin();
    const auto end = units.end();
    for (; it != end; ++it) {
        const auto unitType = (*it)->GetCollectionIndex();
        const auto * formationClass = (*it)->GetFormationClass();
        if (!formationClass || GameCore::Definition::Utility::NameToFormationClassType(
                GameCore::Utilities::MakeHash(formationClass)) == GameCore::FormationClassTypes::FORMATION_CLASS_CIVILIAN)
            continue;

        bool matches = false;
        if (!(*it)->GetPrereqCivicReference()) {
            matches = true;
        } else {
            const auto * civic = (*it)->GetPrereqCivicReference();
            const int chronology = civic->GetEraReference()->GetChronologyIndex();
            matches = startChronology <= chronology && endChronology >= chronology;
        }
        if ((*it)->GetPrereqTechReference()) {
            const auto * technology = (*it)->GetPrereqTechReference();
            const int chronology = technology->GetEraReference()->GetChronologyIndex();
            int techMatches = 0;
            if (endChronology >= chronology) techMatches = matches;
            if (startChronology <= chronology) matches = techMatches;
            else matches = false;
        }
        if ((*it)->GetPromotionClass()) {
            if (std::strcmp(m_PromotionClass.c_str(), "XXX_NO_PROMOTION_CLASS_GIVEN_XXX") != 0) {
                if (std::strcmp(m_PromotionClass.c_str(), (*it)->GetPromotionClass()) != 0) matches = false;
            }
        }
        if (matches) buildQueue.ChangeProductionModifier(GameCore::UnitTypes(unitType), m_Amount);
    }
    return true;
}

// Linux XP2 RVA 0x2345de0
bool AdjustCityAllMilitaryUnitsProduction::Remove(GameEffects::CityReference city) {
    auto & buildQueue = city->EditBuildQueue();
    const auto & eras = GameCore::Definitions::GetEraDefinitions();
    int lastEra = 0;
    if (eras.GetCount()) lastEra = eras.GetCount() - 1;
    const auto * startEra = m_StartEra == -1 ? eras.At(0) : eras.Find(m_StartEra);
    const int startChronology = startEra->GetChronologyIndex();
    const auto * endEra = m_EndEra == -1 ? eras.At(lastEra) : eras.Find(m_EndEra);
    const int endChronology = endEra->GetChronologyIndex();

    const auto & units = GameCore::Definitions::GetUnitDefinitions();
    auto it = units.begin();
    const auto end = units.end();
    for (; it != end; ++it) {
        const auto unitType = (*it)->GetCollectionIndex();
        const auto * formationClass = (*it)->GetFormationClass();
        if (!formationClass || GameCore::Definition::Utility::NameToFormationClassType(
                GameCore::Utilities::MakeHash(formationClass)) == GameCore::FormationClassTypes::FORMATION_CLASS_CIVILIAN)
            continue;

        bool matches = false;
        if (!(*it)->GetPrereqCivicReference()) {
            matches = true;
        } else {
            const auto * civic = (*it)->GetPrereqCivicReference();
            const int chronology = civic->GetEraReference()->GetChronologyIndex();
            matches = startChronology <= chronology && endChronology >= chronology;
        }
        if ((*it)->GetPrereqTechReference()) {
            const auto * technology = (*it)->GetPrereqTechReference();
            const int chronology = technology->GetEraReference()->GetChronologyIndex();
            int techMatches = 0;
            if (endChronology >= chronology) techMatches = matches;
            if (startChronology <= chronology) matches = techMatches;
            else matches = false;
        }
        if ((*it)->GetPromotionClass()) {
            if (std::strcmp(m_PromotionClass.c_str(), "XXX_NO_PROMOTION_CLASS_GIVEN_XXX") != 0) {
                if (std::strcmp(m_PromotionClass.c_str(), (*it)->GetPromotionClass()) != 0) matches = false;
            }
        }
        if (matches) buildQueue.ChangeProductionModifier(GameCore::UnitTypes(unitType),
            static_cast<int>(0u - static_cast<unsigned int>(m_Amount)));
    }
    return true;
}

} // namespace GameEffects::Effects
