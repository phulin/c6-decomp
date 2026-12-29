#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Notifications/Notification_ConsiderCongress.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Phase_Processor.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Reporting/Notification/ConsiderCongress.cpp.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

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
            C6_SRC_XP2_COMMON_NOTIFICATIONS("Notification_ConsiderCongress.cpp"),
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
