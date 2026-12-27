#include "GameCore/Unit/Operations/XP1/SpyGainSources.hpp"
#include "GameCore/CivilizationLevelTypes.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/XP1/SpyGainSources.cpp.h"

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dbde90
void SpyGainSources::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dbdec0
SpyGainSources * SpyGainSources::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpyGainSources.cpp",
        31, 51, 0) SpyGainSources();
}

// Linux XP2 RVA 0x2dbdf30
UnitOperationTypes SpyGainSources::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dbdf60
SpyGainSources::SpyGainSources() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dbdf90
bool SpyGainSources::CanStart(const GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Operation &, const GameCore::Map::Plot::Instance * pkPlot,
    bool, GameCore::Unit::Operations::ResultsType *) const {
    bool bCanStart = true;
    if (pkUnit) {
        const auto * pkUnitDefinition = GameCore::Definitions::GetUnitDefinitions().At(
            static_cast<uint>(pkUnit->GetType()));
        if (pkUnitDefinition && !pkUnitDefinition->IsSpy()) goto cannot_start;
        if (!pkUnit->GetLocation().IsValid()) goto cannot_start;
        if (!pkPlot->GetLocation().IsValid()) goto cannot_start;
        if (!pkPlot->IsCity()) goto cannot_start;
        if (pkUnit->GetEspionage().GetOperation() != static_cast<GameCore::UnitOperationTypes>(-1)) goto cannot_start;
        if (pkPlot->GetOwner() == pkUnit->GetOwner()) goto cannot_start;
        if (GameCore::Context::Globals::GetPlayer(pkPlot->GetOwner()).GetDiplomacy().HasAllied(
                pkUnit->GetOwner())) goto cannot_start;
        if (GameCore::Context::Globals::GetPlayer(pkPlot->GetOwner()).GetLevel() ==
            GameCore::CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE) goto cannot_start;
        auto * pkCity = GameCore::City::CManager::EditCity(pkPlot->GetCityAttributes().GetOwningCity());
        if (GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner()).GetEspionage().GetSourceTurnsRemaining(
                pkCity) > 0) goto cannot_start;
        if (GameCore::Rules::Espionage::Get().IsCityCenterContaminated(pkCity)) goto cannot_start;
        if (GameCore::Rules::Espionage::Get().DoesPlayerHaveMissionUnderwayAt(
                pkUnit->GetOwner(), GetOperationType(), pkCity->GetLocation())) goto cannot_start;
    }
    return bCanStart;

cannot_start:
    bCanStart = false;
    return bCanStart;
}

} // namespace GameCore::Unit::Operations::XP1
