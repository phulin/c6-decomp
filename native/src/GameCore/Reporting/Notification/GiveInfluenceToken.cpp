#include "GameCore/Reporting/Notification/GiveInfluenceToken.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Phase/Processor.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"

namespace GameCore::Reporting::Notification {

namespace {
PoolType giveInfluenceTokenPool;
}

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
    giveInfluenceTokenPool.Clear();
}

// Linux XP2 RVA 0x2d2cd90
Instance* GiveInfluenceToken::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer*) {
    return Instance::Create([](Notifications::Types) -> Instance* { return new GiveInfluenceToken(); },
        &giveInfluenceTokenPool, eType, ePlayer, bIsAuto, nullptr);
}

// Linux XP2 RVA 0x2d2cd20
bool GiveInfluenceToken::IsExpired() const {
    const auto& player = GetPlayer();
    if (!player.IsHuman()) return true;
    const auto& influence = player.GetInfluence();
    return influence.GetTokensToGive() <= 0 || !influence.CanGiveTokensToAnyPlayer() ||
        influence.IsGivingTokensConsidered();
}

} // namespace GameCore::Reporting::Notification
