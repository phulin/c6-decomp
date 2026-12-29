#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Player::Operations {

enum class InciteClanDirectives : uint { NO_DIRECTIVE = 0, AUTO_TARGET = 1, };

} // namespace GameCore::Player::Operations

namespace GameCore::Barbarian { class Instance; }
namespace GameCore::Player::Operations { struct Request; }
namespace Localization { class String; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Core/Common/Player_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Player::Operations {

class InciteClan : public GameCore::Player::Operations::BaseHandler {
public:
    // XP2 declaration 0x26a5960
    InciteClan();
    // XP2 declaration 0x26a6230
    virtual ~InciteClan() = default;
    // XP2 declaration 0x26a5980
    virtual bool CanStart(bool bIsExclusionTest, GameCore::Player::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x26a5d60
    virtual void Start();
    // XP2 declaration 0x26a5f70
    virtual bool MakeRequest(GameCore::PlayerTypes ePlayer, const GameCore::Player::Operations::ParameterMap & kParameters, GameCore::Player::Operations::Request * pkRequest) const;
    // XP2 declaration 0x26a5fc0
    virtual Localization::String GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe, GameCore::PlayerTypes eAgainstPlayer) const;
    // XP2 declaration 0x26a60e0
    virtual bool Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x26a60f0
    virtual bool Read(::Serialization::IStream & loadFrom);
    // XP2 declaration 0x26a6100
    static GameCore::Player::Operations::BaseHandler * Create();
protected:
    // XP2 declaration 0x26a5cc0
    GameCore::PlayerTypes GetAgainstPlayer(const GameCore::Barbarian::Instance & kTribe) const;
};

} // namespace GameCore::Player::Operations

namespace GameCore::Player::Operations {

} // namespace GameCore::Player::Operations

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"

#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Reconstruction/src/Platform/Memory.hpp"
namespace GameCore::Player::Operations {
inline PlayerTypes InciteClan::GetAgainstPlayer(const Barbarian::Instance & kTribe) const {
    const auto *const pkOtherPlayerParam = m_kParameters.FindVariant(0xba2f6c9fu);
    if (pkOtherPlayerParam) {
        return static_cast<PlayerTypes>(static_cast<int>(*pkOtherPlayerParam));
    } else {
        InciteClanDirectives eDirective = InciteClanDirectives::NO_DIRECTIVE;
        const auto *const pkFlagParam = m_kParameters.FindVariant(0xc65a8ea6u);
        if (pkFlagParam) {
            eDirective = static_cast<InciteClanDirectives>(static_cast<int>(*pkFlagParam));
        }

        const auto & kPlayer = Context::Globals::GetPlayer(m_ePlayer);
        bool bAutoTarget = eDirective == InciteClanDirectives::AUTO_TARGET || kPlayer.IsAI();
        if (bAutoTarget) return kTribe.SelectInciteTarget(m_ePlayer);
    }
    return static_cast<PlayerTypes>(-1);
}
}
namespace GameCore::Player::Operations {
inline InciteClan::InciteClan() {
    m_eOperationType = Types::TypeHash::INCITE_CLAN;
}
}
namespace GameCore::Player::Operations {
inline bool InciteClan::MakeRequest(PlayerTypes ePlayer, const ParameterMap & kParameters, Request * pkRequest) const {
    if (!pkRequest || !BaseHandler::MakeRequest(ePlayer, kParameters, pkRequest)) return false;
    pkRequest->EditParameters() = kParameters;
    return true;
}
}
namespace GameCore::Player::Operations {
inline bool InciteClan::Write(::Serialization::OStream & saveTo) const {
    return true;
}
}
namespace GameCore::Player::Operations {
inline bool InciteClan::Read(::Serialization::IStream & loadFrom) {
    return true;
}
}
namespace GameCore::Player::Operations {
inline void InciteClan::Start() {
    const int iPlot = m_kParameters.GetVariant(0xd893a64u);
    const auto * pkPlot = Context::Globals::GetMap()->GetPlot(iPlot);
    const PlotCoord kLocation = pkPlot->GetLocation();
    auto & kManager = Barbarian::Manager::Edit();
    auto * pkTribe = kManager.GetTribeByCampLocation(kLocation);
    if (!pkTribe) return;

    const PlayerTypes eAgainstPlayer = GetAgainstPlayer(*pkTribe);
    if (eAgainstPlayer == static_cast<PlayerTypes>(-1)) return;

    pkTribe->SetRampageTarget(eAgainstPlayer);
    auto & kPlayer = Context::Globals::EditPlayer(m_ePlayer);
    const int iCost = kManager.GetClansManager().GetInciteClanGoldCost(
        pkTribe->GetTribeIndex(), m_ePlayer, eAgainstPlayer);
    kPlayer.EditTreasury().ChangeGoldBalance(FixedPointT<8>(-iCost));

    const int iConversionPoints = kManager.GetClansManager().GetOperationConversionPointChange(
        *pkTribe, m_eOperationType);
    if (iConversionPoints) pkTribe->ChangeConversionPoints(iConversionPoints);

    const int iCurrentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    auto & kProperties = pkTribe->EditDynamicProperties();
    kProperties.SetVariant(0x7aecdbb9u, iCurrentTurn);
    kProperties.SetVariant(0x7597d9a4u, static_cast<int>(kPlayer.GetID()));
    kProperties.SetVariant(0x0b1365e2u, static_cast<int>(eAgainstPlayer));
    ++pkTribe->EditStats(m_ePlayer).m_iInciteCount;
    pkTribe->EditStats(m_ePlayer).m_iLastTurnIncited = iCurrentTurn;

    Context::Globals::GetGame()->GetSignals().OnBarbarianTribeIncited.Dispatch(
        pkTribe, m_ePlayer, eAgainstPlayer);
    Reporting::Event::Send(0xeb93226eu, kLocation,
        pkTribe->GetTribeIndex(), static_cast<int>(m_ePlayer), static_cast<int>(eAgainstPlayer));
}
}
