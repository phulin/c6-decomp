#pragma once

#include "GameCore/Diplomacy/Action/Instance.hpp"

#include <memory>

namespace Simulation::Diplomacy { struct ProposalEffects; }
namespace GameCore::Diplomacy { struct Manager; }

namespace GameCore::Diplomacy::Action {

struct SetPromise : Instance {
    GameCore::PromiseTypes m_ePromiseType = static_cast<GameCore::PromiseTypes>(-1);
    int m_iTurnPromiseMade = -1;
    bool m_bPromiseTurnedDown = false;
    ~SetPromise() override;
    Simulation::Diplomacy::ActionValue Snapshot() const override;
    static constexpr Simulation::Diplomacy::Id action_type = 0x7a5c1020;
    explicit SetPromise(Simulation::Diplomacy::Id);
    static std::unique_ptr<Instance> Create(Types::Type);
    static Simulation::Diplomacy::ActionValue Create(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to, Simulation::Diplomacy::Id promise, Simulation::Diplomacy::Int turn, bool refused);
    static bool IsValid();
    static bool TestProcess(std::vector<Simulation::Diplomacy::Id>*);
    static void Process(const Simulation::Diplomacy::ActionValue&, const GameCore::Diplomacy::Manager&, const Simulation::Diplomacy::ProposalEffects&);
};

} // namespace GameCore::Diplomacy::Action
