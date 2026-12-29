#pragma once
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Policy.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
namespace GameCore::Congress {
inline Policy::Policy() : iActivatedTurn(-1), eTargetItem(-1), ePassed(-1) {
    (void)Player::Manager::GetInstance();
    if (Player::Manager::HasInstance())
        std::fill(iPlayerVotes.begin(), iPlayerVotes.end(), 0);
}
}
namespace GameCore::Congress {
inline int Policy::GetPlayerVotes(PlayerTypes player) const {
    const int index = static_cast<int>(player);
    if (index < 0 || index >= static_cast<int>(iPlayerVotes.size())) return 0;
    return iPlayerVotes[index];
}
}
namespace GameCore::Congress {
inline CongressPolicyTypes Policy::GetPolicyType() const { return CongressPolicyTypes::NO_POLICYTYPE; }
}
