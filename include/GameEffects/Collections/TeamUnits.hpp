#pragma once

#include "GameEffects/Collections/Roster.hpp"

namespace GameEffects::Collections {

class TeamUnits final : public Simulation::Modifiers::Collections::RosterCollection {
public:
    explicit TeamUnits(Simulation::Modifiers::Collections::Roster&);
    TeamUnits(const TeamUnits&) = delete;
    TeamUnits& operator=(const TeamUnits&) = delete;
    ~TeamUnits() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool GetItems(Simulation::Modifiers::Objects&) override;
    bool OnInitialize() override;

private:
    void OnUnitCreatedOrDestroyed();
};

} // namespace GameEffects::Collections
