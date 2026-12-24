#include "GameCore/Unit/Operations/ExtractArtifact.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Game/Culture.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Unit/Archaeology.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9d7e0
void ExtractArtifact::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d9d810
ExtractArtifact * ExtractArtifact::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_ExtractArtifact.cpp",
        41, 51, 0) ExtractArtifact();
}

// Linux XP2 RVA 0x2d9d850
UnitOperationTypes ExtractArtifact::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9d880
ExtractArtifact::ExtractArtifact() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2d9d8b0
bool ExtractArtifact::CanStart(const GameCore::Unit::Instance * pkUnit,
                               const Operation &,
                               const GameCore::Map::Plot::Instance * pkPlot,
                               bool,
                               ResultsType *) const {
    bool canStart = false;
    const auto * unit = GameCore::Definitions::GetUnitDefinitions().At(
        static_cast<unsigned>(pkUnit->GetType()));
    if (!unit || !unit->IsExtractsArtifacts()) return canStart;
    if (pkUnit->GetArchaeology().GetArtifactIndex() >= 0) return canStart;

    const auto & resources = GameCore::Definitions::GetResourceDefinitions();
    const auto * resource = resources.Find(GameCore::Utilities::MakeHash("RESOURCE_ANTIQUITY_SITE"));
    const auto antiquitySite = resource->GetCollectionIndex();
    canStart = true;
    if (pkPlot->GetResourceType() != static_cast<GameCore::ResourceTypes>(antiquitySite)) {
        resource = resources.Find(GameCore::Utilities::MakeHash("RESOURCE_SHIPWRECK"));
        const auto shipwreck = resource->GetCollectionIndex();
        if (pkPlot->GetResourceType() != static_cast<GameCore::ResourceTypes>(shipwreck) ||
            !pkUnit->GetArchaeology().IsCanExtractSeaArtifacts())
            canStart = false;
    }
    return canStart;
}

// Linux XP2 RVA 0x2d9d990
void ExtractArtifact::Start(GameCore::Unit::Instance * pkUnit,
                            const Node &,
                            StartData & kCallerData) {
    GameCore::Map::Instance * map = GameCore::Context::Globals::EditMap();
    if (GameCore::Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xb6b48d9cu), pkUnit->GetX(), pkUnit->GetY());
    }

    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID(), 0);
    if (GameCore::Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit)) {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0x981a9186u, 0x438e7ea2u), pkUnit->GetComponentID());
    }

    GameCore::Map::Resource::Builder & resourceBuilder = map->GetResourceBuilder();
    GameCore::Map::Plot::Instance * plot = map->EditPlot(pkUnit->GetLocation());
    resourceBuilder.SetResourceType(plot, static_cast<GameCore::ResourceTypes>(-1), 0);
    const int artifact = GameCore::Game::Archaeology::Get().GetObjectAtPlot(plot->GetIndex());
    pkUnit->EditArchaeology().SetArtifactIndex(artifact);
    pkUnit->EditArchaeology().SetChoosingArtifact(true);

    GameCore::Reporting::Notification::Send(
        pkUnit->GetOwner(), GameCore::Reporting::Notification::Type(0x6819cf98u));
    const GameCore::GreatWorkTypes greatWork =
        GameCore::Game::Archaeology::Get().AssignArtifactType(plot);
    GameCore::Game::Culture::Edit().AddArtifactToArchaeologist(pkUnit, true, greatWork);

    if (plot->GetOwner() != static_cast<GameCore::PlayerTypes>(-1) && plot->GetOwner() != pkUnit->GetOwner() &&
        !GameCore::Context::Globals::GetPlayer(plot->GetOwner()).IsAtWarWith(pkUnit->GetOwner())) {
        const int turn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
        GameCore::Context::Globals::EditPlayer(plot->GetOwner()).EditDiplomacy().AddIncursionData(
            pkUnit->GetOwner(), GameCore::PromiseTypes::PROMISE_DONT_DIG_UP_MY_ARTIFACTS, turn);
        GameCore::Context::Globals::EditPlayer(plot->GetOwner()).EditDiplomacy().UpdatePromise(
            pkUnit->GetOwner(), GameCore::PromiseTypes::PROMISE_DONT_DIG_UP_MY_ARTIFACTS);
    }

    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0x9d4424f5u), pkUnit->GetComponentID());
    GameCore::Game::Instance * game = GameCore::Context::Globals::GetGame();
    if (greatWork != static_cast<GameCore::GreatWorkTypes>(-1))
        game->GetSignals().OnArtifactExtracted.Dispatch(pkUnit, plot, greatWork);
    pkUnit->FinishMoves();
    kCallerData.bDelete = true;
}

} // namespace GameCore::Unit::Operations
