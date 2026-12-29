#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/Unit_Operations_SacrificeUnit.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation_XP2.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/XP3/SacrificeUnit.cpp.h"
#include <EASTL/fixed_vector.h>

namespace GameCore::Unit::Operations::XP3 {

// Linux XP2 RVA 0x2dab700
void SacrificeUnit::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dac010
SharedParameters::InstanceRef SacrificeUnit::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_XP2_UNIT_OPERATIONS("Unit_Operations_SacrificeUnit.cpp"),
        227, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2dab7d0
bool SacrificeUnit::CanStart(const GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Operation & kRequest,
    const GameCore::Map::Plot::Instance *, bool bIsExclusionTest,
    GameCore::Unit::Operations::ResultsType * pkResults) const {
    if (!pkUnit->CanMove()) return false;

    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
    const GameCore::PlotCoord kUnitLocation(pkUnit->GetLocation());
    if (!pkMap) return false;
    if (!kUnitLocation.IsValid()) return false;
    if (bIsExclusionTest) return true;

    const GameCore::SharedParameters::Instance * pkParameters = kRequest.pkParameters.get();
    const GameCore::PlotCoord kTargetLocation = pkParameters
        ? GetParameters(pkParameters)->AsLocation() : GameCore::PlotCoord();
    if (kTargetLocation.IsValid()) {
        if (pkMap->GetPlotDistance(kUnitLocation, kTargetLocation) <= 1) {
            return IsValidTile(kTargetLocation, pkUnit);
        }
        return false;
    }
    if (pkResults) {
        eastl::fixed_vector<int, 7> aValidPlotIndices;
        if (IsValidTile(kUnitLocation, pkUnit)) {
            static_cast<eastl::fixed_vector<int, 7>::base_type &>(aValidPlotIndices)
                .push_back(pkUnit->GetPlot()->GetIndex());
        }
        pkMap->IterateRing(pkMap->GetPlot(kUnitLocation), 1,
            // Linux XP2 RVA 0x2dac170
            [pkUnit, &aValidPlotIndices, pkMap, this](const GameCore::Map::Plot::Instance * pkPlot) {
                if (IsValidTile(pkPlot->GetLocation(), pkUnit)) {
                    static_cast<eastl::fixed_vector<int, 7>::base_type &>(aValidPlotIndices)
                        .push_back(pkPlot->GetIndex());
                }
            });

        eastl::fixed_vector<unsigned int, 7> aPlotFlags;
        for (int aLocation : aValidPlotIndices) {
            static_cast<eastl::fixed_vector<unsigned int, 7>::base_type &>(aPlotFlags)
                .push_back(0x34fec04du);
        }
        pkResults->SetVariant(0x7341ab55, &aValidPlotIndices.front(),
            static_cast<unsigned int>(aValidPlotIndices.size()));
        pkResults->SetVariant(0x257d8b5f, &aPlotFlags.front(),
            static_cast<unsigned int>(aPlotFlags.size()));
        if (aPlotFlags.size() == 0) {
            auto szString = Localization::Lookup("LOC_ACTIVATE_BLOCKER_NO_ADJACENT_VOLCANO");
            GameCore::Reporting::AddString(*pkResults, 0x87150719, szString);
        }
        return aValidPlotIndices.size() != 0;
    }
    return true;
}

// Linux XP2 RVA 0x2dabb40
bool SacrificeUnit::IsValidTile(GameCore::PlotCoord kTile,
    const GameCore::Unit::Instance * pkUnit) const {
    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
    const GameCore::Map::Feature::Manager & kFeatures = GameCore::Map::Feature::Manager::Edit();
    if (!pkMap) return false;
    const GameCore::Map::Plot::Instance * pkPlot = pkMap->GetPlot(kTile);
    if (!pkPlot) return false;
    if (!kFeatures.IsTileEruptionSusceptible(pkPlot->GetIndex())) return false;

    const auto & aUnits = pkMap->GetUnits().GetUnits(kTile, pkUnit->GetLocationLayer());
    auto it = aUnits.begin();
    const auto end = aUnits.end();
    for (; it != end; ++it) {
        const GameCore::Unit::Instance * pkTarget = GameCore::Unit::CManager::GetUnit(*it);
        if (pkTarget->GetOwner() == pkUnit->GetOwner() && pkTarget->GetCombat(true) != 0 &&
            pkTarget->GetFormationClass() == static_cast<GameCore::FormationClassTypes>(0)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2dabc80
void SacrificeUnit::Start(GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Node & kNode,
    GameCore::Unit::Operations::StartData & kCallerData) {
    kCallerData.bDelete = true;
    const GameCore::SharedParameters::Instance * pkParameters = kNode.pkParameters.get();
    const GameCore::PlotCoord kLocation = pkParameters
        ? GetParameters(pkParameters)->AsLocation() : GameCore::PlotCoord();
    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
    const GameCore::PlayerTypes eOwner = pkUnit->GetOwner();
    GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(eOwner);
    if (!pkMap) return;

    const auto * pkOperationDefinition = GameCore::Definitions::GetUnitOperation_XP2Definitions().Find(
        GetOperationHash());
    const auto & aUnitIDs = pkMap->GetUnits().GetUnits(kLocation, pkUnit->GetLocationLayer());
    auto it = aUnitIDs.begin();
    const auto end = aUnitIDs.end();
    for (; it != end; ++it) {
        GameCore::Unit::Instance * pkTarget = GameCore::Unit::CManager::EditUnit(*it);
        if (pkTarget->GetOwner() != pkUnit->GetOwner()) continue;
        if (pkTarget->GetCombat(true) == 0) continue;
        if (pkTarget->GetFormationClass() != static_cast<GameCore::FormationClassTypes>(0)) continue;

        GameCore::Context::Globals::GetGame()->GetSignals().OnUnitSacrificed.Dispatch(pkTarget, pkUnit);
        GameCore::Reporting::Event::Send(0xee3a2c37u,
            pkTarget->GetComponentID(), pkTarget->GetLocation());
        GameCore::Reporting::Event::Send(0xc1300ee7u,
            pkTarget->GetComponentID(), 0);
        kPlayer.EditUnits().DelayedDestroy(pkTarget);
        pkUnit->FinishMoves();
        if (pkOperationDefinition) {
            GameCore::Game::Climate::Manager::Edit().SequesterCarbon(
                pkUnit->GetOwner(), -pkOperationDefinition->GetCO2Production());
        }
    }
}

// Linux XP2 RVA 0x2dab770
GameCore::UnitOperationTypes SacrificeUnit::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dabf50
bool SacrificeUnit::MakeRequest(const GameCore::PlotCoord & kWhere, GameCore::Unit::Operations::Request * pkRequest) {
    const auto * pkHandler = static_cast<const SacrificeUnit *>(Manager::Get().GetHandlerFromHash(GetOperationHash()));
    if (!pkHandler) return false;
    pkRequest->eOperation = GetOperationType();
    pkRequest->pkParameters = pkHandler->MakeParameters();
    pkHandler->EditParameters(pkRequest->pkParameters.get())->SetAsLocation(kWhere);
    return true;
}

} // namespace GameCore::Unit::Operations::XP3
