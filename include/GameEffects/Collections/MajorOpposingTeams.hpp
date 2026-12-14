#pragma once

#include "GameEffects/Collections/Roster.hpp"

namespace GameEffects::Collections {

class MajorOpposingTeams final : public Simulation::Modifiers::Collections::RosterCollection {
public:
    explicit MajorOpposingTeams(Simulation::Modifiers::Collections::Roster&);
    MajorOpposingTeams(const MajorOpposingTeams&) = delete;
    MajorOpposingTeams& operator=(const MajorOpposingTeams&) = delete;
    ~MajorOpposingTeams() override;
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    bool GetItems(Simulation::Modifiers::Objects&) override;
    bool OnInitialize() override;

private:
    void OnPlayerRemovedFromOrAddedToGame(Simulation::Modifiers::Id);
    Simulation::Modifiers::Id team_{};
};

} // namespace GameEffects::Collections
