#pragma once

#include "FAutoArchive.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/Message/Handle.hpp"
#include "XP2/Types.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include <functional>
#include <memory>

namespace Simulation::Initialization { struct PlayerStorage; }

namespace Serialization {
OStream& operator<<(OStream&, const GameCore::AI::Planning::Manager&);
IStream& operator>>(IStream&, GameCore::AI::Planning::Manager&);
} // namespace Serialization

namespace GameCore::AI::Planning {

class Manager {
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const Manager&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, Manager&);
    void discardPlanners();
    void InitializeSignals();
    void InitArchive();
public:
    Manager();
    ~Manager();
    bool Initialize(GameCore::Player::Instance * player);
    bool IsInitialized() const;
    bool boundTo(const Player::Instance&) const;
    void Uninitialize();
private:
    void RunPlanningJobs();
    // XP2 declaration 0x21b9040
    void LogPlanningOutput() const;
public:
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    void DoTurnDeactivate(GameCore::AI::Control::ControlPriority priority);
    void OnWarDeclared();
private:
    static const unsigned int AI_PLANNING_LOG = 1519005902U;
    ::FAutoArchiveClassContainer<GameCore::AI::Planning::Manager> m_syncArchive{*this, "AI::Planning::Manager"};  // 0x0
    bool m_Initialized;  // 0x98
    GameCore::Player::Instance * m_player;  // 0xa0
    ::FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Planning::Manager> m_priority;  // 0xa8
    GameCore::Message::Handle m_turnActivatedSignal;  // 0xc0
    GameCore::Message::Handle m_turnDeactivatedSignal;  // 0xd0
    FAutoVariable<InstanceArray, Manager> m_unitPlanners;  // 0xe0
    std::weak_ptr<Simulation::Initialization::PlayerStorage> players_;
public:
    // The scenario supplies the live formation, map and visibility for each fresh planner.
    std::function<void(Instance&, Unit::Instance&)> bindUnit;
};

} // namespace GameCore::AI::Planning
