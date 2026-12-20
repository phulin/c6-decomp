#include "GameCore/City/Religion.hpp"
#include "GameCore/Game/History/Religion.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/Requirements/Relation.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"

#include "GameCore/Game/Religion.hpp"
#include <algorithm>

namespace Simulation::History {
namespace {
constexpr Hash religion_type = 0x971e8b56;

GameCore::City::Placement& world(const GameCore::Game::History::Manager& manager) {
    return manager.cities.terrain.builder.game;
}
} // namespace

}

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e3b60
bool BeliefAddedToReligionMomentDispatcher::Initialize() {
    if (manager.eras.game.game_attached)
        Listen(Simulation::History::world(manager).religions.belief_added,
            [self = *this](Simulation::History::Id player, Simulation::History::Id type, Simulation::History::Id belief) { self.OnSignal(player, type, belief); });
    return true;
}

// Linux XP2 RVA 0x29e3bd0
void BeliefAddedToReligionMomentDispatcher::OnSignal(Simulation::History::Id player, Simulation::History::Id type, Simulation::History::Id belief) const {
    if (player == -1 || type == -1 || belief == -1 || !manager.eras.game.game_attached) return;
    const auto& game = Simulation::History::world(manager);
    const auto it = game.grants.players.find(player);
    if (it == game.grants.players.end() ||
        !game.religions.HasBeliefEachType(type, it->second.religion)) return;
    constexpr Simulation::History::Hash first = 0x785b330f, later = 0x4b477ed1;
    Simulation::History::Hash award = first;
    if (HasMoment(first, -1)) {
        if (HasMoment(first, player) || HasMoment(later, player)) return;
        award = later;
    }
    Moment moment(award, player, Simulation::PlotCoord::Default());
    moment.SetExtraData(Simulation::History::religion_type, type);
    moment.SetExtraData(0xfff6ad73, belief);
    HandleMoment(moment);
}

// Linux XP2 RVA 0x29e6770
bool InquisitionLaunchedMomentDispatcher::Initialize() {
    if (manager.eras.game.game_attached)
        Listen(Simulation::History::world(manager).religions.inquisition_launched,
            [self = *this](Simulation::History::Id player, Simulation::History::Id type) { self.OnSignal(player, type); });
    return true;
}

// Linux XP2 RVA 0x29e67e0
void InquisitionLaunchedMomentDispatcher::OnSignal(Simulation::History::Id player, Simulation::History::Id type) const {
    if (player == -1 || type == -1) return;
    constexpr Simulation::History::Hash first = 0x2baa45f6;
    Moment moment(HasMoment(first, -1) ? 0x927544a5 : first, player, Simulation::PlotCoord::Default());
    moment.SetExtraData(Simulation::History::religion_type, type);
    HandleMoment(moment);
}

// Linux XP2 RVA 0x29e6cb0
bool ReligionFoundedMomentDispatcher::Initialize() {
    if (manager.eras.game.game_attached)
        Listen(Simulation::History::world(manager).religions.religion_founded,
            [self = *this](Simulation::History::Id player, Simulation::History::Id type) { self.OnSignal(player, type); });
    return true;
}

// Linux XP2 RVA 0x29e6d20
void ReligionFoundedMomentDispatcher::OnSignal(Simulation::History::Id player, Simulation::History::Id type) const {
    if (player == -1 || !manager.eras.game.game_attached) return;
    const auto& players = Simulation::History::world(manager).grants.players;
    const auto it = players.find(player);
    if (it == players.end()) return;
    constexpr Simulation::History::Hash first = 0xd3363fa5;
    Moment moment(HasMoment(first, -1) ? 0xaffac969 : first, player, Simulation::PlotCoord::Default());
    moment.SetExtraData(Simulation::History::religion_type, type);
    moment.SetExtraData(0xe6d72764, it->second.religion.GetGreatPersonFounder());
    HandleMoment(moment);
}

// Linux XP2 RVA 0x29e48a0
bool CityChangesReligionMomentDispatcher::Initialize() {
    if (manager.eras.game.game_attached)
        Listen(Simulation::History::world(manager).religions.city_changed_religion,
            [self = *this](const GameCore::City::Religion* city, Simulation::History::Id previous, Simulation::History::Id current) {
                self.OnSignal(city, previous, current);
            });
    return true;
}

// Linux XP2 RVA 0x29e4910
void CityChangesReligionMomentDispatcher::OnSignal(const GameCore::City::Religion* city,
                                               Simulation::History::Id previous, Simulation::History::Id current) const {
    const auto& game = manager.eras.game;
    if (!city || current == previous || current == -1 || !game.game_attached) return;
    const auto& religions = Simulation::History::world(manager).religions;
    const auto* row = religions.GetReligion(current);
    if (!row || row->founder == -1) return;
    const Simulation::History::Id founder = row->founder;
    const auto& view = city->GetCity();
    const Simulation::History::Id owner = view.owner.id;
    constexpr Simulation::History::Hash enemy_city = 0x3590dca3, holy_city = 0x3c7d7917, other_religion = 0xc49926ac;
    if (manager.diplomacy.IsAtWarWith(founder, owner) && !game.IsFreeCities(owner) &&
        !HasMomentWithActionPlot(enemy_city, view.location, founder)) {
        Moment moment(enemy_city, founder, view.location);
        moment.SetExtraData(Simulation::History::religion_type, current);
        moment.SetExtraData(Simulation::History::other_player, owner);
        HandleMoment(moment);
    }
    for (const auto& other : religions.GetReligions()) {
        if (other.type == current || other.holy_city != view.location ||
            HasMomentWithData(holy_city, other_religion, other.type, founder)) continue;
        Moment moment(holy_city, founder, view.location);
        moment.SetExtraData(Simulation::History::religion_type, current);
        moment.SetExtraData(other_religion, other.type);
        HandleMoment(moment);
        break;
    }
}

} // namespace GameCore::Game::History

namespace Simulation::History {

namespace {
constexpr Hash governor_type = 0x1601cacc;

const GameCore::Player::Governors* governors_for(const GameCore::Game::History::Manager& manager, Id player) {
    const auto& sources = manager.diplomacy.relations.sources;
    return Hash(player) < sources.size() ? sources[player].governors : nullptr;
}

bool cannot_assign(const Governors::Rules& rules, const GameCore::Definition::Governor& def) {
    for (const auto& entry : rules.assignment_rules) {
        if (entry && entry->GetGovernorTypeHash() == def.GetGovernorTypeHash() &&
            entry->IsCannotAssign()) return true;
    }
    return false;
}
} // namespace

}

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e6340
bool GovernorAppointedMomentDispatcher::Initialize() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        Listen(game.GetSignals().governor_appointed,
            [self = *this](const GameCore::Governor::Instance* governor) { self.OnSignal(governor); });
    return true;
}

// Linux XP2 RVA 0x29e63b0
void GovernorAppointedMomentDispatcher::OnSignal(const GameCore::Governor::Instance* governor) const {
    if (!governor) return;
    const Simulation::History::Id owner = governor->GetOwner();
    const auto* roster = Simulation::History::governors_for(manager, owner);
    if (!roster) return;
    const auto& rules = roster->rules;
    for (Simulation::History::Id type = 0; Simulation::History::Hash(type) < rules.governors.size(); ++type) {
        if (Simulation::History::cannot_assign(rules, rules.governors[type])) continue;
        if (roster->CanEverAppointGovernor(type) && !roster->HasGovernor(type)) return;
    }
    constexpr Simulation::History::Hash appointed = 0x04b3da64;
    if (HasMoment(appointed, owner)) return;
    Moment moment(appointed, owner, Simulation::PlotCoord::Default());
    moment.SetExtraData(Simulation::History::governor_type, governor->GetType());
    HandleMoment(moment);
}

// Linux XP2 RVA 0x29e6100
bool GovernorPromotedMomentDispatcher::Initialize() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        Listen(game.GetSignals().governor_promoted,
            [self = *this](const GameCore::Governor::Instance* governor, Simulation::History::Id promotion) {
                self.OnSignal(governor, promotion);
            });
    return true;
}

// Linux XP2 RVA 0x29e6170
void GovernorPromotedMomentDispatcher::OnSignal(const GameCore::Governor::Instance* governor, Simulation::History::Id) const {
    if (!governor) return;
    const Simulation::History::Id type = governor->GetType();
    const auto* roster = Simulation::History::governors_for(manager, governor->GetOwner());
    if (!roster) return;
    const auto& rules = roster->rules;
    const auto* def = rules.FindGovernor(type);
    if (!def || Simulation::History::cannot_assign(rules, *def)) return;
    // XP2 walks promotion rows and their governor references. Our rules
    // store the inverse references on each governor, in collection order.
    if (Simulation::History::Hash(type) < rules.governors.size()) {
        for (Simulation::History::Id promotion = 0; Simulation::History::Hash(promotion) < rules.promotions.size(); ++promotion) {
            if (std::ranges::find(def->promotions, promotion) != def->promotions.end() &&
                !governor->HasPromotion(promotion)) return;
        }
    }
    const Simulation::History::Id owner = governor->GetOwner();
    constexpr Simulation::History::Hash promoted = 0xa88f2aa9;
    if (HasMoment(promoted, owner)) return;
    Moment moment(promoted, owner, Simulation::PlotCoord::Default());
    moment.SetExtraData(Simulation::History::governor_type, type);
    HandleMoment(moment);
}

} // namespace GameCore::Game::History
