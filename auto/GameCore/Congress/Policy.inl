#pragma once
#include "GameCore/Congress/Policy.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Congress/Policy.inl"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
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
