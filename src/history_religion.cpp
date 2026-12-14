#include "c6/history_religion.hpp"

#include "c6/eras.hpp"
#include "c6/governors.hpp"
#include "c6/player_events.hpp"
#include "c6/relation_requirements.hpp"
#include "c6/relations.hpp"
#include "c6/teleport_operations.hpp"

#include <algorithm>

namespace c6::history {
namespace {
constexpr Hash religion_type = 0x971e8b56;

found_city::World& world(const Manager& manager) {
    return manager.cities.terrain.builder.game;
}
} // namespace

// Linux XP2 RVA 0x29e3b60
bool ReligionDispatchers::InitializeBeliefAdded() {
    if (manager.eras.game.game_attached)
        manager.dispatcher_listeners.push_back(world(manager).religions.belief_added.Subscribe(
            [self = *this](Id player, Id type, Id belief) { self.OnBeliefAdded(player, type, belief); }));
    return true;
}

// Linux XP2 RVA 0x29e3bd0
void ReligionDispatchers::OnBeliefAdded(Id player, Id type, Id belief) const {
    if (player == -1 || type == -1 || belief == -1 || !manager.eras.game.game_attached) return;
    const auto& game = world(manager);
    const auto it = game.grants.players.find(player);
    if (it == game.grants.players.end() ||
        !game.religions.HasBeliefEachType(type, it->second.religion)) return;
    constexpr Hash first = 0x785b330f, later = 0x4b477ed1;
    Hash award = first;
    if (HasMoment(first, -1)) {
        if (HasMoment(first, player) || HasMoment(later, player)) return;
        award = later;
    }
    Moment moment(award, player, PlotCoord::Default());
    moment.SetExtraData(religion_type, type);
    moment.SetExtraData(0xfff6ad73, belief);
    HandleMoment(moment);
}

// Linux XP2 RVA 0x29e6770
bool ReligionDispatchers::InitializeInquisitionLaunched() {
    if (manager.eras.game.game_attached)
        manager.dispatcher_listeners.push_back(world(manager).religions.inquisition_launched.Subscribe(
            [self = *this](Id player, Id type) { self.OnInquisitionLaunched(player, type); }));
    return true;
}

// Linux XP2 RVA 0x29e67e0
void ReligionDispatchers::OnInquisitionLaunched(Id player, Id type) const {
    if (player == -1 || type == -1) return;
    constexpr Hash first = 0x2baa45f6;
    Moment moment(HasMoment(first, -1) ? 0x927544a5 : first, player, PlotCoord::Default());
    moment.SetExtraData(religion_type, type);
    HandleMoment(moment);
}

// Linux XP2 RVA 0x29e6cb0
bool ReligionDispatchers::InitializeReligionFounded() {
    if (manager.eras.game.game_attached)
        manager.dispatcher_listeners.push_back(world(manager).religions.religion_founded.Subscribe(
            [self = *this](Id player, Id type) { self.OnReligionFounded(player, type); }));
    return true;
}

// Linux XP2 RVA 0x29e6d20
void ReligionDispatchers::OnReligionFounded(Id player, Id type) const {
    if (player == -1 || !manager.eras.game.game_attached) return;
    const auto& players = world(manager).grants.players;
    const auto it = players.find(player);
    if (it == players.end()) return;
    constexpr Hash first = 0xd3363fa5;
    Moment moment(HasMoment(first, -1) ? 0xaffac969 : first, player, PlotCoord::Default());
    moment.SetExtraData(religion_type, type);
    moment.SetExtraData(0xe6d72764, it->second.religion.GetGreatPersonFounder());
    HandleMoment(moment);
}

// Linux XP2 RVA 0x29e48a0
bool ReligionDispatchers::InitializeCityChangesReligion() {
    if (manager.eras.game.game_attached)
        manager.dispatcher_listeners.push_back(world(manager).religions.city_changed_religion.Subscribe(
            [self = *this](const religion::CityReligion* city, Id previous, Id current) {
                self.OnCityChangesReligion(city, previous, current);
            }));
    return true;
}

// Linux XP2 RVA 0x29e4910
void ReligionDispatchers::OnCityChangesReligion(const religion::CityReligion* city,
                                               Id previous, Id current) const {
    const auto& game = manager.eras.game;
    if (!city || current == previous || current == -1 || !game.game_attached) return;
    const auto& religions = world(manager).religions;
    const auto* row = religions.GetReligion(current);
    if (!row || row->founder == -1) return;
    const Id founder = row->founder;
    const auto& view = city->GetCity();
    const Id owner = view.owner.id;
    constexpr Hash enemy_city = 0x3590dca3, holy_city = 0x3c7d7917, other_religion = 0xc49926ac;
    if (manager.diplomacy.IsAtWarWith(founder, owner) && !game.IsFreeCities(owner) &&
        !HasMomentWithActionPlot(enemy_city, view.location, founder)) {
        Moment moment(enemy_city, founder, view.location);
        moment.SetExtraData(religion_type, current);
        moment.SetExtraData(other_player, owner);
        HandleMoment(moment);
    }
    for (const auto& other : religions.GetReligions()) {
        if (other.type == current || other.holy_city != view.location ||
            HasMomentWithData(holy_city, other_religion, other.type, founder)) continue;
        Moment moment(holy_city, founder, view.location);
        moment.SetExtraData(religion_type, current);
        moment.SetExtraData(other_religion, other.type);
        HandleMoment(moment);
        break;
    }
}

namespace {
constexpr Hash governor_type = 0x1601cacc;

const governors::Governors* governors_for(const Manager& manager, Id player) {
    const auto& sources = manager.diplomacy.relations.sources;
    return Hash(player) < sources.size() ? sources[player].governors : nullptr;
}

bool cannot_assign(const governors::Rules& rules, const governors::Definition& def) {
    for (const auto& entry : rules.assignment_rules) {
        if (entry && entry->GetGovernorTypeHash() == def.GetGovernorTypeHash() &&
            entry->IsCannotAssign()) return true;
    }
    return false;
}
} // namespace

// Linux XP2 RVA 0x29e6340
bool ReligionDispatchers::InitializeGovernorAppointed() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        manager.dispatcher_listeners.push_back(game.GetSignals().governor_appointed.Subscribe(
            [self = *this](const governors::Instance* governor) { self.OnGovernorAppointed(governor); }));
    return true;
}

// Linux XP2 RVA 0x29e63b0
void ReligionDispatchers::OnGovernorAppointed(const governors::Instance* governor) const {
    if (!governor) return;
    const Id owner = governor->GetOwner();
    const auto* roster = governors_for(manager, owner);
    if (!roster) return;
    const auto& rules = roster->rules;
    for (Id type = 0; Hash(type) < rules.governors.size(); ++type) {
        if (cannot_assign(rules, rules.governors[type])) continue;
        if (roster->CanEverAppointGovernor(type) && !roster->HasGovernor(type)) return;
    }
    constexpr Hash appointed = 0x04b3da64;
    if (HasMoment(appointed, owner)) return;
    Moment moment(appointed, owner, PlotCoord::Default());
    moment.SetExtraData(governor_type, governor->GetType());
    HandleMoment(moment);
}

// Linux XP2 RVA 0x29e6100
bool ReligionDispatchers::InitializeGovernorPromoted() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        manager.dispatcher_listeners.push_back(game.GetSignals().governor_promoted.Subscribe(
            [self = *this](const governors::Instance* governor, Id promotion) {
                self.OnGovernorPromoted(governor, promotion);
            }));
    return true;
}

// Linux XP2 RVA 0x29e6170
void ReligionDispatchers::OnGovernorPromoted(const governors::Instance* governor, Id) const {
    if (!governor) return;
    const Id type = governor->GetType();
    const auto* roster = governors_for(manager, governor->GetOwner());
    if (!roster) return;
    const auto& rules = roster->rules;
    const auto* def = rules.FindGovernor(type);
    if (!def || cannot_assign(rules, *def)) return;
    // XP2 walks promotion rows and their governor references. Our rules
    // store the inverse references on each governor, in collection order.
    if (Hash(type) < rules.governors.size()) {
        for (Id promotion = 0; Hash(promotion) < rules.promotions.size(); ++promotion) {
            if (std::ranges::find(def->promotions, promotion) != def->promotions.end() &&
                !governor->HasPromotion(promotion)) return;
        }
    }
    const Id owner = governor->GetOwner();
    constexpr Hash promoted = 0xa88f2aa9;
    if (HasMoment(promoted, owner)) return;
    Moment moment(promoted, owner, PlotCoord::Default());
    moment.SetExtraData(governor_type, type);
    HandleMoment(moment);
}

} // namespace c6::history

#if 0 // XP2 scaffold
// GameCore::Game::History::BeliefAddedToReligionMomentDispatcher
// XP2 pending 0x29ef420
c6::history::ReligionDispatchers::ReligionDispatchers() {
    /* XP2 assembly
    0x29ef420: push   rbx
    0x29ef421: mov    rbx,rdi
    0x29ef424: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29ef429: mov    rax,QWORD PTR [rip+0x112d690]        # 3b1cac0 <vtable for GameCore::Game::History::BeliefAddedToReligionMomentDispatcher+0x4c618>
    0x29ef430: add    rax,0x10
    0x29ef434: mov    QWORD PTR [rbx],rax
    0x29ef437: pop    rbx
    0x29ef438: ret
    */
    throw "TODO: reconstruct 0x29ef420";
}
// XP2 pending 0x29ed590
c6::history::ReligionDispatchers::~ReligionDispatchers() {
    /* XP2 assembly
    0x29ed590: push   rbx
    0x29ed591: mov    rbx,rdi
    0x29ed594: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed599: mov    rdi,rbx
    0x29ed59c: pop    rbx
    0x29ed59d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x29ed590";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::CityChangesReligionMomentDispatcher
// XP2 pending 0x29efc90
c6::history::ReligionDispatchers::ReligionDispatchers() {
    /* XP2 assembly
    0x29efc90: push   rbx
    0x29efc91: mov    rbx,rdi
    0x29efc94: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29efc99: mov    rax,QWORD PTR [rip+0x112e568]        # 3b1e208 <vtable for GameCore::Game::History::CityChangesReligionMomentDispatcher+0x4dc70>
    0x29efca0: add    rax,0x10
    0x29efca4: mov    QWORD PTR [rbx],rax
    0x29efca7: pop    rbx
    0x29efca8: ret
    */
    throw "TODO: reconstruct 0x29efc90";
}
// XP2 pending 0x29ed5f0
c6::history::ReligionDispatchers::~ReligionDispatchers() {
    /* XP2 assembly
    0x29ed5f0: push   rbx
    0x29ed5f1: mov    rbx,rdi
    0x29ed5f4: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed5f9: mov    rdi,rbx
    0x29ed5fc: pop    rbx
    0x29ed5fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x29ed5f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::GovernorAppointedMomentDispatcher
// XP2 pending 0x29f2170
c6::history::ReligionDispatchers::ReligionDispatchers() {
    /* XP2 assembly
    0x29f2170: push   rbx
    0x29f2171: mov    rbx,rdi
    0x29f2174: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f2179: mov    rax,QWORD PTR [rip+0x11203f8]        # 3b12578 <vtable for GameCore::Game::History::GovernorAppointedMomentDispatcher+0x41b80>
    0x29f2180: add    rax,0x10
    0x29f2184: mov    QWORD PTR [rbx],rax
    0x29f2187: pop    rbx
    0x29f2188: ret
    */
    throw "TODO: reconstruct 0x29f2170";
}
// XP2 pending 0x29ed7d0
c6::history::ReligionDispatchers::~ReligionDispatchers() {
    /* XP2 assembly
    0x29ed7d0: push   rbx
    0x29ed7d1: mov    rbx,rdi
    0x29ed7d4: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed7d9: mov    rdi,rbx
    0x29ed7dc: pop    rbx
    0x29ed7dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x29ed7d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::GovernorPromotedMomentDispatcher
// XP2 pending 0x29f1f00
c6::history::ReligionDispatchers::ReligionDispatchers() {
    /* XP2 assembly
    0x29f1f00: push   rbx
    0x29f1f01: mov    rbx,rdi
    0x29f1f04: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f1f09: mov    rax,QWORD PTR [rip+0x112e870]        # 3b20780 <vtable for GameCore::Game::History::GovernorPromotedMomentDispatcher+0x4fdd8>
    0x29f1f10: add    rax,0x10
    0x29f1f14: mov    QWORD PTR [rbx],rax
    0x29f1f17: pop    rbx
    0x29f1f18: ret
    */
    throw "TODO: reconstruct 0x29f1f00";
}
// XP2 pending 0x29ed7b0
c6::history::ReligionDispatchers::~ReligionDispatchers() {
    /* XP2 assembly
    0x29ed7b0: push   rbx
    0x29ed7b1: mov    rbx,rdi
    0x29ed7b4: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed7b9: mov    rdi,rbx
    0x29ed7bc: pop    rbx
    0x29ed7bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x29ed7b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::InquisitionLaunchedMomentDispatcher
// XP2 pending 0x29f2540
c6::history::ReligionDispatchers::ReligionDispatchers() {
    /* XP2 assembly
    0x29f2540: push   rbx
    0x29f2541: mov    rbx,rdi
    0x29f2544: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f2549: mov    rax,QWORD PTR [rip+0x1120de0]        # 3b13330 <vtable for GameCore::Game::History::InquisitionLaunchedMomentDispatcher+0x42898>
    0x29f2550: add    rax,0x10
    0x29f2554: mov    QWORD PTR [rbx],rax
    0x29f2557: pop    rbx
    0x29f2558: ret
    */
    throw "TODO: reconstruct 0x29f2540";
}
// XP2 pending 0x29ed810
c6::history::ReligionDispatchers::~ReligionDispatchers() {
    /* XP2 assembly
    0x29ed810: push   rbx
    0x29ed811: mov    rbx,rdi
    0x29ed814: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed819: mov    rdi,rbx
    0x29ed81c: pop    rbx
    0x29ed81d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x29ed810";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::ReligionFoundedMomentDispatcher
// XP2 pending 0x29f2f50
c6::history::ReligionDispatchers::ReligionDispatchers() {
    /* XP2 assembly
    0x29f2f50: push   rbx
    0x29f2f51: mov    rbx,rdi
    0x29f2f54: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f2f59: mov    rax,QWORD PTR [rip+0x112d298]        # 3b201f8 <vtable for GameCore::Game::History::ReligionFoundedMomentDispatcher+0x4f620>
    0x29f2f60: add    rax,0x10
    0x29f2f64: mov    QWORD PTR [rbx],rax
    0x29f2f67: pop    rbx
    0x29f2f68: ret
    */
    throw "TODO: reconstruct 0x29f2f50";
}
// XP2 pending 0x29ed890
c6::history::ReligionDispatchers::~ReligionDispatchers() {
    /* XP2 assembly
    0x29ed890: push   rbx
    0x29ed891: mov    rbx,rdi
    0x29ed894: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed899: mov    rdi,rbx
    0x29ed89c: pop    rbx
    0x29ed89d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x29ed890";
}
#endif // XP2 scaffold
