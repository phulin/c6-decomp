#pragma once

#include "GameCore/Diplomacy/Statement/Instance.hpp"

namespace Simulation::Diplomacy { struct ProposalEffects; }

namespace GameCore::Diplomacy::Statement {

struct Greeting : Instance {
    void ReadFields(const Simulation::Diplomacy::Fields& fields, std::span<const Simulation::Diplomacy::Id>) override;
    ~Greeting() override;
    static constexpr Simulation::Diplomacy::Id statement_type = 0x7f2fc718;
    explicit Greeting(Simulation::Diplomacy::Id);
    static std::unique_ptr<Instance> Create(Simulation::Diplomacy::Id);
    static Greeting Create(Simulation::Diplomacy::Int, Simulation::Diplomacy::Int);
    static Greeting Create(Simulation::Diplomacy::Id, Simulation::Diplomacy::Int, Simulation::Diplomacy::Int);
    static void ToVariants(const Instance&, Simulation::Diplomacy::Fields&, const GameCore::Diplomacy::Session::Instance*);
    static void FromVariants(Instance&, const Simulation::Diplomacy::Fields&);
    static std::unique_ptr<Instance> MakeResponse(const Instance&, Simulation::Diplomacy::Id, Simulation::Diplomacy::Id, std::unique_ptr<Instance>);
    static Simulation::Diplomacy::Id GetActionType();
    static bool ActionRequiresResponse();
    static bool IsValid();
    static void Register(Simulation::Diplomacy::StatementRegistry&);
    static void Process(const Instance&, const GameCore::Diplomacy::Session::Instance*, GameCore::Diplomacy::Manager&, const Simulation::Diplomacy::ProposalEffects&);

public:
    // XP2 declaration 0x291a5c0
    // DWARF: virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const override;
};

} // namespace GameCore::Diplomacy::Statement
