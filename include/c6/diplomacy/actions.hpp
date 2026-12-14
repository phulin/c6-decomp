#pragma once

#include "c6/diplomacy/messages.hpp"

namespace c6::civics { struct PlayerCulture; struct GameCulture; }

namespace c6::diplomacy {

struct AddDiploActionOverride {
    Int action = 0, civic = -1, tech = -1;
    bool Initialize(Int action_index = 0, Int civic_index = -1, Int tech_index = -1);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct AdjustBannedDiplomaticActions {
    Int action = -1;
    bool banned = false;
    bool Initialize(Int action_index = -1, bool value = false);
    bool Apply(WarPlayer&) const;
    bool Remove(WarPlayer&) const;

};

struct AdjustBannedDiplomaticActionsSpecificCivilization {
    Int action = -1, civilization = -1;
    bool Initialize(Int action_index = -1, Int civilization_index = -1);
    bool Apply(WarPlayer&) const;
    bool Remove(WarPlayer&) const;

};

struct StateAction {
    Int index;
    bool team_only = false;
};

struct DiplomaticActions {
    Manager& sessions;
    ProposalEffects& proposals;
    bool paused = false;
    Int purchase_divisor = 5;
    const civics::GameCulture* civics = nullptr;
    std::array<const civics::PlayerCulture*, 64> culture{};
    // The host supplies the current diplomatic state for each directed pair.
    std::function<Int(Int actor, Int target)> state{};
    std::map<Int, std::vector<StateAction>> valid_actions{};

    void Bind();
    [[nodiscard]] Int GetIndex(Id action) const;
    [[nodiscard]] Int GetDiplomaticActionCost(Id hash) const;
};

} // namespace c6::diplomacy
