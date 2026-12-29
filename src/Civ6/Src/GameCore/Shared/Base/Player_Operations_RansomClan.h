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

class RansomClan : public GameCore::Player::Operations::BaseHandler {
public:
    // XP2 declaration 0x26a63a0
    RansomClan();
    // XP2 declaration 0x26a6b50
    virtual ~RansomClan() = default;
    // XP2 declaration 0x26a63c0
    virtual bool CanStart(bool bIsExclusionTest, GameCore::Player::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x26a6590
    virtual void Start();
    // XP2 declaration 0x26a6900
    virtual bool MakeRequest(GameCore::PlayerTypes ePlayer, const GameCore::Player::Operations::ParameterMap & kParameters, GameCore::Player::Operations::Request * pkRequest) const;
    // XP2 declaration 0x26a6950
    virtual Localization::String GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const;
    // XP2 declaration 0x26a6a20
    virtual bool Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x26a6a30
    virtual bool Read(::Serialization::IStream & loadFrom);
    // XP2 declaration 0x26a6a40
    static GameCore::Player::Operations::BaseHandler * Create();
};

} // namespace GameCore::Player::Operations

namespace GameCore::Player::Operations {

} // namespace GameCore::Player::Operations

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
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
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
namespace GameCore::Player::Operations {
inline RansomClan::RansomClan() {
    m_eOperationType = Types::TypeHash::RANSOM_CLAN;
}
}
namespace GameCore::Player::Operations {
inline bool RansomClan::CanStart(bool bIsExclusionTest, ResultsType * pkResults) const {
    if (!Barbarian::Manager::Get().GetClansManager().IsActive()) return false;

    const int iPlot = m_kParameters.GetVariant(0xd893a64u);
    const auto * pkPlot = Context::Globals::GetMap()->GetPlot(iPlot);
    if (!pkPlot) return false;

    auto * pkTribe = Barbarian::Manager::Edit().GetTribeByCampLocation(pkPlot->GetLocation());
    if (!pkTribe) return false;

    auto * pkTargetUnit = pkTribe->FindFirstRansomUnit(m_ePlayer);
    if (!pkTargetUnit) return false;

    if (pkResults) {
        const Localization::String text = GetOperationHelpText(*pkTribe);
        Reporting::AddString(*pkResults, 0xa3540d8du, text);
    }

    auto * pkPlayer = &Context::Globals::GetPlayer(m_ePlayer);
    const int iCost = Barbarian::Manager::Get().GetClansManager().GetRansomClanGoldCost(
        pkTribe->GetTribeIndex(), m_ePlayer, pkTargetUnit);
    FixedPointT<8> xGoldBalance = pkPlayer->GetTreasury().GetGoldBalance();
    if (xGoldBalance < FixedPointT<8>(iCost)) {
        Localization::String text("LOC_OPERATION_FAILURE_NOT_ENOUGH_GOLD");
        text << iCost;
        Reporting::AddString(*pkResults, 0x87150719u, text);
        return bIsExclusionTest;
    }
    return true;
}
}
namespace GameCore::Player::Operations {
inline bool RansomClan::MakeRequest(PlayerTypes ePlayer, const ParameterMap & kParameters, Request * pkRequest) const {
    if (!pkRequest || !BaseHandler::MakeRequest(ePlayer, kParameters, pkRequest)) return false;
    pkRequest->EditParameters() = kParameters;
    return true;
}
}
namespace GameCore::Player::Operations {
inline bool RansomClan::Write(::Serialization::OStream & saveTo) const {
    return true;
}
}
namespace GameCore::Player::Operations {
inline bool RansomClan::Read(::Serialization::IStream & loadFrom) {
    return true;
}
}
namespace GameCore::Player::Operations {
inline Localization::String RansomClan::GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const {
    Localization::String text("LOC_UNITCOMMAND_TREAT_WITH_CLAN_RANSOM_HELP");
    if (GameCore::Unit::Instance * pkUnit = kTribe.FindFirstRansomUnit(m_ePlayer)) {
        const Barbarian::ClansManager & clans = Barbarian::Manager::Get().GetClansManager();
        const int iCost = clans.GetRansomClanGoldCost(kTribe.GetTribeIndex(), m_ePlayer, pkUnit);
        const int iPoints = std::abs(clans.GetOperationConversionPointChange(kTribe, m_eOperationType));
        text << iCost;
        text << pkUnit->GetDefinition()->GetName();
        text << iPoints;
    }
    return text;
}
}
