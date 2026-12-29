#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Configuration::Detail {

constexpr bool IsNetworkMode(GameModeTypes mode) {
    return mode == GameModeTypes::CROSSPLAY || mode == GameModeTypes::LAN ||
           mode == GameModeTypes::NETWORKMULTIPLAYER || mode == GameModeTypes::INTERNET;
}

constexpr bool IsParticipant(SlotStatus status) {
    return status == SlotStatus::SS_COMPUTER || status == SlotStatus::SS_TAKEN;
}

constexpr bool IsAvailable(SlotStatus status) {
    return status == SlotStatus::SS_OPEN || status == SlotStatus::SS_CANDIDATE_COMPUTER;
}

constexpr bool IsPossibleParticipant(SlotStatus status) {
    return IsParticipant(status) || IsAvailable(status);
}

} // namespace GameCore::Configuration::Detail
