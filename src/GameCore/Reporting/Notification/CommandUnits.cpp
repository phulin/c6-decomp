#include "GameCore/Reporting/Notification/CommandUnits.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Phase/Processor.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Reporting/Notification/CommandUnits.cpp.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d2a9c0
CommandUnits::CommandUnits() : Instance(Notifications::Types::NOTIFICATION_COMMAND_UNITS) {}

// Linux XP2 RVA 0x2d2aa70
bool CommandUnits::IsDuplicate(const Instance& kCompareTo) const {
    return Instance::IsDuplicate(kCompareTo) && GetCount() == kCompareTo.GetCount();
}

// Linux XP2 RVA 0x2d2aab0
bool CommandUnits::IsExpired() const {
    const auto units = GetUnitCounts();
    const int count = units.m_uiCanMoveCount - units.m_uiAutomatedMoveCount;
    if (count > 0 && count == m_iCount) return false;
    return true;
}

// Linux XP2 RVA 0x2d2aae0
bool CommandUnits::IsValidForPhase() const {
    return Phase::Processor::IsAllowTacticalCommands(GetPlayerID());
}

// Linux XP2 RVA 0x2d2a9e0
void CommandUnits::Initialize(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    Instance::Initialize(eType, ePlayer, bIsAuto, pkParameters);
    m_bCanUserDismiss = false;
    m_bBlocksTurnAdvancement = true;
    m_iExpireOnTurnDelta = 0;
    const auto units = GetUnitCounts();
    m_iCount = units.m_uiCanMoveCount - units.m_uiAutomatedMoveCount;
    m_eDefaultEndTurnBlockingType = EndTurnBlockingTypes::ENDTURN_BLOCKING_UNITS;
}

// Linux XP2 RVA 0x2d2ab10
void CommandUnits::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_COMMAND_UNITS, &Create);
}

// Linux XP2 RVA 0x2d2ab40
void CommandUnits::Unregister() {
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d2aaf0
Instance* CommandUnits::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer*) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Notifications/Notification_CommandUnits.cpp",
            94, 51, 0) CommandUnits();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, nullptr);
}

// Linux XP2 RVA 0x2d2aa20
Player::Processor::UnitCounts CommandUnits::GetUnitCounts() const {
    Player::Processor::UnitCounts counts;
    if (GetPlayerID() != PlayerTypes::NO_PLAYER) {
        const auto& player = GetPlayer();
        if (player.IsHuman()) Player::Processor::GetUnitCounts(player, counts);
    }
    return counts;
}

} // namespace GameCore::Reporting::Notification
