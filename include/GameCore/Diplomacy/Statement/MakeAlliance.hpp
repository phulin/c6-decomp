#pragma once

#include "Localization/String.hpp"

#include "XP2/Types.hpp"
#include "GameCore/Diplomacy/Statement/DeclareWar.hpp"

namespace GameCore::Diplomacy::Statement {

class MakeAlliance : public GameCore::Diplomacy::Statement::ProposeAction {
public:
    static constexpr Simulation::Diplomacy::Id statement_type = 0x4e5674c5;
    explicit MakeAlliance(Simulation::Diplomacy::Id);
    MakeAlliance(Simulation::Diplomacy::Id, Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to);
    static std::unique_ptr<Instance> Create(Simulation::Diplomacy::Id);
    static Instance Create(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to);
    static void FromVariants(Instance&, const Simulation::Diplomacy::Fields&, std::span<const Simulation::Diplomacy::Id> wars = {});
    static void Register(Simulation::Diplomacy::StatementRegistry&);
    ~MakeAlliance() override;
    void ReadFields(const Simulation::Diplomacy::Fields& fields, std::span<const Simulation::Diplomacy::Id> wars) override {
        FromVariants(*this, fields, wars);
    }

    // XP2 declaration 0x291a780
    // DWARF: virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
};

} // namespace GameCore::Diplomacy::Statement
