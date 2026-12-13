#include "c6/combat_collections.hpp"
#include "c6/relations.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6::modifiers;
using namespace c6::combat;
namespace col = c6::modifiers::collections;

void check(bool ok, const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}
Object object(Id id) { return std::make_shared<ModifierObject>(id); }

void participants() {
    MeleeUnit a{}, d{};
    a.owner = 2;
    a.id = 7;
    d.owner = 4;
    d.id = 7;
    StrengthProposal pair{a, d, nullptr, CombatType::melee};
    StrengthProposal city{a, 3, nullptr, CombatType::ranged};
    StrengthProposal counter{5, d, nullptr, CombatType::ranged};
    StrengthProposal solo{a, nullptr};
    check(pair.HasUnit({2,7}) && pair.HasUnit({4,7}) && !pair.HasUnit({4,8}) &&
          !pair.HasUnit({1,7}) && !city.HasUnit({3,7}) && counter.HasUnit({4,7}),
          "full unit keys");
    check(pair.HasPlayer(2) && pair.HasPlayer(4) && !pair.HasPlayer(-1) &&
          city.HasPlayer(3) && counter.HasPlayer(5) && !solo.HasPlayer(4), "four owner slots");
    check(pair.GetVersusType() == 0x58e7998b && city.GetVersusType() == 0xc2f3d823 &&
          counter.GetVersusType() == 0x068286ea && solo.GetVersusType() == 0xadac056f &&
          ProposedCombat{}.GetVersusType() == 0xc6867715 && std::uint32_t(solo.type) == 0x61c414a2,
          "matchup hashes");
    counter.defender = nullptr;
    check(counter.GetVersusType() == 0xad159255 && counter.type == CombatType::ranged,
          "unopposed district");
    counter.defending_district_owner = 3;
    check(counter.GetVersusType() == 0xc24a4f19, "two districts");
    city.AdjustOpponentStrengthModifier(2, 257);
    city.AdjustOpponentStrengthModifier(3, -256);
    check(city.attack == -256 && city.defense == 257 && city.capture_type == -1 &&
          !city.can_capture && city.attack_yields.empty(), "opposite strength slot");
}

void objects() {
    c6::Map map(4, 2, false, false);
    MeleeUnit unit{};
    StrengthProposal input{unit, map.GetPlot(1, 1)};
    ProposalObject a{input}, b{input}, blank{StrengthProposal{unit, nullptr}};
    check(a.IsTemporary() && a.temporary && a.GetName() == "ProposedCombat" &&
          a.GetTypeName() == "LOC_MODIFIER_OBJECT_PROPOSED_COMBAT" &&
          a.GetTypeId().bytes.front() == 0x79 && a.GetTypeId().bytes.back() == 0x96,
          "proposal identity");
    a.EditCombat().attack = 12;
    check(a.GetCombat().attack == 12 && input.attack == 0 && &a.GetCombat() == &a.EditCombat(),
          "private proposal copy");
    check(a.GetPlot() == input.plot && a.GetPlotIndex() == 5 &&
          a.GetPlotLocation() == c6::PlotCoord{1,1} && !blank.GetPlot() &&
          blank.GetPlotIndex() == -1 && blank.GetPlotLocation() == c6::PlotCoord::Default(),
          "plot interface");
    a.SetInstanceId(-5);
    b.SetInstanceId(1);
    check(a.Less(b) && !b.Less(a) && !a.Equal(b) && a.Less(*object(-5)) &&
          !a.Equal(*object(-5)), "signed and cross-type order");
    b.SetInstanceId(-5);
    check(a.Equal(b) && !a.Less(b), "type and instance identity");
}

struct Fixture {
    col::Roster data;
    c6::congress::EmergencyStore store;
    c6::diplomacy::DiplomaticRelations diplomacy{6};
    col::DiplomaticRoster groups{data, store, diplomacy};
    ModifierSystem system;
    CombatProposals proposals{&system};
    col::CombatRoster roster{groups, proposals};
    Object player = object(20), unit = object(21), alliance = object(22), emergency = object(23);
    MeleeUnit a{}, b{}, c{};
    Fixture() {
        a.owner = 1;
        a.id = 7;
        b.owner = 2;
        b.id = 7;
        c.owner = 3;
        c.id = 9;
        data.player_id = [this](const Object& o) -> std::optional<Id> {
            if (o == player) return 1;
            if (o == unit) return -1;
            return {};
        };
        roster.unit = [this](const Object& o) { return o == unit ? &a : nullptr; };
        groups.alliance = [this](const Object& o) -> std::optional<col::AllianceReference> {
            if (o == alliance) return col::AllianceReference{4, 2, 5};
            return {};
        };
        auto& row = store.entries.emplace_back();
        row.target = 3;
        row.type = 2;
        row.start = 7;
        row.members = {5};
        groups.emergency = [this](const Object& o) -> std::optional<c6::congress::EmergencyStore::Key> {
            if (o == emergency) return c6::congress::EmergencyStore::Key{3, 2, 7};
            return {};
        };
    }
};

void dispatch() {
    Fixture f;
    auto& p = f.proposals;
    std::string events;
    auto off = p.WhenPlayerCombatProposed(1, [&](const Object&) { events += 'a'; });
    p.WhenPlayerCombatProposed(2, [&](const Object&) { events += 'b'; });
    auto stop = p.WhenUnitCombatProposed({1,7}, [&](const Object&) { events += 'A'; });
    p.WhenUnitCombatProposed({2,7}, [&](const Object&) { events += 'B'; });
    p.GetCombatProposedEvent().Subscribe([&](const Object&) { events += '!'; });
    p.ProposeCombat({f.a, f.b, nullptr, CombatType::melee});
    p.ProposeCombat({f.a, f.a, nullptr, CombatType::melee});
    p.ProposeCombat({1, f.b, nullptr, CombatType::ranged});
    p.ProposeCombat({f.a, 2, nullptr, CombatType::ranged});
    check(events == "abAB!aA!abB!abA!" && p.GetCollection().size() == 4,
          "owner dispatch precedes unit dispatch, one event per key");
    off();
    stop();
    events.clear();
    p.WhenPlayerCombatProposed(3, [&](const Object&) { events += 'c'; });
    p.WhenUnitCombatProposed({3,UINT32_MAX}, [&](const Object&) { events += 'C'; });
    f.c.id = UINT32_MAX;
    p.ProposeCombat({f.a, f.c, nullptr, CombatType::melee});
    p.GetCombatProposedEvent().Emit(f.player);
    check(events == "c!!", "disconnected, invalid and non-proposal inputs");
    std::vector<std::uint32_t> forgotten;
    p.destroyed = [&](auto id, StrengthProposal&) {
        check(!p.GetCombatInfo(id), "already unlinked");
        forgotten.push_back(id);
        if (id == 1) {
            check(p.GetCollection().empty(), "all removed before callback");
            p.ProposeCombat({f.a, nullptr});
        }
    };
    p.ForgetAllCombat();
    check(forgotten == std::vector<std::uint32_t>{1,2,3,4,5} && p.GetCollection().size() == 1 &&
          p.GetCombatInfo(6), "new proposal survives reentrant destruction");
}

void collections_test() {
    Fixture f;
    col::PlayerCombat p{f.roster};
    col::UnitCombat u{f.roster};
    col::AllianceCombats a{f.roster};
    col::EmergencyCombats e{f.roster};
    check(p.GetTypeName() == "COLLECTION_PLAYER_COMBAT" && u.GetTypeName() == "COLLECTION_UNIT_COMBAT" &&
          a.GetTypeName() == "COLLECTION_ALLIANCE_COMBATS" && e.GetTypeName() == "COLLECTION_EMERGENCY_COMBATS",
          "type names");
    check(!p.Initialize({}) && !p.Initialize(f.unit) && !u.Initialize(f.player) &&
          !a.Initialize(f.emergency) && !e.Initialize(f.alliance), "owner interface gates");
    Objects out;
    check(p.Items(out) && out.empty() && u.Items(out) && a.Items(out) && e.Items(out),
          "unbound snapshots");
    check(p.Initialize(f.player) && u.Initialize(f.unit) && a.Initialize(f.alliance) &&
          e.Initialize(f.emergency), "valid subscriptions");
    std::vector<Id> players, units, allies, members;
    auto observe = [](SimpleCollection& collection, std::vector<Id>& ids) {
        collection.GetOnItemsAddedOrRemoved().Subscribe([&ids](const Object& o, bool added) {
            check(added, "only add events");
            ids.push_back(o->GetInstanceId());
        });
    };
    observe(p, players);
    observe(u, units);
    observe(a, allies);
    observe(e, members);
    auto& proposals = f.proposals;
    proposals.ProposeCombat({f.a, f.b, nullptr, CombatType::melee});
    proposals.ProposeCombat({f.c, 4, nullptr, CombatType::ranged});
    proposals.ProposeCombat({1, f.c, nullptr, CombatType::ranged});
    proposals.ProposeCombat({f.b, 5, nullptr, CombatType::ranged});
    proposals.ProposeCombat({5, f.a, nullptr, CombatType::ranged});
    check(players == std::vector<Id>{1,3,5} && units == std::vector<Id>{1,5} &&
          allies == std::vector<Id>{1,2,4} && members == std::vector<Id>{2,3,4,5},
          "global, player and unit delivery");
    const auto& rows = proposals.GetCollection();
    check(p.GetItems(out) && out == Objects{rows[0], rows[2], rows[4]} &&
          u.Items(out) && out == Objects{rows[0], rows[4]} &&
          a.Items(out) && out == Objects{rows[0], rows[1], rows[3]} &&
          e.Items(out) && out == Objects{rows[1], rows[2], rows[3], rows[4]}, "ordered snapshots");
    check(p.ObjectRelevant(rows[2]) && !u.ObjectRelevant(rows[2]) && a.ObjectRelevant(rows[1]) &&
          e.ObjectRelevant(rows[4]) && !e.ObjectRelevant(f.unit) && !a.ObjectRelevant(f.emergency) &&
          !u.ObjectRelevant(f.player) && !p.ObjectRelevant(f.unit), "explicit relevance");
    p.OnCombatProposed(rows[1]);
    u.OnCombatProposed(rows[1]);
    a.OnCombatProposed(rows[4]);
    e.OnCombatProposed(rows[0]);
    check(players.back() == 2 && units.back() == 2 && allies.back() == 4 && members.back() == 5,
          "keyed handlers trust their dispatcher");
    f.store.entries.clear();
    check(!e.ObjectRelevant(rows[1]) && e.Items(out) && out.empty(), "emergency re-resolved");
}

void modifier_lifetime() {
    Fixture f;
    const auto factory = f.roster.Factory(7, "COLLECTION_PLAYER_COMBAT");
    check(factory && !f.roster.Factory(7, "unknown") &&
          f.roster.Factory(8, "COLLECTION_UNIT_COMBAT")->create(f.unit) &&
          f.roster.Factory(9, "COLLECTION_ALLIANCE_COMBATS")->create(f.alliance) &&
          f.roster.Factory(10, "COLLECTION_EMERGENCY_COMBATS")->create(f.emergency), "factories");
    auto effect = std::make_shared<EffectFactory>();
    effect->type = 8;
    int removed = 0;
    effect->create = [&](const Definition&, const Object&) {
        Effect e;
        e.apply = [](const Object& subject, Id) {
            dynamic_cast<ProposalObject&>(*subject).EditCombat().AdjustPlayerStrengthModifier(1, 257);
            return true;
        };
        e.remove = [&](const Object&, Id) { ++removed; return true; };
        return e;
    };
    f.system.GetLibrary().factories[6] = std::make_shared<DynamicModifierFactory>(
        Resolve{}, std::make_shared<CollectionFactory>(*factory), effect);
    auto d = std::make_shared<SimpleModifierDefinition>();
    d->type = 6;
    d->id = "active";
    auto attached = f.system.AttachModifier(f.player, d, true);
    check(attached.code == 0 && attached.modifier, "activate proposal collection");
    const auto id = f.proposals.ProposeCombat({f.a, f.b, nullptr, CombatType::melee});
    check(f.proposals.GetCombatInfo(id)->attack == 257 &&
          f.proposals.GetModifiers(id) == Modifiers{attached.modifier} &&
          f.proposals.GetModifiers(99).empty(), "query live affecting modifiers");
    f.proposals.ForgetCombat(id);
    check(f.proposals.GetModifiers(id).empty() && attached.modifier->GetSubjects().empty() && !removed,
          "destroy temporary subject without undoing its effects");
    f.system.ClearAllModifiers();
}
} // namespace

int main() try {
    participants();
    objects();
    dispatch();
    collections_test();
    modifier_lifetime();
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}

#if 0 // XP2 scaffold
// GameEffects::Collections::AllianceCombats
// XP2 test 0x25626c0
void test_0x25626c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25626c0";
}
// XP2 test 0x2399710
void test_0x2399710() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2399710";
}
// XP2 test 0x2399780
void test_0x2399780() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2399780";
}
// XP2 test 0x23997b0
void test_0x23997b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23997b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::EmergencyCombats
// XP2 test 0x25683d0
void test_0x25683d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25683d0";
}
// XP2 test 0x239c240
void test_0x239c240() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239c240";
}
// XP2 test 0x239c2b0
void test_0x239c2b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239c2b0";
}
// XP2 test 0x239c2e0
void test_0x239c2e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x239c2e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::PlayerCombat
// XP2 test 0x2462890
void test_0x2462890() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2462890";
}
// XP2 test 0x2341330
void test_0x2341330() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2341330";
}
// XP2 test 0x2341390
void test_0x2341390() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2341390";
}
// XP2 test 0x23413c0
void test_0x23413c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23413c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::UnitCombat
// XP2 test 0x2467f50
void test_0x2467f50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2467f50";
}
// XP2 test 0x2343340
void test_0x2343340() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2343340";
}
// XP2 test 0x23433a0
void test_0x23433a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23433a0";
}
// XP2 test 0x23433d0
void test_0x23433d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23433d0";
}
#endif // XP2 scaffold
