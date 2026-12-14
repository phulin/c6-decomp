#pragma once

#include "c6/modifiers/collections/roster.hpp"

namespace GameEffects::Collections {

class AllCapitalCities final : public c6::modifiers::collections::RosterCollection {
public:
    explicit AllCapitalCities(c6::modifiers::collections::Roster&);
    AllCapitalCities(const AllCapitalCities&) = delete;
    AllCapitalCities& operator=(const AllCapitalCities&) = delete;
    ~AllCapitalCities() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool GetItems(c6::modifiers::Objects&) override;
    bool OnInitialize() override;

private:
    void OnPlayerCapitalCityChanged();
    void OnPlayerRemovedFromGame();
};

} // namespace GameEffects::Collections
