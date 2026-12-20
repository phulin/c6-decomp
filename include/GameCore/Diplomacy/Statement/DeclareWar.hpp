#pragma once

#include "GameCore/Diplomacy/Statement/Instance.hpp"

namespace Simulation::Diplomacy { struct WarContext; }

namespace GameCore::Diplomacy::Statement {

struct DeclareWar : Instance {
    explicit DeclareWar(Types::Type);
    ~DeclareWar() override;
    static void Register(Simulation::Diplomacy::StatementRegistry&);
    [[nodiscard]] static bool Registered(Simulation::Diplomacy::Id type);
    [[nodiscard]] static std::unique_ptr<Instance> Create(Simulation::Diplomacy::Id);
    [[nodiscard]] static DeclareWar Create(Simulation::Diplomacy::Id type, Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to);
    [[nodiscard]] static Simulation::Diplomacy::Id GetActionType();
    [[nodiscard]] static bool ActionRequiresResponse();
    [[nodiscard]] static bool IsValid();
    static void Process(const Instance&, const GameCore::Diplomacy::Session::Instance*, GameCore::Diplomacy::Manager&, const Simulation::Diplomacy::WarContext&);

public:
    // XP2 declaration 0x2919040
    // DWARF: virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const override;
};

} // namespace GameCore::Diplomacy::Statement
