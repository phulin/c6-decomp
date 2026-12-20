#pragma once

#include "GameCore/Diplomacy/Statement/Instance.hpp"

namespace Simulation::Diplomacy { struct ProposalEffects; }

namespace GameCore::Diplomacy::Statement {

struct Warning : Instance {
    ~Warning() override;
    explicit Warning(Simulation::Diplomacy::Id);
    static std::unique_ptr<Instance> Create(Simulation::Diplomacy::Id);
    static Warning Create(Simulation::Diplomacy::Id, Simulation::Diplomacy::Int, Simulation::Diplomacy::Int, const Simulation::Diplomacy::AiStateInformation* = nullptr);
    static bool Registered(Simulation::Diplomacy::Id);
    static Simulation::Diplomacy::Id GetActionType(Simulation::Diplomacy::Id);
    static bool ActionRequiresResponse();
    static bool IsValid();
    static void Register(Simulation::Diplomacy::StatementRegistry&);
    static void Process(const Instance&, const GameCore::Diplomacy::Session::Instance*, GameCore::Diplomacy::Manager&, const Simulation::Diplomacy::ProposalEffects&);

public:
    // XP2 declaration 0x291c7d0
    // DWARF: virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const override;
};

} // namespace GameCore::Diplomacy::Statement
