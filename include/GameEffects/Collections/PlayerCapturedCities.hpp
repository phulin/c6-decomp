#pragma once

#include "GameEffects/Collections/Roster.hpp"

namespace GameCore::City { struct Instance; }

namespace GameEffects::Collections {

class PlayerCapturedCities final : public Simulation::Modifiers::Collections::RosterCollection {
public:
    explicit PlayerCapturedCities(Simulation::Modifiers::Collections::Roster&);
    PlayerCapturedCities(const PlayerCapturedCities&) = delete;
    PlayerCapturedCities& operator=(const PlayerCapturedCities&) = delete;
    ~PlayerCapturedCities() override;
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    bool IsStreamingCollection() const override;
    bool GetItems(Simulation::Modifiers::Objects&) override;
    bool OnInitialize() override;

private:
    void OnCityConquered(Simulation::Modifiers::Id, const GameCore::City::Instance*);
    void OnCityOccupied(Simulation::Modifiers::Id, const GameCore::City::Instance*);
    Simulation::Modifiers::Id player_{};
};

} // namespace GameEffects::Collections
