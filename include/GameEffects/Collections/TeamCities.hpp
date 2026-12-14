#pragma once

#include "GameEffects/Collections/Roster.hpp"

namespace GameEffects::Collections {

class TeamCities final : public Simulation::Modifiers::Collections::RosterCollection {
public:
    explicit TeamCities(Simulation::Modifiers::Collections::Roster&);
    TeamCities(const TeamCities&) = delete;
    TeamCities& operator=(const TeamCities&) = delete;
    ~TeamCities() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool GetItems(Simulation::Modifiers::Objects&) override;
    bool OnInitialize() override;

private:
    void OnCityBuiltOrDestroyed();
};

} // namespace GameEffects::Collections
