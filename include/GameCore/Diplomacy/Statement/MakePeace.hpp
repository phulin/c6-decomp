#pragma once

#include "GameCore/Diplomacy/Statement/ProposeAction.hpp"

namespace GameCore::Diplomacy::Statement {

struct MakePeace : ProposeAction {
    ~MakePeace() override;
    void ReadFields(const Simulation::Diplomacy::Fields& fields, std::span<const Simulation::Diplomacy::Id> wars) override;
    static constexpr Simulation::Diplomacy::Id statement_type = 0x19a71b70;
    using Registration = std::pair<Simulation::Diplomacy::Id, Simulation::Diplomacy::StatementFactory>;
    explicit MakePeace(Simulation::Diplomacy::Id);
    MakePeace(Simulation::Diplomacy::Id, Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to);
    [[nodiscard]] static std::unique_ptr<Instance> Create(Simulation::Diplomacy::Id);
    [[nodiscard]] static MakePeace Create(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to);
    [[nodiscard]] static Registration Register();
    static void FromVariants(Instance&, const Simulation::Diplomacy::Fields&, std::span<const Simulation::Diplomacy::Id> wars = {});

public:
    // XP2 declaration 0x291b510
    // DWARF: virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const override;
};

} // namespace GameCore::Diplomacy::Statement
