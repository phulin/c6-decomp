#pragma once

#include "Libraries.hpp"

namespace GameCore::AI::Planning { class Instance; }
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FAutoArchiveClassContainer.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/AI/Control/ControlPriority.hpp"
#include "GameCore/Message/Handle.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::AI::Planning { class Manager; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::Planning::Manager &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::Planning::Manager &);
}

namespace GameCore::AI::Planning {

class Manager {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::Planning::Manager &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::Planning::Manager &);
public:
    static const uint AI_PLANNING_LOG = 1519005902;
private:
    FAutoArchiveClassContainer<GameCore::AI::Planning::Manager> m_syncArchive;
    bool m_Initialized;
    GameCore::Player::Instance * m_player;
    FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Planning::Manager> m_priority;
    GameCore::Message::Handle m_turnActivatedSignal;
    GameCore::Message::Handle m_turnDeactivatedSignal;
    FAutoVariable<::Types::Vector<GameCore::AI::Planning::Instance, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Planning::Manager> m_unitPlanners;
public:
    // XP2 declaration 0x21b8b80
    Manager();
    // XP2 declaration 0x21b8ce0
    ~Manager() = default;
    // XP2 declaration 0x21b8d20
    bool Initialize(GameCore::Player::Instance * player);
    // XP2 declaration 0x21b8d50
    bool IsInitialized() const;
    // XP2 declaration 0x21b8d60
    void Uninitialize();
    // XP2 declaration 0x21b9280
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    // XP2 declaration 0x21b9400
    void DoTurnDeactivate(GameCore::AI::Control::ControlPriority priority);
    // XP2 declaration 0x21b94b0
    void OnWarDeclared();
private:
    // XP2 declaration 0x21b7720
    void InitArchive();
    // XP2 declaration 0x21b7600
    void InitializeSignals();
    // XP2 declaration 0x21b8de0
    void RunPlanningJobs();
    // XP2 declaration 0x21b9040
    void LogPlanningOutput() const;
};

} // namespace GameCore::AI::Planning
