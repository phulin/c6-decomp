#pragma once

#include "c6/modifiers/collections/roster.hpp"

namespace c6::found_city { struct Record; }

namespace GameEffects::Collections {

class PlayerCapturedCities final : public c6::modifiers::collections::RosterCollection {
public:
    explicit PlayerCapturedCities(c6::modifiers::collections::Roster&);
    PlayerCapturedCities(const PlayerCapturedCities&) = delete;
    PlayerCapturedCities& operator=(const PlayerCapturedCities&) = delete;
    ~PlayerCapturedCities() override;
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    bool IsStreamingCollection() const override;
    bool GetItems(c6::modifiers::Objects&) override;
    bool OnInitialize() override;

private:
    void OnCityConquered(c6::modifiers::Id, const c6::found_city::Record*);
    void OnCityOccupied(c6::modifiers::Id, const c6::found_city::Record*);
    c6::modifiers::Id player_{};
};

} // namespace GameEffects::Collections
