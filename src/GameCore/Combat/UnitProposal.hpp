#pragma once

#include "GameCore/Combat/Ranged.hpp"
#include "GameEffects/ProposedCombat.hpp"

namespace Simulation::RangedOperations {

GameEffects::CombatProposals* CombatProposalsFor(const GameCore::Combat::Manager&);

// Ranged, bombard and the primary air strike use the same unit pair and
// resolved combat type. District proposals are handled inside strengths().
class UnitProposal {
    GameEffects::CombatProposals* proposals;
    GameEffects::CombatProposals::Id id{};

public:
    UnitProposal(const GameCore::Combat::Manager& manager, const GameCore::Combat::Results& r)
        : proposals(r.district ? nullptr : CombatProposalsFor(manager)) {
        if (proposals)
            id = proposals->ProposeCombat({r.attacker->maintenance.unit.health, r.defender->maintenance.unit.health,
                manager.sight.tiles.map.GetPlot(r.location), Combat::CombatType(r.type)});
    }
    UnitProposal(const UnitProposal&) = delete;
    UnitProposal& operator=(const UnitProposal&) = delete;
    ~UnitProposal() { forget(); }

    Combat::MeleeContext bind(Combat::MeleeContext context) const {
        if (proposals) {
            context.proposals = proposals;
            context.proposal_id = id;
        }
        return context;
    }

    void forget() {
        if (proposals) proposals->ForgetCombat(id);
        proposals = nullptr;
    }
};

} // namespace Simulation::RangedOperations
