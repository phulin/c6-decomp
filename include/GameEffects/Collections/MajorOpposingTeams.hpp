#pragma once

#include "c6/modifiers/collections/roster.hpp"

namespace GameEffects::Collections {

class MajorOpposingTeams final : public c6::modifiers::collections::RosterCollection {
public:
    explicit MajorOpposingTeams(c6::modifiers::collections::Roster&);
    MajorOpposingTeams(const MajorOpposingTeams&) = delete;
    MajorOpposingTeams& operator=(const MajorOpposingTeams&) = delete;
    ~MajorOpposingTeams() override;
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    bool GetItems(c6::modifiers::Objects&) override;
    bool OnInitialize() override;

private:
    void OnPlayerRemovedFromOrAddedToGame(c6::modifiers::Id);
    c6::modifiers::Id team_{};
};

} // namespace GameEffects::Collections
