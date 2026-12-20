#pragma once

#include "GameCore/Diplomacy/Statement/Instance.hpp"

namespace GameCore::Diplomacy::Statement {

struct FirstMeeting : Instance {
    void ReadFields(const Simulation::Diplomacy::Fields& fields, std::span<const Simulation::Diplomacy::Id>) override;
    ~FirstMeeting() override;
    using Instance::Instance;
    explicit FirstMeeting(Simulation::Diplomacy::Id);
    static std::unique_ptr<Instance> Create(Simulation::Diplomacy::Id);
    static FirstMeeting Create(Simulation::Diplomacy::Int, Simulation::Diplomacy::Int);
    static Simulation::PlotCoord GetHospitalityCityLocation(const Instance&);
    static Simulation::Diplomacy::Id GetActionType();
    static bool ActionRequiresResponse();
    static bool IsValid();
    static void Register(Simulation::Diplomacy::StatementRegistry&);

public:
    // XP2 declaration 0x291a180
    // DWARF: virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const override;
};

} // namespace GameCore::Diplomacy::Statement
