#pragma once

#include "GameCore/Diplomacy/Statement/Instance.hpp"

namespace Simulation::Diplomacy { struct ProposalEffects; }

namespace GameCore::Diplomacy::Statement {

struct Denounce : Instance {
    ~Denounce() override;
    static constexpr Simulation::Diplomacy::Id statement_type = 0x95fde458;
    explicit Denounce(Simulation::Diplomacy::Id);
    static std::unique_ptr<Instance> Create(Simulation::Diplomacy::Id);
    static Denounce Create(Simulation::Diplomacy::Int, Simulation::Diplomacy::Int, const Simulation::Diplomacy::AiStateInformation* = nullptr);
    static Simulation::Diplomacy::Id GetActionType();
    static bool ActionRequiresResponse();
    static bool IsValid();
    static void Register(Simulation::Diplomacy::StatementRegistry&);
    static void Process(const Instance&, const GameCore::Diplomacy::Session::Instance*, GameCore::Diplomacy::Manager&, const Simulation::Diplomacy::ProposalEffects&);

public:
    // XP2 declaration 0x2919820
    // DWARF: virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const override;
};

} // namespace GameCore::Diplomacy::Statement
