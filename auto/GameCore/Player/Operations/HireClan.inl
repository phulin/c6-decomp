#pragma once
#include "GameCore/Player/Operations/HireClan.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/City/CManager.hpp"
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
namespace GameCore::Player::Operations {
inline BaseHandler * HireClan::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Player_Operations_HireClan.cpp",
        305, 51, 0) HireClan();
}
}
namespace GameCore::Player::Operations {
inline HireClan::HireClan() {
    m_eOperationType = Types::TypeHash::HIRE_CLAN;
}
}
namespace GameCore::Player::Operations {
inline bool HireClan::CanStart(bool bIsExclusionTest, ResultsType * pkResults) const {
    if (!Barbarian::Manager::Get().GetClansManager().IsActive()) return false;

    int iPlotIndex = m_kParameters.GetVariant(0xd893a64u);
    const Map::Instance * pkMap = Context::Globals::GetMap();
    const Map::Plot::Instance * const pkPlot = pkMap->GetPlot(iPlotIndex);
    if (!pkPlot) return false;

    auto * pkTribe = Barbarian::Manager::Edit().GetTribeByCampLocation(pkPlot->GetLocation());
    if (!pkTribe) return false;

    if (pkResults) {
        const Localization::String text = GetOperationHelpText(*pkTribe);
        Reporting::AddString(*pkResults, 0xa3540d8du, text);
    }

    const Definition::BarbarianTribe * const pkTribeInfo =
        Definitions::GetBarbarianTribeDefinitions().At(
            static_cast<uint32_t>(pkTribe->GetTribeType()));
    if (!pkTribeInfo) return false;

    auto & kBarbarianManager = Barbarian::Manager::Edit();
    int iInterval = Barbarian::Manager::Get().GetClansManager().GetOperationInterval(
        *pkTribe, m_eOperationType);
    if (iInterval > 0) {
        int iLastTurnHired = pkTribe->GetStats(m_ePlayer).m_iLastTurnHired;
        if (iLastTurnHired >= 0) {
            int iTurnsSinceLastHire = Context::Globals::GetGame()->GetCurrentGameTurn()
                - iLastTurnHired;
            if (iTurnsSinceLastHire < iInterval) {
                if (pkResults) {
                    Localization::String text("LOC_UNITCOMMAND_FAILURE_CLANS_RECENTLY_HIRED");
                    text << (iInterval - iTurnsSinceLastHire);
                    Reporting::AddString(*pkResults, 0x87150719u, text);
                }
                return bIsExclusionTest;
            }
        }
    }

    const UnitTypes eUnitToHire = kBarbarianManager.GetClansManager().SelectBestTribeHireUnit(
        *pkTribe);
    if (eUnitToHire == static_cast<UnitTypes>(-1)) return false;

    int iGoldCost = kBarbarianManager.GetClansManager().GetHireClanGoldCost(
        pkTribe->GetTribeIndex(), m_ePlayer, eUnitToHire);
    if (iGoldCost < 0) return false;
    if (iGoldCost == 0) return true;

    const auto & kPlayer = Context::Globals::GetPlayer(m_ePlayer);
    if (kPlayer.GetTreasury().GetGoldBalance() < FixedPointT<8>(iGoldCost)) {
        if (pkResults) {
            Localization::String text("LOC_OPERATION_FAILURE_NOT_ENOUGH_GOLD");
            text << iGoldCost;
            Reporting::AddString(*pkResults, 0x87150719u, text);
        }
        return bIsExclusionTest;
    }
    return true;
}
}
namespace GameCore::Player::Operations {
inline const Map::Plot::Instance * HireClan::FindSpawnPlot(
    const Barbarian::Instance & kTribe, Unit::Instance * pkUnit) const {
    const auto * pkContextMap = Context::Globals::GetMap();
    const auto * pkCampPlot = pkContextMap->GetPlot(kTribe.GetCampLocation());
    if (!pkCampPlot) return nullptr;

    auto * pkCity = Context::Globals::GetPlayer(m_ePlayer).GetCities().FindClosest(
        pkCampPlot, true, m_ePlayer);
    const auto eCampImprovement = Context::Globals::GetMap()->GetImprovementBuilder()
        .GetBarbarianCampImprovement();
    const auto & kMap = Map::Get();
    const auto * pkBestPlot = kMap.GetPlot(pkCity->GetLocation());
    int iBestDistance = 0x7fffffff;

    for (int i = 0; i < City::CityHexspace::GetNumPlots(); ++i) {
        const auto * pkCandidate = City::CityHexspace::GetPlotFromCityIndex(pkCity, i);
        if (!pkCandidate) continue;
        if (pkCandidate->GetOwner() != m_ePlayer) continue;
        if (pkCandidate->GetUnitCount() > 0) continue;
        if (pkCandidate->IsImpassable()) continue;
        if (pkCandidate->IsMountain()) continue;
        if (pkCandidate->GetImprovementType() == eCampImprovement) continue;
        if (pkUnit && !Unit::Placement::IsValidLocation(
                pkUnit, pkCandidate->GetLocation(), 0, nullptr, 0x7fffffff, {})) continue;

        const int iDistance = kMap.GetPlotDistance(
            pkCandidate->GetLocation(), kTribe.GetCampLocation());
        if (iDistance < iBestDistance) {
            iBestDistance = iDistance;
            pkBestPlot = pkCandidate;
        }
    }
    return pkBestPlot;
}
}
namespace GameCore::Player::Operations {
inline bool HireClan::MakeRequest(PlayerTypes ePlayer, const ParameterMap & kParameters, Request * pkRequest) const {
    if (!pkRequest || !BaseHandler::MakeRequest(ePlayer, kParameters, pkRequest)) return false;
    pkRequest->EditParameters() = kParameters;
    return true;
}
}
namespace GameCore::Player::Operations {
inline bool HireClan::Write(::Serialization::OStream & saveTo) const {
    return true;
}
}
namespace GameCore::Player::Operations {
inline bool HireClan::Read(::Serialization::IStream & loadFrom) {
    return true;
}
}
namespace GameCore::Player::Operations {
inline Localization::String HireClan::GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const {
    const Barbarian::ClansManager & clans = Barbarian::Manager::Get().GetClansManager();
    const GameCore::UnitTypes eUnit = clans.SelectBestTribeHireUnit(kTribe);
    const int iCost = clans.GetHireClanGoldCost(kTribe.GetTribeIndex(), m_ePlayer, eUnit);
    const int iInterval = clans.GetOperationInterval(kTribe, m_eOperationType);
    const int iPoints = clans.GetOperationConversionPointChange(kTribe, m_eOperationType);
    Localization::String text("LOC_UNITCOMMAND_TREAT_WITH_CLAN_HIRE_HELP");
    text << iCost;
    text << std::abs(iPoints);
    text << iInterval;
    if (eUnit != GameCore::UnitTypes(-1)) {
        if (const auto * pkDefinition = Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnit))) {
            text << pkDefinition->GetName();
            if (const Map::Plot::Instance * pkPlot = FindSpawnPlot(kTribe, nullptr)) {
                if (const City::Instance * pkCity = City::CManager::GetCity(pkPlot->GetCityAttributes().GetOwningCity()))
                    text << pkCity->GetName();
            }
        }
    }
    return text;
}
}
