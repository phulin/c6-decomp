#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_ChooseArtifactPlayer.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Reporting::Notification {
inline ChooseArtifactPlayer::ChooseArtifactPlayer() : Instance(Notifications::Types::NOTIFICATION_CHOOSE_ARTIFACT_PLAYER) {}
}
