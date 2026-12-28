#pragma once
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/GameSummary/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/Context/Instance.hpp"
namespace GameCore::Configuration::Player {
inline bool Instance::IsPossibleParticipant() const {
    switch (GetSlotStatus()) {
    case SlotStatus::SS_OPEN:
    case SlotStatus::SS_COMPUTER:
    case SlotStatus::SS_TAKEN:
    case SlotStatus::SS_CANDIDATE_COMPUTER:
        return true;
    default:
        return false;
    }
}
}
