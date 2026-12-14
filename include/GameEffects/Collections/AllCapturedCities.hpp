#pragma once

#include "GameEffects/Collections/Roster.hpp"

namespace GameCore::City { struct Instance; }

namespace GameEffects::Collections {

class AllCapturedCities final : public Simulation::Modifiers::Collections::RosterCollection {
public:
    explicit AllCapturedCities(Simulation::Modifiers::Collections::Roster&);
    AllCapturedCities(const AllCapturedCities&) = delete;
    AllCapturedCities& operator=(const AllCapturedCities&) = delete;
    ~AllCapturedCities() override;
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    bool IsStreamingCollection() const override;
    bool GetItems(Simulation::Modifiers::Objects&) override;
    bool OnInitialize() override;

private:
    void OnCityConquered(Simulation::Modifiers::Id, const GameCore::City::Instance*);
};

} // namespace GameEffects::Collections
