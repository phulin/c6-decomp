#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/Unit_Operations_CauseDisaster.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

namespace Localization { String Lookup(const char * key); }

namespace GameCore::Unit::Operations::XP3 {

// Linux XP2 RVA 0x2d99400
void CauseDisaster::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d994d0
bool CauseDisaster::CanStart(const GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Operation &,
    const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest,
    GameCore::Unit::Operations::ResultsType * pkResults) const {
    if (!pkUnit || pkUnit->GetDisasterCharges() <= 0 || !pkUnit->CanMove()) return false;

    const auto * pkUnitDefinition = GameCore::Definitions::GetUnitDefinitions().Find(
        static_cast<unsigned>(pkUnit->GetType()));
    if (pkUnitDefinition) {
        const auto * pkUnitXP2Definition = GameCore::Definitions::GetUnit_XP2Definitions().Find(
            pkUnitDefinition->GetTypeHash());
        if (!pkUnitXP2Definition) return false;
        bool canStart = pkUnitXP2Definition->IsCanCauseDisasters();
        if (!canStart || bIsExclusionTest) return canStart;

        const auto & player = GameCore::Player::Manager::Get().GetPlayer(pkUnit->GetOwner());
        if (pkResults && player.IsValid() &&
            !player.GetDiplomacy().IsAtWarWith(pkPlot->GetOwner()) &&
            player.GetID() != pkPlot->GetOwner() &&
            pkPlot->GetOwner() != static_cast<GameCore::PlayerTypes>(-1)) {
            const auto text = Localization::Lookup("LOC_ACTIVATE_BLOCKER_NOT_VALID_TERRITORY_TILE");
            GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
        }

        canStart = GameCore::Game::RandomEvents::Get().IsPossibleToTriggerEventForTile(
            pkUnit->GetOwner(), pkPlot->GetIndex());
        if (canStart > 0) return canStart;
        if (pkResults) {
            const auto text = Localization::Lookup("LOC_ACTIVATE_BLOCKER_NOT_VALID_DISASTER_TILE");
            GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
        }
        return canStart;
    }
    return false;
}

// Linux XP2 RVA 0x2d996b0
void CauseDisaster::Start(GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Node &, GameCore::Unit::Operations::StartData &) {
    if (!pkUnit || !pkUnit->GetPlot()) return;

    GameCore::Game::PossibleEventList possibleEvents =
        GameCore::Game::RandomEvents::Get().GetPossibleTriggerableEventsForTile(
            pkUnit->GetOwner(), pkUnit->GetPlot()->GetIndex());
    GameCore::Game::PossibleEvent event = ChooseEvent(possibleEvents);
    event.m_iLocationPlotIndex = pkUnit->GetPlot()->GetIndex();

    if (GameCore::Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        GameCore::Reporting::Event::Send(
            0xb6b48d9cu, pkUnit->GetX(), pkUnit->GetY());
    }
    const bool bVisible =
        GameCore::Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit->GetLocation());
    (void)bVisible;
    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID(), 0);

    GameCore::Game::RandomEvents::Edit().ApplyEvent(event);
    pkUnit->ChangeDisasterCharges(-1);

    auto & player = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    const auto * operation = GameCore::Definitions::GetUnitOperation_XP2Definitions().Find(
        GetOperationHash());
    if (operation) {
        GameCore::Game::Climate::Manager::Edit().SequesterCarbon(
            pkUnit->GetOwner(), -operation->GetCO2Production());
    }

    if (pkUnit->GetDisasterCharges() <= 0) {
        GameCore::Reporting::Event::Send(
            0xc1300ee7u, pkUnit->GetComponentID(), 0);
        player.EditUnits().DelayedDestroy(pkUnit);
    } else {
        pkUnit->FinishMoves();
    }
}

// Linux XP2 RVA 0x2d99910
bool CauseDisaster::MakeRequest(GameCore::Player::UnitID kUnitID, GameCore::Unit::Operations::Request * pkRequest) {
    const auto * pkHandler = static_cast<const CauseDisaster *>(Manager::Get().GetHandlerFromHash(Types::TypeHash::CAUSE_DISASTER));
    if (pkHandler) {
        pkRequest->eOperation = pkHandler->GetType();
        pkRequest->pkParameters = pkHandler->MakeParameters();
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d99430
XP3::CauseDisaster * CauseDisaster::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_XP2_UNIT_OPERATIONS("Unit_Operations_CauseDisaster.cpp"),
        39, 51, 0) CauseDisaster();
}

// Linux XP2 RVA 0x2d994a0
CauseDisaster::CauseDisaster() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2d998d0
GameCore::Game::PossibleEvent & CauseDisaster::ChooseEvent(
    GameCore::Game::PossibleEventList & kPossibleEvents) {
    return kPossibleEvents[GameCore::Game::Instance::Edit().GetRandNum(
        static_cast<GameCore::IntRange>(kPossibleEvents.size()), "Soothsayer Event Roll")];
}

} // namespace GameCore::Unit::Operations::XP3
