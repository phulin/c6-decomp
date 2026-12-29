#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Player_Operations_HireClan.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/InitializationParameters.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Player/Operations/HireClan.cpp.h"

namespace GameCore::Player::Operations {

// Linux XP2 RVA 0x26a50a0
void HireClan::Start() {
    const int iPlot = m_kParameters.GetVariant(0xd893a64u);
    const auto * pkPlot = Context::Globals::GetMap()->GetPlot(iPlot);
    const PlotCoord kOperationLocation = pkPlot->GetLocation();
    auto & kManager = Barbarian::Manager::Edit();
    auto * pkTribe = kManager.GetTribeByCampLocation(kOperationLocation);
    if (!pkTribe) return;
    const auto eUnitType = kManager.GetClansManager().SelectBestTribeHireUnit(*pkTribe);
    if (eUnitType == static_cast<UnitTypes>(-1)) return;

    const auto * pkUnitDefinition = Definitions::GetUnitDefinitions().At(
        static_cast<uint32_t>(eUnitType));
    if (!pkUnitDefinition) return;

    auto & kPlayer = Context::Globals::EditPlayer(m_ePlayer);
    Unit::InitializationParameters kParameters;
    kParameters.m_eUnitTypeHash = pkUnitDefinition->GetTypeHash();
    auto * pkUnit = kPlayer.EditUnits().Create(kParameters);
    if (!pkUnit) return;

    const auto * pkSpawnPlot = FindSpawnPlot(*pkTribe, pkUnit);
    PlotCoord kSpawnLocation;
    if (Unit::Placement::IsValidLocation(pkUnit, pkSpawnPlot->GetLocation(), 16,
            &kSpawnLocation, 0x7fffffff, {})) {
        Unit::Placement::Set(pkUnit, kSpawnLocation, 1, 0);
    }

    Unit::Manager::Edit().RestoreMovement(pkUnit->EditFormation());

    const int iCost = kManager.GetClansManager().GetHireClanGoldCost(
        pkTribe->GetTribeIndex(), m_ePlayer, eUnitType);
    if (iCost > 0) {
        kPlayer.EditTreasury().ChangeGoldBalance(FixedPointT<8>(-iCost));
    }

    const int iConversionPointChange = kManager.GetClansManager().GetOperationConversionPointChange(
        *pkTribe, m_eOperationType);
    if (iConversionPointChange) pkTribe->ChangeConversionPoints(iConversionPointChange);

    const int iCurrentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    pkTribe->EditDynamicProperties().SetVariant(0x5e92bc93u, iCurrentTurn);
    pkTribe->EditStats(m_ePlayer).m_iHireCount += 1;
    pkTribe->EditStats(m_ePlayer).m_iLastTurnHired = iCurrentTurn;
    pkTribe->EditStats(m_ePlayer).AddHiredUnit(eUnitType);

    Context::Globals::GetGame()->GetSignals().OnBarbarianTribeHired.Dispatch(
        pkTribe, m_ePlayer, eUnitType);
    Reporting::Event::Send(0xca77a9e6u, kOperationLocation,
        pkTribe->GetTribeIndex(), static_cast<int>(m_ePlayer));
}

} // namespace GameCore::Player::Operations

namespace GameCore::Player::Operations {

BaseHandler * HireClan::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE("Player_Operations_HireClan.cpp"),
        305, 51, 0) HireClan();
}

} // namespace GameCore::Player::Operations
