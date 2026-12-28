#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Player/Operations/HireClan.hpp"
#include "FixedPointT.inl"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/CityHexspace.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/BarbarianTribe.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Operations/Request.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Unit/InitializationParameters.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "GameCore/Message/Signal.inl"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Platform/Memory.hpp"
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
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Player_Operations_HireClan.cpp",
        305, 51, 0) HireClan();
}

} // namespace GameCore::Player::Operations
