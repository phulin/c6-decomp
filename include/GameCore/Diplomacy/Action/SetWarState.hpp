#pragma once

#include "GameCore/Diplomacy/Action/Instance.hpp"

#include <memory>

namespace Simulation::Diplomacy { struct WarContext; }
namespace GameCore::Diplomacy { struct Manager; }

namespace GameCore::Diplomacy::Action {

struct SetWarState : Instance {
    GameCore::WarTypes m_eWarType = static_cast<GameCore::WarTypes>(-1);
    bool m_bIsJointWar = false;

    explicit SetWarState(Types::Type);
    ~SetWarState() override;
    Simulation::Diplomacy::ActionValue Snapshot() const override;
    static constexpr Simulation::Diplomacy::Id type = 0x44001a67;
    [[nodiscard]] static std::unique_ptr<Instance> Create(Types::Type);
    [[nodiscard]] static Simulation::Diplomacy::ActionValue Create(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to, Simulation::Diplomacy::Id war, bool joint);
    [[nodiscard]] static bool IsValid();
    [[nodiscard]] static bool ShowUI(const Simulation::Diplomacy::ActionValue&);
    [[nodiscard]] static bool TestProcess(const Simulation::Diplomacy::ActionValue&, std::vector<Simulation::Diplomacy::Id>* report_keys);
    static void Process(const Simulation::Diplomacy::ActionValue&, GameCore::Diplomacy::Manager&, Simulation::Diplomacy::WarContext&);
};

} // namespace GameCore::Diplomacy::Action
