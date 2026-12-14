#include "GameCore/Game/History/Results.hpp"

#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Unit/GreatPerson/Activation.hpp"
#include "GameCore/Combat/Melee.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"

#include <algorithm>

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e5580
bool CombatOccurredMomentDispatcher::Initialize() {
    const auto& grants = manager.cities.terrain.builder.game.grants;
    const auto find = [](const auto& rows, const char* name) -> Simulation::History::Id {
        const auto hash = GameCore::Utilities::MakeHash(name);
        const auto it = std::ranges::find_if(rows, [hash](const auto& row) { return row.hash == hash; });
        return it == rows.end() ? -1 : Simulation::History::Id(it - rows.begin());
    };
    general.unit = find(grants.types, "UNIT_GREAT_GENERAL");
    admiral.unit = find(grants.types, "UNIT_GREAT_ADMIRAL");
    comandante.unit = find(grants.types, "UNIT_COMANDANTE_GENERAL");
    general.ability = find(grants.abilities, "ABILITY_GREAT_GENERAL_STRENGTH");
    admiral.ability = find(grants.abilities, "ABILITY_GREAT_ADMIRAL_STRENGTH");
    comandante.ability = find(grants.abilities, "ABILITY_COMANDANTE_AOE_STRENGTH");
    auto& game = manager.eras.game;
    if (game.game_attached)
        manager.dispatcher_listeners.push_back(game.GetSignals().combat_occurred.Subscribe(
            [dispatcher = *this](const GameCore::Combat::Results& results) {
                dispatcher.OnSignal(results);
            }));
    return true;
}

// Linux XP2 RVA 0x29e92b0
void CombatOccurredMomentDispatcher::OnSignal(const GameCore::Combat::Results& results) const {
    using Simulation::RangedOperations::Slot;
    const auto* attack = results.GetCombatMember(Simulation::RangedOperations::Slot::attacker);
    const auto* defense = results.GetCombatMember(Simulation::RangedOperations::Slot::defender);
    if (!attack || !defense) return;
    const auto& game = manager.eras.game;
    const Simulation::History::Id opponent = defense->GetPlayer();
    if (Simulation::History::Hash(opponent) >= game.player_to_index.size() || game.GetPlayerToIndex()[opponent] == -1) return;
    // The native signal also requires both live player objects.
    if (Simulation::History::Hash(attack->GetPlayer()) >= game.player_to_index.size()) return;
    const auto* first = game.GetPlayer(attack->GetPlayer());
    const auto* second = game.GetPlayer(opponent);
    if (!first || !second) return;

    const auto* a = results.GetUnit(Simulation::RangedOperations::Slot::attacker);
    const auto* d = results.GetUnit(Simulation::RangedOperations::Slot::defender);
    if (a && d && defense->GetFinalDamageTo() >= 100) {
        const Simulation::History::Id source = Simulation::MeleeOperations::GetMilitaryFormation(*a);
        const Simulation::History::Id target = Simulation::MeleeOperations::GetMilitaryFormation(*d);
        Simulation::History::Hash award = UINT32_MAX;
        if (source != -1 && target != -1 &&
            ((source == 0 && target != 0) || (source == 1 && target == 2)))
            award = 0xa70fb69d;
        if (Simulation::History::Id(Simulation::History::Hash(a->xp.state.GetLevel()) + 2u) <= d->xp.state.GetLevel())
            award = 0xb4184046;

        const auto& unit = a->xp.state.unit;
        const Simulation::PlotCoord location = unit.GetLocation();
        const Simulation::History::Id owner = unit.GetOwner();
        const Simulation::History::Id other = d->xp.state.unit.GetOwner();
        constexpr Simulation::History::Hash individual = 0xe6d72764;
        Simulation::History::Id person = -1;
        if (game.map && location.IsValid()) {
            const auto& players = manager.cities.terrain.builder.game.grants.players;
            const auto scan = [&](Support support, Simulation::History::Hash type) {
                const auto player = players.find(owner);
                Simulation::History::Id nearest = 3;
                if (player != players.end()) {
                    for (const auto& [id, candidate] : player->second.GetList()) {
                        if (candidate.GetType() != support.unit || !candidate.GetLocation().IsValid()) continue;
                        const Simulation::History::Id distance = game.map->GetPlotDistance(location, candidate.GetLocation());
                        const Simulation::History::Id value = Simulation::GreatPeople::GreatActivation::GetIndividual(candidate);
                        if (distance < nearest && !HasMomentWithData(type, individual, value, owner)) {
                            nearest = distance;
                            person = value;
                        }
                    }
                }
                if (person != -1) award = type;
            };
            // Each scan resets distance but retains the previous individual.
            // General takes precedence over Comandante even if no General qualifies.
            if (unit.veteran.HasAbility(admiral.ability)) scan(admiral, 0x921f308f);
            if (unit.veteran.HasAbility(general.ability)) scan(general, 0x37e51378);
            else if (unit.veteran.HasAbility(comandante.ability)) scan(comandante, 0x37e51378);
        }
        if (award != UINT32_MAX) {
            Moment moment(award, owner, location);
            moment.SetExtraData(0xa136e882, unit.GetType());
            moment.SetExtraData(Simulation::History::other_player, other);
            if (person != -1) moment.SetExtraData(individual, person);
            HandleMoment(moment);
        }
    }

    const auto* plot = game.map ? game.map->GetPlot(results.GetLocation()) : nullptr;
    if (!plot) return; // Native precondition for the second moment.
    const auto& rules = manager.cities.terrain.builder.yields;
    const bool at_sea = rules.plots.at(plot->index).IsWater(rules.defs) &&
        (defense->GetFinalDamageTo() >= 100 || attack->GetFinalDamageTo() >= 100);
    Moment moment(at_sea ? 0x4f0a785e : 0xba979044, first->GetID(), results.GetLocation());
    moment.SetExtraData(Simulation::History::player_era, first->GetEra());
    moment.SetExtraData(Simulation::History::other_player, second->GetID());
    moment.SetExtraData(0x569de29b, second->GetEra());
    HandleMoment(moment);
}

// XP2 pending 0x29ed6b0
void CombatOccurredMomentDispatcher::Destruct() {
    /* XP2 assembly
    0x29ed6b0: push   rbx
    0x29ed6b1: mov    rbx,rdi
    0x29ed6b4: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed6b9: mov    rdi,rbx
    0x29ed6bc: pop    rbx
    0x29ed6bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x29ed6b0);
}

// XP2 pending 0x29f1050
void CombatOccurredMomentDispatcher::Construct() {
    /* XP2 assembly
    0x29f1050: push   rbx
    0x29f1051: mov    rbx,rdi
    0x29f1054: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f1059: mov    rax,QWORD PTR [rip+0x112b2a0]        # 3b1c300 <vtable for GameCore::Game::History::CombatOccurredMomentDispatcher+0x4bb88>
    0x29f1060: add    rax,0x10
    0x29f1064: mov    QWORD PTR [rbx],rax
    0x29f1067: pop    rbx
    0x29f1068: ret
    */
    ::xp2::unimplemented(0x29f1050);
}

} // namespace GameCore::Game::History
