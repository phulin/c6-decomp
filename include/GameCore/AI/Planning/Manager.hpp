#pragma once

#include "c6/auto_archive.hpp"
#include "c6/auto_variable.hpp"
#include "GameCore/Message/Handle.hpp"
#include "xp2/types.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include <vector>

namespace GameCore::AI::Planning {

class Manager {
    // XP2 declaration 0x21b7600
    void InitializeSignals();
    // XP2 declaration 0x21b7720
    void InitArchive();
public:
    // XP2 declaration 0x21b8b80
    Manager();
    // XP2 declaration 0x21b8ce0
    ~Manager();
    // XP2 declaration 0x21b8d20
    bool Initialize(GameCore::Player::Instance * player);
    // XP2 declaration 0x21b8d50
    bool IsInitialized() const;
    // XP2 declaration 0x21b8d60
    void Uninitialize();
private:
    // XP2 declaration 0x21b8de0
    void RunPlanningJobs();
    // XP2 declaration 0x21b9040
    void LogPlanningOutput() const;
public:
    // XP2 declaration 0x21b9280
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    // XP2 declaration 0x21b9400
    void DoTurnDeactivate(GameCore::AI::Control::ControlPriority priority);
    // XP2 declaration 0x21b94b0
    void OnWarDeclared();
private:
    static const unsigned int AI_PLANNING_LOG = 1519005902U;
    ::c6::FAutoArchiveClassContainer<GameCore::AI::Planning::Manager> m_syncArchive{*this, "AI::Planning::Manager"};  // 0x0
    bool m_Initialized;  // 0x98
    GameCore::Player::Instance * m_player;  // 0xa0
    ::c6::FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Planning::Manager> m_priority;  // 0xa8
    GameCore::Message::Handle m_turnActivatedSignal;  // 0xc0
    GameCore::Message::Handle m_turnDeactivatedSignal;  // 0xd0
    c6::FAutoVariable<std::vector<GameCore::AI::Planning::Instance>, GameCore::AI::Planning::Manager> m_unitPlanners;  // 0xe0
};

} // namespace GameCore::AI::Planning
