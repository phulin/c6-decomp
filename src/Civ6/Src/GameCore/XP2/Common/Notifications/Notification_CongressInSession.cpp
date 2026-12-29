#include "Civ6/Src/GameCore/XP2/Common/Notifications/Notification_CongressInSession.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Reporting/Notification/CongressInSession.cpp.h"

// Linux XP2 RVA 0x2d2ae90
bool GameCore::Reporting::Notification::CongressInSession::IsValidForPhase() const { return true; }

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d2ae20
void CongressInSession::Initialize(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    Instance::Initialize(eType, ePlayer, bIsAuto, pkParameters);
    m_bCanUserDismiss = false;
    m_bBlocksTurnAdvancement = true;
    m_iExpireOnTurnDelta = 0;
    m_eDefaultEndTurnBlockingType = EndTurnBlockingTypes::ENDTURN_BLOCKING_WORLD_CONGRESS_SESSION;
}

// Linux XP2 RVA 0x2d2ade0
void CongressInSession::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_WORLD_CONGRESS_BLOCKING, &Create);
}

// Linux XP2 RVA 0x2d2ae10
void CongressInSession::Unregister() {
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d2adc0
Instance* CongressInSession::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            C6_SRC_XP2_COMMON_NOTIFICATIONS("Notification_CongressInSession.cpp"),
            38, 51, 0) CongressInSession();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, pkParameters);
}

// Linux XP2 RVA 0x2d2ae50
bool CongressInSession::IsExpired() const {
    if (Player::Congress::Get(GetPlayerID()).GetCongressCompletedTurn() ==
            Context::Globals::GetGame()->GetCurrentGameTurn() ||
        !Congress::Manager::Get().IsInSession()) {
        return true;
    }
    return false;
}

} // namespace GameCore::Reporting::Notification
