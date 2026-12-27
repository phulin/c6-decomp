#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustWonderEraProduction.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Technology.hpp"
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
#include "au/GameEffects/Effects/AdjustWonderEraProduction.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235c700
const char * AdjustWonderEraProduction::GetTypeName() { return "EFFECT_ADJUST_WONDER_ERA_PRODUCTION"; }

// Linux XP2 RVA 0x235c710
void AdjustWonderEraProduction::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x235c720
bool AdjustWonderEraProduction::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    m_bIsWonder = args.GetBooleanValue("IsWonder", false);
    m_StartEra = static_cast<int>(
        args.GetDefinitionIndex("StartEra", GameCore::Definitions::GetEraDefinitions(), UINT32_MAX));
    m_EndEra = static_cast<int>(
        args.GetDefinitionIndex("EndEra", GameCore::Definitions::GetEraDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x235c840
bool AdjustWonderEraProduction::Apply(GameEffects::CityReference city) {
    const auto & buildings = GameCore::Definitions::GetBuildingDefinitions();
    const auto & eras = GameCore::Definitions::GetEraDefinitions();
    int lastEra = 0;
    if (eras.GetCount()) lastEra = eras.GetCount() - 1;
    const auto * startEra = m_StartEra == -1 ? eras.At(0) : eras.Find(m_StartEra);
    const int startChronology = startEra->GetChronologyIndex();
    const auto * endEra = m_EndEra == -1 ? eras.At(lastEra) : eras.Find(m_EndEra);
    const int endChronology = endEra->GetChronologyIndex();

    auto it = buildings.begin();
    const auto end = buildings.end();
    for (; it != end; ++it) {
        const auto type = GameCore::BuildingTypes((*it)->GetCollectionIndex());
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
        if (m_bIsWonder && !(*it)->IsIsWonder()) matches = false;
        if (matches) city->EditBuildQueue().ChangeProductionModifier(type, m_iAmount);
    }
    return true;
}

// Linux XP2 RVA 0x235c9f0
bool AdjustWonderEraProduction::Remove(GameEffects::CityReference city) {
    const auto & buildings = GameCore::Definitions::GetBuildingDefinitions();
    const auto & eras = GameCore::Definitions::GetEraDefinitions();
    int lastEra = 0;
    if (eras.GetCount()) lastEra = eras.GetCount() - 1;
    const auto * startEra = m_StartEra == -1 ? eras.At(0) : eras.Find(m_StartEra);
    const int startChronology = startEra->GetChronologyIndex();
    const auto * endEra = m_EndEra == -1 ? eras.At(lastEra) : eras.Find(m_EndEra);
    const int endChronology = endEra->GetChronologyIndex();

    auto it = buildings.begin();
    const auto end = buildings.end();
    for (; it != end; ++it) {
        const auto type = GameCore::BuildingTypes((*it)->GetCollectionIndex());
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
        if (m_bIsWonder && !(*it)->IsIsWonder()) matches = false;
        if (matches) city->EditBuildQueue().ChangeProductionModifier(type, 0 - m_iAmount);
    }
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustWonderEraProduction.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderEraProduction>> autoregAdjustWonderEraProduction;
}
