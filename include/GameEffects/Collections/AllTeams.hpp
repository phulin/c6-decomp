#pragma once

#include "GameEffects/Collections/Roster.hpp"

namespace GameEffects::Collections {

class AllTeams final : public Simulation::Modifiers::Collections::RosterCollection {
public:
    explicit AllTeams(Simulation::Modifiers::Collections::Roster&);
    AllTeams(const AllTeams&) = delete;
    AllTeams& operator=(const AllTeams&) = delete;
    ~AllTeams() override;
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    bool GetItems(Simulation::Modifiers::Objects&) override;
    bool OnInitialize() override;

private:
    void OnPlayerRemovedFromOrAddedToGame();
};

} // namespace GameEffects::Collections
