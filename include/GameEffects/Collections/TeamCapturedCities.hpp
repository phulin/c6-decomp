#pragma once

#include "GameEffects/Collections/Roster.hpp"

namespace GameCore::City { struct Instance; }

namespace GameEffects::Collections {

class TeamCapturedCities final : public Simulation::Modifiers::Collections::RosterCollection {
public:
    explicit TeamCapturedCities(Simulation::Modifiers::Collections::Roster&);
    TeamCapturedCities(const TeamCapturedCities&) = delete;
    TeamCapturedCities& operator=(const TeamCapturedCities&) = delete;
    ~TeamCapturedCities() override;
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    bool IsStreamingCollection() const override;
    bool GetItems(Simulation::Modifiers::Objects&) override;
    bool OnInitialize() override;

private:
    void OnCityConquered(Simulation::Modifiers::Id, const GameCore::City::Instance*);
    Simulation::Modifiers::Id team_{};
};

} // namespace GameEffects::Collections
