#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_GiveInfluenceToken.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Phase_Processor.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Reporting/Notification/GiveInfluenceToken.cpp.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d2cd80
bool GiveInfluenceToken::IsValidForPhase() const {
    return Phase::Processor::IsAllowStrategicCommands(GetPlayerID());
}

// Linux XP2 RVA 0x2d2ccf0
void GiveInfluenceToken::Initialize(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    Instance::Initialize(eType, ePlayer, bIsAuto, pkParameters);
    m_bCanUserDismiss = false;
    m_bBlocksTurnAdvancement = true;
    m_iExpireOnTurnDelta = 0;
    m_eDefaultEndTurnBlockingType = EndTurnBlockingTypes::ENDTURN_BLOCKING_GIVE_INFLUENCE_TOKEN;
}

// Linux XP2 RVA 0x2d2cdb0
void GiveInfluenceToken::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_GIVE_INFLUENCE_TOKEN, &Create);
}

// Linux XP2 RVA 0x2d2cde0
void GiveInfluenceToken::Unregister() {
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d2cd90
Instance* GiveInfluenceToken::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer*) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_NOTIFICATIONS("Notification_GiveInfluenceToken.cpp"),
            66, 51, 0) GiveInfluenceToken();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, nullptr);
}

// Linux XP2 RVA 0x2d2cd20
bool GiveInfluenceToken::IsExpired() const {
    const auto& player = GetPlayer();
    if (!player.IsHuman()) return true;
    const auto& influence = player.GetInfluence();
    if (influence.GetTokensToGive() > 0 && influence.CanGiveTokensToAnyPlayer() &&
        !influence.IsGivingTokensConsidered()) {
        return false;
    }
    return true;
}

} // namespace GameCore::Reporting::Notification
