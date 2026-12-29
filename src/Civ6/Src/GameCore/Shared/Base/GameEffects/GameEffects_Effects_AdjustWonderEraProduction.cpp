#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustWonderEraProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderEraProduction>> autoregAdjustWonderEraProduction;
}
