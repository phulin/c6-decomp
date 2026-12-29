#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_ChooseArtifactPlayer.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Phase_Processor.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Reporting/Notification/ChooseArtifactPlayer.cpp.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d294d0
bool ChooseArtifactPlayer::IsValidForPhase() const {
    return Phase::Processor::IsAllowTacticalCommands(GetPlayerID());
}

// Linux XP2 RVA 0x2d293c0
void ChooseArtifactPlayer::Initialize(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    Instance::Initialize(eType, ePlayer, bIsAuto, pkParameters);
    m_bCanUserDismiss = false;
    m_bBlocksTurnAdvancement = true;
    m_iExpireOnTurnDelta = 0;
    m_eDefaultEndTurnBlockingType = EndTurnBlockingTypes::ENDTURN_BLOCKING_ARTIFACT;
}

// Linux XP2 RVA 0x2d29500
void ChooseArtifactPlayer::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_CHOOSE_ARTIFACT_PLAYER, &Create);
}

// Linux XP2 RVA 0x2d29530
void ChooseArtifactPlayer::Unregister() {
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d294e0
Instance* ChooseArtifactPlayer::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer*) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_NOTIFICATIONS("Notification_ChooseArtifactPlayer.cpp"),
            68, 51, 0) ChooseArtifactPlayer();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, nullptr);
}

// Linux XP2 RVA 0x2d293f0
bool ChooseArtifactPlayer::IsExpired() const {
    for (auto unit = GetPlayer().GetUnits().Begin(); unit != GetPlayer().GetUnits().End(); ++unit)
        if (int(unit->GetArchaeology().GetHomeBuilding()) != -1 &&
            unit->GetArchaeology().IsChoosingArtifact()) return false;
    return true;
}

} // namespace GameCore::Reporting::Notification
