#pragma once

#include "c6/modifiers/collections/roster.hpp"

namespace GameEffects::Collections {

class AllTeams final : public c6::modifiers::collections::RosterCollection {
public:
    explicit AllTeams(c6::modifiers::collections::Roster&);
    AllTeams(const AllTeams&) = delete;
    AllTeams& operator=(const AllTeams&) = delete;
    ~AllTeams() override;
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    bool GetItems(c6::modifiers::Objects&) override;
    bool OnInitialize() override;

private:
    void OnPlayerRemovedFromOrAddedToGame();
};

} // namespace GameEffects::Collections
