#pragma once

#include "GameEffects/Collections/Roster.hpp"

namespace GameEffects::Collections {

class TeamCapitalCities final : public c6::modifiers::collections::RosterCollection {
public:
    explicit TeamCapitalCities(c6::modifiers::collections::Roster&);
    TeamCapitalCities(const TeamCapitalCities&) = delete;
    TeamCapitalCities& operator=(const TeamCapitalCities&) = delete;
    ~TeamCapitalCities() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool GetItems(c6::modifiers::Objects&) override;
    bool OnInitialize() override;

private:
    void OnPlayerCapitalCityChanged();
    void OnPlayerRemovedFromGame();
};

} // namespace GameEffects::Collections
