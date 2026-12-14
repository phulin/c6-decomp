#pragma once

#include "c6/modifiers/collections/roster.hpp"

namespace GameEffects::Collections {

class TeamCities final : public c6::modifiers::collections::RosterCollection {
public:
    explicit TeamCities(c6::modifiers::collections::Roster&);
    TeamCities(const TeamCities&) = delete;
    TeamCities& operator=(const TeamCities&) = delete;
    ~TeamCities() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool GetItems(c6::modifiers::Objects&) override;
    bool OnInitialize() override;

private:
    void OnCityBuiltOrDestroyed();
};

} // namespace GameEffects::Collections
