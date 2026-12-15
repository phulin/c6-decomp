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
    UnitProposal(const GameCore::Combat::Manager& manager, const GameCore::Combat::Results& r);
    UnitProposal(const UnitProposal&) = delete;
    UnitProposal& operator=(const UnitProposal&) = delete;
    ~UnitProposal();

    Combat::MeleeContext bind(Combat::MeleeContext context) const;

    void forget();
};

} // namespace Simulation::RangedOperations
