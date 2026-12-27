#include "GameCore/Reporting/Notification/ChooseCivic.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Phase/Processor.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Reporting/Notification/ChooseCivic.cpp.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d29980
ChooseCivic::ChooseCivic() : Instance(Notifications::Types::NOTIFICATION_CHOOSE_CIVIC) {}

// Linux XP2 RVA 0x2d299d0
bool ChooseCivic::IsExpired() const {
    const auto& player = GetPlayer();
    const auto& culture = player.GetCulture();
    const auto civic = culture.GetProgressingCivic();
    if (player.GetCities().GetCount() && culture.MoreCivics() &&
        (civic == CivicTypes(-1) || !culture.CanProgress(civic))) {
        return false;
    }
    return true;
}

// Linux XP2 RVA 0x2d29a40
bool ChooseCivic::IsValidForPhase() const {
    return Phase::Processor::IsAllowStrategicCommands(GetPlayerID());
}

// Linux XP2 RVA 0x2d299a0
void ChooseCivic::Initialize(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    Instance::Initialize(eType, ePlayer, bIsAuto, pkParameters);
    m_bCanUserDismiss = false;
    m_bBlocksTurnAdvancement = true;
    m_iExpireOnTurnDelta = 0;
    m_eDefaultEndTurnBlockingType = EndTurnBlockingTypes::ENDTURN_BLOCKING_CIVIC;
}

// Linux XP2 RVA 0x2d29a70
void ChooseCivic::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_CHOOSE_CIVIC, &Create);
}

// Linux XP2 RVA 0x2d29aa0
void ChooseCivic::Unregister() {
    for (auto it = ms_InstancePool.begin(); it != ms_InstancePool.end(); ++it) delete *it;
    ms_InstancePool.clear();
}

// Linux XP2 RVA 0x2d29a50
Instance* ChooseCivic::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer*) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Notifications/Notification_ChooseCivic.cpp",
            65, 51, 0) ChooseCivic();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, nullptr);
}

} // namespace GameCore::Reporting::Notification
