#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_FillCivicSlot.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Core/Common/Phase_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Reporting/Notification/FillCivicSlot.cpp.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d2c940
bool FillCivicSlot::IsExpired() const {
    const auto& player = GetPlayer();
    const auto& culture = player.GetCulture();
    const bool noCities = Context::Globals::GetParameters()->POLICY_REQUIRE_CITIES() &&
        !player.GetCities().GetCount();
    if (culture.IsInAnarchy() || noCities) return true;
    bool open = culture.GetNumPolicySlotsOpen() > 0;
    if (Context::Globals::GetParameters()->GOVERNMENT_ALLOW_EMPTY_POLICY_SLOTS())
        open = culture.GetNumPolicySlotsOpen() == culture.GetNumPolicySlots();
    const bool canFill = culture.CanFillAllPolicySlots();
    if (canFill && open) return false;
    return true;
}

// Linux XP2 RVA 0x2d2c9e0
bool FillCivicSlot::IsValidForPhase() const {
    return Phase::Processor::IsAllowStrategicCommands(GetPlayerID());
}

// Linux XP2 RVA 0x2d2c9f0
bool FillCivicSlot::IsNeeded() const {
    return Instance::IsNeeded();
}

// Linux XP2 RVA 0x2d2c910
void FillCivicSlot::Initialize(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    Instance::Initialize(eType, ePlayer, bIsAuto, pkParameters);
    m_bCanUserDismiss = false;
    m_bBlocksTurnAdvancement = true;
    m_iExpireOnTurnDelta = 0;
    m_eDefaultEndTurnBlockingType = EndTurnBlockingTypes::ENDTURN_BLOCKING_FILL_CIVIC_SLOT;
}

// Linux XP2 RVA 0x2d2ca20
void FillCivicSlot::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_FILL_CIVIC_SLOT, &Create);
}

// Linux XP2 RVA 0x2d2ca50
void FillCivicSlot::Unregister() {
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d2ca00
Instance* FillCivicSlot::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer*) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_NOTIFICATIONS("Notification_FillCivicSlot.cpp"),
            98, 51, 0) FillCivicSlot();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, nullptr);
}

} // namespace GameCore::Reporting::Notification
