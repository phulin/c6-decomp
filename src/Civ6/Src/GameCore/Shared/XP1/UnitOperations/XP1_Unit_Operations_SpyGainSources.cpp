#include "Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpyGainSources.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Rules/Espionage/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/XP1/SpyGainSources.cpp.h"

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dbde90
void SpyGainSources::Register() {
    Manager::Edit().Register(Create());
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
