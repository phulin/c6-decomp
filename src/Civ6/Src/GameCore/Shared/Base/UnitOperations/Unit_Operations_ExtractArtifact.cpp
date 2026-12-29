#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_ExtractArtifact.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9d7e0
void ExtractArtifact::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d9d850
UnitOperationTypes ExtractArtifact::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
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
            0xb6b48d9cu, pkUnit->GetX(), pkUnit->GetY());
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
        pkUnit->GetOwner(), 0x6819cf98u);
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
        0x9d4424f5u, pkUnit->GetComponentID());
    GameCore::Game::Instance * game = GameCore::Context::Globals::GetGame();
    if (greatWork != static_cast<GameCore::GreatWorkTypes>(-1))
        game->GetSignals().OnArtifactExtracted.Dispatch(pkUnit, plot, greatWork);
    pkUnit->FinishMoves();
    kCallerData.bDelete = true;
}

// Linux XP2 RVA 0x2d9d810
ExtractArtifact * ExtractArtifact::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_OPERATIONS("Unit_Operations_ExtractArtifact.cpp"),
        41, 51, 0) ExtractArtifact();
}

// Linux XP2 RVA 0x2d9d880
ExtractArtifact::ExtractArtifact() {
    m_uiOperationTypeHash = GetOperationHash();
}

} // namespace GameCore::Unit::Operations
