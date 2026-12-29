#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Barbarian { class Instance; }
namespace GameCore::Player::Operations { struct Request; }
namespace Localization { class String; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Core/Common/Player_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Player::Operations {

class BribeClan : public GameCore::Player::Operations::BaseHandler {
public:
    // XP2 declaration 0x26a4720
    BribeClan();
    // XP2 declaration 0x26a4d90
    virtual ~BribeClan() = default;
    // XP2 declaration 0x26a4740
    virtual bool CanStart(bool bIsExclusionTest, GameCore::Player::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x26a49e0
    virtual void Start();
    // XP2 declaration 0x26a4bb0
    virtual bool MakeRequest(GameCore::PlayerTypes ePlayer, const GameCore::Player::Operations::ParameterMap & kParameters, GameCore::Player::Operations::Request * pkRequest) const;
    // XP2 declaration 0x26a4c00
    virtual Localization::String GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const;
    // XP2 declaration 0x26a4cc0
    virtual bool Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x26a4cd0
    virtual bool Read(::Serialization::IStream & loadFrom);
    // XP2 declaration 0x26a4ce0
    static GameCore::Player::Operations::BaseHandler * Create();
};

} // namespace GameCore::Player::Operations

namespace GameCore::Player::Operations {

} // namespace GameCore::Player::Operations

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Goody_Hut.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Reconstruction/src/Platform/Memory.hpp"
namespace GameCore::Player::Operations {
inline BribeClan::BribeClan() {
    m_eOperationType = Types::TypeHash::BRIBE_CLAN;
}
}
namespace GameCore::Player::Operations {
inline bool BribeClan::CanStart(bool bIsExclusionTest, ResultsType * pkResults) const {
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
        int iLastTurnBribed = pkTribe->GetStats(m_ePlayer).m_iLastTurnBribed;
        if (iLastTurnBribed >= 0) {
            int iTurnsSinceLastBribe = Context::Globals::GetGame()->GetCurrentGameTurn()
                - iLastTurnBribed;
            if (iTurnsSinceLastBribe < iInterval) {
                if (pkResults) {
                    Localization::String text("LOC_UNITCOMMAND_FAILURE_CLANS_ACTIVE_BRIBE");
                    text << (iInterval - iTurnsSinceLastBribe);
                    Reporting::AddString(*pkResults, 0x87150719u, text);
                }
                return bIsExclusionTest;
            }
        }
    }

    int iGoldCost = kBarbarianManager.GetClansManager().GetBribeClanGoldCost(
        pkTribe->GetTribeIndex(), m_ePlayer);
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
inline void BribeClan::Start() {
    const int iPlot = m_kParameters.GetVariant(0xd893a64u);
    const auto * pkPlot = Context::Globals::GetMap()->GetPlot(iPlot);
    const PlotCoord kLocation = pkPlot->GetLocation();
    auto & kManager = Barbarian::Manager::Edit();
    auto * pkTribe = kManager.GetTribeByCampLocation(kLocation);
    if (!pkTribe) return;

    auto & kPlayer = Context::Globals::EditPlayer(m_ePlayer);
    const int iCost = kManager.GetClansManager().GetBribeClanGoldCost(pkTribe->GetTribeIndex(), m_ePlayer);
    kPlayer.EditTreasury().ChangeGoldBalance(FixedPointT<8>(-iCost));

    const int iInterval = kManager.GetClansManager().GetOperationInterval(*pkTribe, m_eOperationType);
    pkTribe->ChangePlayerBribeTurnsRemaining(m_ePlayer, iInterval);
    const int iConversionPoints = kManager.GetClansManager().GetOperationConversionPointChange(*pkTribe, m_eOperationType);
    if (iConversionPoints) pkTribe->ChangeConversionPoints(iConversionPoints);
    pkTribe->ExpelTribeUnitsFromPlayerTerritory(m_ePlayer);

    const int iCurrentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    pkTribe->EditDynamicProperties().SetVariant(0xe6087ac, iCurrentTurn);
    pkTribe->EditStats(m_ePlayer).m_iLastTurnBribed = iCurrentTurn;
    ++pkTribe->EditStats(m_ePlayer).m_iBribeCount;

    Context::Globals::GetGame()->GetSignals().OnBarbarianTribeBribed.Dispatch(pkTribe, m_ePlayer);
    Reporting::Event::Send(0x15f5c7c2u, kLocation,
        pkTribe->GetTribeIndex(), static_cast<int>(m_ePlayer));
}
}
namespace GameCore::Player::Operations {
inline bool BribeClan::MakeRequest(PlayerTypes ePlayer, const ParameterMap & kParameters, Request * pkRequest) const {
    if (!pkRequest || !BaseHandler::MakeRequest(ePlayer, kParameters, pkRequest)) return false;
    pkRequest->EditParameters() = kParameters;
    return true;
}
}
namespace GameCore::Player::Operations {
inline bool BribeClan::Write(::Serialization::OStream & saveTo) const {
    return true;
}
}
namespace GameCore::Player::Operations {
inline bool BribeClan::Read(::Serialization::IStream & loadFrom) {
    return true;
}
}
namespace GameCore::Player::Operations {
inline Localization::String BribeClan::GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const {
    const Barbarian::ClansManager & clans = Barbarian::Manager::Get().GetClansManager();
    const int iCost = clans.GetBribeClanGoldCost(kTribe.GetTribeIndex(), m_ePlayer);
    const int iInterval = clans.GetOperationInterval(kTribe, m_eOperationType);
    const int iPoints = std::abs(clans.GetOperationConversionPointChange(kTribe, m_eOperationType));
    Localization::String text("LOC_UNITCOMMAND_TREAT_WITH_CLAN_BRIBE_HELP");
    text << iCost;
    text << iInterval;
    text << iPoints;
    return text;
}
}
