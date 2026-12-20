#pragma once

#include "GameCore/Diplomacy/Statement/Instance.hpp"

namespace Simulation::Diplomacy { struct WarContext; }

namespace GameCore::Diplomacy::Statement {

struct ProposeAction : Instance {
    explicit ProposeAction(Simulation::Diplomacy::Id);
    ProposeAction(Simulation::Diplomacy::Id, Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to);
    [[nodiscard]] static Simulation::Diplomacy::Id GetActionType(const Instance&);
    [[nodiscard]] static bool ActionRequiresResponse(const Instance&);
    [[nodiscard]] static bool IsValid(const Instance&, const GameCore::Diplomacy::Manager&);
    static void ToVariants(const Instance&, Simulation::Diplomacy::Fields&, const GameCore::Diplomacy::Session::Instance* = nullptr);
    static void FromVariants(Instance&, const Simulation::Diplomacy::Fields&, std::span<const Simulation::Diplomacy::Id> wars = {});
    static void Process(Instance&, const GameCore::Diplomacy::Session::Instance*, GameCore::Diplomacy::Manager&, const Simulation::Diplomacy::WarContext&);

public:
    // XP2 declaration 0x291b980
    // XP2 declaration 0x291b9c0
    ~ProposeAction() override;
};

} // namespace GameCore::Diplomacy::Statement
