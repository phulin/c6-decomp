#include "GameCore/Reporting/Notification/ClaimGreatPerson.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Phase/Processor.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Reporting/Notification/ClaimGreatPerson.cpp.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d2a810
ClaimGreatPerson::ClaimGreatPerson() : Instance(Notifications::Types::NOTIFICATION_CLAIM_GREAT_PERSON) {}

// Linux XP2 RVA 0x2d2a8b0
bool ClaimGreatPerson::IsValidForPhase() const {
    return Phase::Processor::IsAllowStrategicCommands(GetPlayerID());
}

// Linux XP2 RVA 0x2d2a830
void ClaimGreatPerson::Initialize(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    Instance::Initialize(eType, ePlayer, bIsAuto, pkParameters);
    m_bCanUserDismiss = false;
    m_bBlocksTurnAdvancement = true;
    m_iExpireOnTurnDelta = 0;
    m_eDefaultEndTurnBlockingType = EndTurnBlockingTypes::ENDTURN_BLOCKING_CLAIM_GREAT_PERSON;
}

// Linux XP2 RVA 0x2d2a8e0
void ClaimGreatPerson::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_CLAIM_GREAT_PERSON, &Create);
}

// Linux XP2 RVA 0x2d2a910
void ClaimGreatPerson::Unregister() {
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d2a8c0
Instance* ClaimGreatPerson::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer*) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Notifications/Notification_ClaimGreatPerson.cpp",
            68, 51, 0) ClaimGreatPerson();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, nullptr);
}

// Linux XP2 RVA 0x2d2a860
bool ClaimGreatPerson::IsExpired() const {
    const auto& player = GetPlayer();
    if (player.IsHuman()) {
        if (Game::GreatPeople::Get().GetNumActiveClaims(player.GetID()) > 0) {
            return false;
        }
    }
    return true;
}

} // namespace GameCore::Reporting::Notification
