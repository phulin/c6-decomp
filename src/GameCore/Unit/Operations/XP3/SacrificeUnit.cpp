#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/XP3/SacrificeUnit.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/UnitOperation_XP2.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/SharedParameters/Instance.hpp"
#include "GameCore/SharedParameters/Location0.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/Unit/Operations/Types/TypeHash.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Functions.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "GameCore/Message/Signal.inl"
#include "Platform/Memory.hpp"
#include <EASTL/fixed_vector.h>

namespace GameCore::Unit::Operations::XP3 {

// Linux XP2 RVA 0x2dab700
void SacrificeUnit::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dab730
XP3::SacrificeUnit * SacrificeUnit::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/UnitOperations/Unit_Operations_SacrificeUnit.cpp",
        43, 51, 0) SacrificeUnit();
}

// Linux XP2 RVA 0x2dab7a0
SacrificeUnit::SacrificeUnit() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dac010
SharedParameters::InstanceRef SacrificeUnit::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/UnitOperations/Unit_Operations_SacrificeUnit.cpp",
        227, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2dac3a0
XP3::SacrificeUnit::ClassParameters * SacrificeUnit::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2dac3b0
const XP3::SacrificeUnit::ClassParameters * SacrificeUnit::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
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
    if (!pkResults) return true;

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

// Linux XP2 RVA 0x2dabb40
bool SacrificeUnit::IsValidTile(GameCore::PlotCoord kTile,
    const GameCore::Unit::Instance * pkUnit) const {
    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
    const GameCore::Map::Feature::Manager & kFeatures = GameCore::Map::Feature::Manager::Edit();
    if (!pkMap) return false;
    const GameCore::Map::Plot::Instance * pkPlot = pkMap->GetPlot(kTile);
    if (!pkPlot) return false;
    if (!kFeatures.IsTileEruptionSusceptible(pkPlot->GetIndex())) return false;

    const GameCore::Map::UnitContainer & kUnits = pkMap->GetUnits();
    const auto & aUnits = kUnits.GetUnits(kTile, pkUnit->GetLocationLayer());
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
    const GameCore::Map::UnitContainer & kUnits = pkMap->GetUnits();
    const auto & aUnitIDs = kUnits.GetUnits(kLocation, pkUnit->GetLocationLayer());
    auto it = aUnitIDs.begin();
    const auto end = aUnitIDs.end();
    for (; it != end; ++it) {
        GameCore::Unit::Instance * pkTarget = GameCore::Unit::CManager::EditUnit(*it);
        if (pkTarget->GetOwner() != pkUnit->GetOwner()) continue;
        if (pkTarget->GetCombat(true) == 0) continue;
        if (pkTarget->GetFormationClass() != static_cast<GameCore::FormationClassTypes>(0)) continue;

        GameCore::Context::Globals::GetGame()->GetSignals().OnUnitSacrificed.Dispatch(pkTarget, pkUnit);
        GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0xee3a2c37u),
            pkTarget->GetComponentID(), pkTarget->GetLocation());
        GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0xc1300ee7u),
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

// Linux XP2 RVA 0x2dabeb0
bool SacrificeUnit::MakeRequest(GameCore::Player::UnitID kUnitID, GameCore::Unit::Operations::Request * pkRequest) {
    const auto * pkHandler = static_cast<const SacrificeUnit *>(
        Manager::Get().GetHandlerFromHash(Types::TypeHash::SOOTHSAYER_SACRIFICE));
    if (!pkHandler) return false;
    pkRequest->eOperation = pkHandler->GetType();
    pkRequest->pkParameters = pkHandler->MakeParameters();
    return true;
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
