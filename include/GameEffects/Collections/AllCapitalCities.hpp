#pragma once

#include "GameEffects/Collections/Roster.hpp"

namespace GameEffects::Collections {

class AllCapitalCities final : public Simulation::Modifiers::Collections::RosterCollection {
public:
    explicit AllCapitalCities(Simulation::Modifiers::Collections::Roster&);
    AllCapitalCities(const AllCapitalCities&) = delete;
    AllCapitalCities& operator=(const AllCapitalCities&) = delete;
    ~AllCapitalCities() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool GetItems(Simulation::Modifiers::Objects&) override;
    bool OnInitialize() override;

private:
    void OnPlayerCapitalCityChanged();
    void OnPlayerRemovedFromGame();
};

} // namespace GameEffects::Collections
