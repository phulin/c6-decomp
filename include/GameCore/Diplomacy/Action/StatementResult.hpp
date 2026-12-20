#pragma once

#include "GameCore/Diplomacy/Action/Instance.hpp"

#include <memory>

namespace GameCore::Diplomacy::Action {

struct StatementResult : Instance {
    Simulation::Diplomacy::Fields result{};
    Simulation::Diplomacy::ActionValue Snapshot() const override;
    explicit StatementResult(Simulation::Diplomacy::Id);
    static Simulation::Diplomacy::ActionValue Create(const Simulation::Diplomacy::Fields&);
    static std::unique_ptr<Instance> Create(Types::Type);
    static bool IsValid();
    static bool TestProcess(std::vector<Simulation::Diplomacy::Id>*);

public:
    // XP2 declaration 0x29110c0
    // XP2 declaration 0x29110f0
    ~StatementResult() override;
};

} // namespace GameCore::Diplomacy::Action
