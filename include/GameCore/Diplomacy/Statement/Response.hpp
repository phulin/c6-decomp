#pragma once

#include "GameCore/Diplomacy/Statement/Instance.hpp"

namespace GameCore::Diplomacy::Statement {

struct Response : Instance {
    ~Response() override;
    static constexpr Simulation::Diplomacy::Id statement_type = 0x07b76848;
    using Instance::Instance;
    explicit Response(Simulation::Diplomacy::Id);
    static std::unique_ptr<Instance> Create(Simulation::Diplomacy::Id);
    static Response Create(Simulation::Diplomacy::Int, Simulation::Diplomacy::Int);
    static Simulation::Diplomacy::Id GetActionType();
    static bool ActionRequiresResponse();
    static bool IsValid();
    static void Register(Simulation::Diplomacy::StatementRegistry&);
    static void Process(const Instance&, GameCore::Diplomacy::Session::Instance*);

public:
    // XP2 declaration 0x291c0a0
    // DWARF: virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const override;
};

} // namespace GameCore::Diplomacy::Statement
