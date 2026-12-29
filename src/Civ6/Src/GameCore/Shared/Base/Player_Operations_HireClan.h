#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Barbarian { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player::Operations { struct Request; }
namespace GameCore::Unit { class Instance; }
namespace Localization { class String; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Core/Common/Player_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Player::Operations {

class HireClan : public GameCore::Player::Operations::BaseHandler {
public:
    // XP2 declaration 0x26a4dc0
    HireClan();
    // XP2 declaration 0x26a58b0
    virtual ~HireClan() = default;
    // XP2 declaration 0x26a4de0
    virtual bool CanStart(bool bIsExclusionTest, GameCore::Player::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x26a50a0
    virtual void Start();
    // XP2 declaration 0x26a55d0
    virtual bool MakeRequest(GameCore::PlayerTypes ePlayer, const GameCore::Player::Operations::ParameterMap & kParameters, GameCore::Player::Operations::Request * pkRequest) const;
    // XP2 declaration 0x26a5620
    virtual Localization::String GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const;
    // XP2 declaration 0x26a5780
    virtual bool Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x26a5790
    virtual bool Read(::Serialization::IStream & loadFrom);
    // XP2 declaration 0x26a57a0
    static GameCore::Player::Operations::BaseHandler * Create();
protected:
    // XP2 declaration 0x26a5390
    const GameCore::Map::Plot::Instance * FindSpawnPlot(const GameCore::Barbarian::Instance & kTribe, GameCore::Unit::Instance * pkUnit) const;
};

} // namespace GameCore::Player::Operations

namespace GameCore::Player::Operations {

} // namespace GameCore::Player::Operations

#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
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
