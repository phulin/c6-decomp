#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_CityRangeAttack.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Phase_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Reporting/Notification/CityRangeAttack.cpp.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d2a500
bool CityRangeAttack::IsDuplicate(const Instance& kCompareTo) const {
    return Instance::IsDuplicate(kCompareTo) && GetCount() == kCompareTo.GetCount();
}

// Linux XP2 RVA 0x2d2a540
bool CityRangeAttack::IsExpired() const {
    const auto player = GetPlayerID();
    if (player != PlayerTypes::NO_PLAYER &&
        Context::Globals::GetPlayer(player).GetCities().GetFirstRangedAttackCityID() != Player::ComponentID::INVALID_ID) {
        return false;
    }
    return true;
}

// Linux XP2 RVA 0x2d2a570
bool CityRangeAttack::IsValidForPhase() const {
    return Phase::Processor::IsAllowStrategicCommands(GetPlayerID());
}

// Linux XP2 RVA 0x2d2a4d0
void CityRangeAttack::Initialize(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    Instance::Initialize(eType, ePlayer, bIsAuto, pkParameters);
    m_bCanUserDismiss = true;
    m_bBlocksTurnAdvancement = true;
    m_iExpireOnTurnDelta = 0;
    m_iCount = 0;
    m_eDefaultEndTurnBlockingType = EndTurnBlockingTypes::NO_ENDTURN_BLOCKING;
}

// Linux XP2 RVA 0x2d2a5a0
void CityRangeAttack::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_CITY_RANGE_ATTACK, &Create);
}

// Linux XP2 RVA 0x2d2a5d0
void CityRangeAttack::Unregister() {
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d2a580
Instance* CityRangeAttack::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer*) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_NOTIFICATIONS("Notification_CityRangeAttack.cpp"),
            79, 51, 0) CityRangeAttack();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, nullptr);
}

} // namespace GameCore::Reporting::Notification
