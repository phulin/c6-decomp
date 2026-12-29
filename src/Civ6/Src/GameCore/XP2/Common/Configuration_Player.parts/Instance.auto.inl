#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Summary.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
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
