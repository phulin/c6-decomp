#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Game {

class VictoryManager {
public:
    class DefeatRequirement;
    class VictoryRequirement;
private:
    bool m_Initialized;  // 0x0
    GameCore::TeamTypes m_WinningTeam;  // 0x4
    GameCore::VictoryTypes m_WinningVictoryType;  // 0x8
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerRevivedEventHandle;  // 0x10
    xp2::Type<"std::__1::vector<bool, std::__1::allocator<bool> >"> m_EnabledVictories;  // 0x20
    xp2::Type<"std::__1::vector<bool, std::__1::allocator<bool> >"> m_EnabledDefeats;  // 0x38
    GameCore::Game::VictoryProgressVector m_VictoryProgress;  // 0x50
    xp2::Type<"GameCore::Game::VictoryManager::DefeatRequirementVector"> m_DefeatRequirements;  // 0x68
    xp2::Type<"GameCore::Game::VictoryManager::VictoryRequirementVector"> m_VictoryRequirements;  // 0x80
};

class VictoryManager::DefeatRequirement {
public:
    // XP2 declaration 0x2a34a20
    DefeatRequirement();
    // XP2 declaration 0x2a34a60
    ~DefeatRequirement();
    // XP2 declaration 0x2a358d0
    VictoryManager::DefeatRequirement & operator=(VictoryManager::DefeatRequirement &&);
private:
    GameCore::PlayerTypes PlayerId;  // 0x0
    GameCore::DefeatTypes DefeatType;  // 0x4
    GameEffects::RequirementSetReference RequirementSet;  // 0x8
    xp2::Type<"GameCore::Message::Handle"> RequirementSetEventHandle;  // 0x18
};

class VictoryManager::VictoryRequirement {
public:
    // XP2 declaration 0x2a34a90
    VictoryRequirement();
    // XP2 declaration 0x2a34ae0
    ~VictoryRequirement();
    // XP2 declaration 0x2a35940
    VictoryManager::VictoryRequirement & operator=(VictoryManager::VictoryRequirement &&);
private:
    GameCore::TeamTypes TeamId;  // 0x0
    GameCore::VictoryTypes VictoryType;  // 0x4
    bool RequiresMultipleTeams;  // 0x8
    GameEffects::RequirementSetReference RequirementSet;  // 0x10
    xp2::Type<"GameCore::Message::Handle"> RequirementSetEventHandle;  // 0x20
};

} // namespace xp2::GameCore::Game
