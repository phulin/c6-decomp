#include "Civ6/Src/GameCore/Shared/Base/Player_Operations_RansomClan.h"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Player/Operations/RansomClan.cpp.h"

namespace GameCore::AI {
extern AiEvent AI_EVENT_UNIT_CAPTURED;
}

namespace GameCore::Player::Operations {

// Linux XP2 RVA 0x26a6590
void RansomClan::Start() {
    int iPlotIndex = m_kParameters.GetVariant(0xd893a64u);
    const Map::Instance * pkMap = Context::Globals::GetMap();
    const Map::Plot::Instance * const pkPlot = pkMap->GetPlot(iPlotIndex);
    const PlotCoord kLocation = pkPlot->GetLocation();
    auto & kBarbarianManager = Barbarian::Manager::Edit();
    auto * pkTribe = kBarbarianManager.GetTribeByCampLocation(kLocation);
    if (!pkTribe) return;

    auto & kPlayer = Context::Globals::EditPlayer(m_ePlayer);
    auto * pkCity = kPlayer.GetCities().FindClosest(pkPlot, true, m_ePlayer);
    if (!pkCity) return;

    auto * pkRansomUnit = pkTribe->FindFirstRansomUnit(m_ePlayer);
    if (!pkRansomUnit) return;

    const UnitTypes eRansomUnit = pkRansomUnit->GetType();
    Player::ComponentID kPreRansomUnitID(pkRansomUnit->GetComponentID());
    [[maybe_unused]] PlayerTypes ePreRansomOwner = pkRansomUnit->GetOwner();

    const int iGoldCost = kBarbarianManager.GetClansManager().GetRansomClanGoldCost(
        pkTribe->GetTribeIndex(), m_ePlayer, pkRansomUnit);
    kPlayer.EditTreasury().ChangeGoldBalance(FixedPointT<8>(-iGoldCost));

    auto * pkRecoveredUnit = Unit::Manager::Edit().InitUnit(
        &kPlayer, eRansomUnit, pkCity->GetLocation());
    if (!pkRecoveredUnit) return;

    pkRecoveredUnit->SetOriginalOwner(kPlayer.GetID());
    pkRecoveredUnit->FinishMoves();
    pkRecoveredUnit->SetProcessedTurn(true);

    {
        AI::GameModifierAnalysis treeTrigger;
        treeTrigger.UnitList.push_back(pkRecoveredUnit->GetID());
        if (pkRecoveredUnit->GetAiController() == -1)
            treeTrigger.UnitList.push_back(pkRecoveredUnit->GetID());

        Context::Globals::GetGame()->GetSignals().OnUnitInitialized.Dispatch(pkRecoveredUnit, nullptr);
        kPlayer.GetSignals().OnAiUnitEvent.Dispatch(AI::AI_EVENT_UNIT_CAPTURED, &treeTrigger);
    }

    Unit::Manager::Edit().Kill(pkRansomUnit, false, static_cast<PlayerTypes>(-1));

    const int iConversionPointsChange = kBarbarianManager.GetClansManager().GetOperationConversionPointChange(
        *pkTribe, m_eOperationType);
    if (iConversionPointsChange) pkTribe->ChangeConversionPoints(iConversionPointsChange);

    ++pkTribe->EditStats(m_ePlayer).m_iRansomCount;
    int iCurrentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    pkTribe->EditStats(m_ePlayer).m_iLastTurnRansomed = iCurrentTurn;

    Context::Globals::GetGame()->GetSignals().OnBarbarianTribeUnitRansomed.Dispatch(
        pkTribe, pkRecoveredUnit, m_ePlayer);
    Reporting::Event::Send(0xa172bfau, kLocation,
        pkTribe->GetTribeIndex(), static_cast<int>(m_ePlayer), static_cast<int>(eRansomUnit));
}

} // namespace GameCore::Player::Operations

namespace GameCore::Player::Operations {

BaseHandler * RansomClan::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE("Player_Operations_RansomClan.cpp"),
        210, 51, 0) RansomClan();
}

} // namespace GameCore::Player::Operations
