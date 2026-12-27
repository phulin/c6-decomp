#include "GameCore/Reporting/Notification/ChooseArtifactPlayer.hpp"
#include "GameCore/Unit/Archaeology.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Phase/Processor.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Reporting/Notification/ChooseArtifactPlayer.cpp.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d293a0
ChooseArtifactPlayer::ChooseArtifactPlayer() : Instance(Notifications::Types::NOTIFICATION_CHOOSE_ARTIFACT_PLAYER) {}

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
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Notifications/Notification_ChooseArtifactPlayer.cpp",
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
