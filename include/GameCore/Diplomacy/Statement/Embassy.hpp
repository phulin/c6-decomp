#pragma once

#include "Localization/String.hpp"

#include "XP2/Types.hpp"
#include "GameCore/Diplomacy/Statement/DeclareWar.hpp"

namespace GameCore::Diplomacy::Statement {

class Embassy : public GameCore::Diplomacy::Statement::ProposeAction {
public:
    static constexpr Simulation::Diplomacy::Id statement_type = 0x3ab7164c;
    explicit Embassy(Simulation::Diplomacy::Id);
    Embassy(Simulation::Diplomacy::Id, Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to);
    static std::unique_ptr<Instance> Create(Simulation::Diplomacy::Id);
    static Instance Create(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to);
    static void FromVariants(Instance&, const Simulation::Diplomacy::Fields&, std::span<const Simulation::Diplomacy::Id> wars = {});
    static void Register(Simulation::Diplomacy::StatementRegistry&);
    ~Embassy() override;
    void ReadFields(const Simulation::Diplomacy::Fields& fields, std::span<const Simulation::Diplomacy::Id> wars) override {
        FromVariants(*this, fields, wars);
    }

    // XP2 declaration 0x2919a70
    // DWARF: virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
};

} // namespace GameCore::Diplomacy::Statement
