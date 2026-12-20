#pragma once

#include "Localization/String.hpp"

#include "XP2/Types.hpp"
#include "GameCore/Diplomacy/Statement/DeclareWar.hpp"

namespace GameCore::Diplomacy::Statement {

class Delegation : public GameCore::Diplomacy::Statement::ProposeAction {
public:
    static constexpr Simulation::Diplomacy::Id statement_type = 0xcb570780;
    explicit Delegation(Simulation::Diplomacy::Id);
    Delegation(Simulation::Diplomacy::Id, Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to);
    static std::unique_ptr<Instance> Create(Simulation::Diplomacy::Id);
    static Delegation Create(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to);
    static void FromVariants(Instance&, const Simulation::Diplomacy::Fields&, std::span<const Simulation::Diplomacy::Id> wars = {});
    static void Register(Simulation::Diplomacy::StatementRegistry&);
    ~Delegation() override;
    void ReadFields(const Simulation::Diplomacy::Fields& fields, std::span<const Simulation::Diplomacy::Id> wars) override;

    // XP2 declaration 0x2919570
    // DWARF: virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const override;
};

} // namespace GameCore::Diplomacy::Statement
