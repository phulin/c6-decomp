#include "Types/Vector.inl"
#include "GameCore/Reporting/Notification/ConsiderCongress.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Player/Congress.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Phase/Processor.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Reporting/Notification/ConsiderCongress.cpp.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d2b0b0
ConsiderCongress::ConsiderCongress() : Instance(Notifications::Types::NOTIFICATION_WORLD_CONGRESS_SPECIAL_SESSION_BLOCKING) {}

// Linux XP2 RVA 0x2d2b1e0
bool ConsiderCongress::IsValidForPhase() const {
    return Phase::Processor::IsAllowStrategicCommands(GetPlayerID());
}

// Linux XP2 RVA 0x2d2b0d0
void ConsiderCongress::Initialize(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    Instance::Initialize(eType, ePlayer, bIsAuto, pkParameters);
    m_bCanUserDismiss = true;
    m_bBlocksTurnAdvancement = true;
    m_iExpireOnTurnDelta = 0;
    m_eDefaultEndTurnBlockingType = EndTurnBlockingTypes::ENDTURN_BLOCKING_WORLD_CONGRESS_LOOK;
}

// Linux XP2 RVA 0x2d2b210
void ConsiderCongress::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_WORLD_CONGRESS_SPECIAL_SESSION_BLOCKING, &Create);
}

// Linux XP2 RVA 0x2d2b240
void ConsiderCongress::Unregister() {
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d2b1f0
Instance* ConsiderCongress::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer*) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Notifications/Notification_ConsiderCongress.cpp",
            66, 51, 0) ConsiderCongress();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, nullptr);
}

// Linux XP2 RVA 0x2d2b100
bool ConsiderCongress::IsExpired() const {
    using Alloc = ::Types::LinearAlloc::Default<1, 0>;
    ::Types::Vector<DiscussionTypes, Alloc> discussions;
    ::Types::Vector<PlayerTypes, Alloc> targets;
    ::Types::Vector<ProposalRestrictionReasons, Alloc> reasons;
    return Player::Congress::Get(GetPlayerID()).GetLastTurnConsideredCongress() ==
            Context::Globals::GetGame()->GetCurrentGameTurn() ||
        !Congress::Manager::Get().GetDiscussionsToDecideOn(discussions, targets, reasons, GetPlayerID());
}

} // namespace GameCore::Reporting::Notification
