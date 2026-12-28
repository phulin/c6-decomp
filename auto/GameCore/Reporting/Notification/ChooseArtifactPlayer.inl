#pragma once
#include "GameCore/Reporting/Notification/ChooseArtifactPlayer.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Reporting::Notification {
inline ChooseArtifactPlayer::ChooseArtifactPlayer() : Instance(Notifications::Types::NOTIFICATION_CHOOSE_ARTIFACT_PLAYER) {}
}
