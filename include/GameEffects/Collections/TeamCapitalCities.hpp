#pragma once

#include "GameEffects/Collections/Roster.hpp"

namespace GameEffects::Collections {

class TeamCapitalCities final : public Simulation::Modifiers::Collections::RosterCollection {
public:
    explicit TeamCapitalCities(Simulation::Modifiers::Collections::Roster&);
    TeamCapitalCities(const TeamCapitalCities&) = delete;
    TeamCapitalCities& operator=(const TeamCapitalCities&) = delete;
    ~TeamCapitalCities() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool GetItems(Simulation::Modifiers::Objects&) override;
    bool OnInitialize() override;

private:
    void OnPlayerCapitalCityChanged();
    void OnPlayerRemovedFromGame();
};

} // namespace GameEffects::Collections
