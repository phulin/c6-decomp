#include "GameEffects/Collections/Combat.hpp"
#include "DiplomaticSubjects.hpp"
#include "ConstructionFixture.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"

#include <iostream>
#include <stdexcept>
#include <utility>

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

namespace {
using namespace Simulation::Modifiers;
using namespace Simulation::Combat;
namespace col = Simulation::Modifiers::Collections;

void check(bool ok, const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}
Object object(Id id) { return std::make_shared<GameEffects::Objects::ModifierObject>(id); }

using Simulation::Test::AllianceSubject;
using Simulation::Test::EmergencySubject;

void participants() {
    MeleeUnit a{}, d{};
    a.owner = 2;
    a.id = 7;
    d.owner = 4;
    d.id = 7;
    GameEffects::ProposedCombat pair{a, d, nullptr, CombatType::melee};
    GameEffects::ProposedCombat city{a, 3, nullptr, CombatType::ranged};
    GameEffects::ProposedCombat counter{5, d, nullptr, CombatType::ranged};
    GameEffects::ProposedCombat solo{a, nullptr};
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
    Simulation::Map::LiveCityMap map(4, 2, false, false);
    MeleeUnit unit{};
    GameEffects::ProposedCombat input{unit, map.GetPlot(1, 1)};
    GameEffects::Objects::ProposedCombat a{input}, b{input}, blank{GameEffects::ProposedCombat{unit, nullptr}};
    check(a.IsTemporary() && a.temporary && a.GetName() == "ProposedCombat" &&
          a.GetTypeName() == "LOC_MODIFIER_OBJECT_PROPOSED_COMBAT" &&
          a.GetTypeId().bytes.front() == 0x79 && a.GetTypeId().bytes.back() == 0x96,
          "proposal identity");
    a.EditCombat()->attack = 12;
    check(a.GetCombat()->attack == 12 && input.attack == 0 && a.GetCombat() == a.EditCombat(),
          "private proposal copy");
    check(a.GeometryPlot() == input.plot && a.GetPlotIndex() == 5 &&
          a.GetPlotLocation() == Simulation::PlotCoord{1,1} && !blank.GeometryPlot() &&
          blank.GetPlotIndex() == -1 && blank.GetPlotLocation() == Simulation::PlotCoord::Default(),
          "plot interface");
    a.SetInstanceId(-5);
    b.SetInstanceId(1);
    check(a.Less(b) && !b.Less(a) && !a.Equal(b) && a.Less(*object(-5)) &&
          !a.Equal(*object(-5)), "signed and cross-type order");
    b.SetInstanceId(-5);
    check(a.Equal(b) && !a.Less(b), "type and instance identity");
}

struct Fixture : Simulation::Test::ConstructionFixture {
    Events::Objects owners{cities, yields, {}};
    col::Roster data;
    Simulation::Congress::EmergencyStore store;
    GameCore::Game::DiplomaticRelations diplomacy{6};
    col::DiplomaticRoster groups{data, store, diplomacy};
    GameEffects::ModifierSystem system;
    GameEffects::CombatProposals proposals{&system};
    col::CombatRoster roster{groups, proposals};
    Object player, unit;
    Object alliance = std::make_shared<AllianceSubject>(22, col::AllianceReference{4, 2, 5});
    Object emergency = std::make_shared<EmergencySubject>(23, Simulation::Congress::EmergencyStore::Key{3, 2, 7});
    MeleeUnit a{}, b{}, c{};
    Fixture() {
        a.owner = 1;
        a.id = 7;
        b.owner = 2;
        b.id = 7;
        c.owner = 3;
        c.id = 9;
        game.player_to_index[1] = game.players[1].id = 1;
        processor.players[1].valid = true;
        player = owners.MakeObject(&game.players[1]);
        auto& live = grants.State(1).units.try_emplace(7, GameCore::Unit::Instance{1, 0, 7}).first->second;
        unit = owners.MakeObject(&live);
        auto& row = store.entries.emplace_back();
        row.target = 3;
        row.type = 2;
        row.start = 7;
        row.members = {5};
    }
};

void dispatch() {
    Fixture f;
    auto& p = f.proposals;
    std::string events;
    auto off = p.WhenPlayerCombatProposed(GameCore::PlayerTypes(1), [&](const Object&) { events += 'a'; });
    auto secondPlayer = p.WhenPlayerCombatProposed(GameCore::PlayerTypes(2), [&](const Object&) { events += 'b'; });
    auto stop = p.WhenUnitCombatProposed({PlayerTypes(1), 7, ComponentID::UNIT}, [&](const Object&) { events += 'A'; });
    auto secondUnit = p.WhenUnitCombatProposed({PlayerTypes(2), 7, ComponentID::UNIT}, [&](const Object&) { events += 'B'; });
    auto wrongType = p.WhenUnitCombatProposed({PlayerTypes(1), 7, ComponentID::CITY}, [&](const Object&) { events += '?'; });
    p.GetCombatProposedEvent().Subscribe([&](const Object&) { events += '!'; });
    p.ProposeCombat({f.a, f.b, nullptr, CombatType::melee});
    p.ProposeCombat({f.a, f.a, nullptr, CombatType::melee});
    p.ProposeCombat({1, f.b, nullptr, CombatType::ranged});
    p.ProposeCombat({f.a, 2, nullptr, CombatType::ranged});
    check(events == "abAB!aA!abB!abA!" && p.GetCollection().size() == 4,
          "owner dispatch precedes unit dispatch, one event per key");
    check(off.Unsubscribe() && stop.Unsubscribe(), "keyed handles detach");
    events.clear();
    auto thirdPlayer = p.WhenPlayerCombatProposed(GameCore::PlayerTypes(3), [&](const Object&) { events += 'c'; });
    auto invalidUnit = p.WhenUnitCombatProposed({PlayerTypes(3), UINT32_MAX, ComponentID::UNIT}, [&](const Object&) { events += 'C'; });
    f.c.id = UINT32_MAX;
    p.ProposeCombat({f.a, f.c, nullptr, CombatType::melee});
    p.GetCombatProposedEvent().Emit(f.player);
    check(events == "c!!", "disconnected, invalid and non-proposal inputs");
    std::vector<std::uint32_t> forgotten;
    p.destroyed = [&](auto id, GameEffects::ProposedCombat&) {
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

void lifetimes() {
    Fixture f;
    using namespace GameEffects::Collections;
    std::unique_ptr<SimpleCollection> player = std::make_unique<PlayerCombat>(f.proposals);
    std::shared_ptr<SimpleCollection> unit = std::make_shared<UnitCombat>(f.proposals);
    check(player->Initialize(f.player) && unit->Initialize(f.unit) &&
          player->OnInitialize() && unit->OnInitialize(), "rebind both combat keys");
    int players = 0, units = 0;
    player->GetOnItemsAddedOrRemoved().Subscribe([&](const Object&, bool) { ++players; });
    unit->GetOnItemsAddedOrRemoved().Subscribe([&](const Object&, bool) { ++units; });
    auto emit = [&] { f.proposals.ProposeCombat({f.a, f.b, nullptr, CombatType::melee}); };
    emit();
    check(players == 1 && units == 1, "single delivery after rebinding");
    player.reset();
    emit();
    check(players == 1 && units == 2, "virtual deletion preserves the unit listener");
    unit.reset();
    emit();
    check(players == 1 && units == 2, "last shared release detaches the unit listener");
    auto& proposed = f.proposals.GetCombatProposedEvent();
    // CombatProposals installs its own player and unit dispatchers. Isolate
    // the emergency listener so Empty() measures just its lifetime.
    auto dispatchers = std::exchange(proposed, {});
    check(!dispatchers.Empty(), "proposal dispatchers installed at construction");
    {
        GameEffects::Collections::EmergencyCombats emergency{f.roster};
        Objects out;
        check(!emergency.GetOwner() && emergency.Items(out) && out.empty() && proposed.Empty(),
              "no combat registry or subscriptions before initialization");
        check(!emergency.Initialize(f.alliance) && proposed.Empty() && emergency.Initialize(f.emergency) &&
              emergency.OnInitialize() && !proposed.Empty(), "bind only for an emergency");
        int additions = 0;
        emergency.GetOnItemsAddedOrRemoved().Subscribe([&](const Object&, bool) { ++additions; });
        proposed.Emit(std::make_shared<GameEffects::Objects::ProposedCombat>(GameEffects::ProposedCombat{f.c, nullptr}));
        check(additions == 1, "reinitialization keeps one proposal listener");
    }
    check(proposed.Empty(), "release emergency proposal listener");
    proposed = std::move(dispatchers);
    auto factory = f.roster.Factory(1, GameEffects::Collections::AllianceCombats::GetTypeName());
    check(factory && !factory->create(f.emergency), "rejected alliance owner");
    auto collection = std::make_unique<GameEffects::Collections::AllianceCombats>(f.roster);
    f.a.owner = 0;
    auto proposal = std::make_shared<GameEffects::Objects::ProposedCombat>(GameEffects::ProposedCombat{f.a, nullptr});
    check(collection->ObjectRelevant(proposal), "initial player IDs are zero");
    bool release = false;
    proposed.Subscribe([&](const Object&) { if (release) collection.reset(); });
    check(collection->Initialize(f.alliance) && !collection->ObjectRelevant(proposal),
          "alliance replaces the initial IDs");
    int additions = 0, observed = 0;
    collection->GetOnItemsAddedOrRemoved().Subscribe([&](const Object&, bool) { ++additions; });
    proposed.Subscribe([&](const Object&) { ++observed; });
    proposed.Emit(std::make_shared<GameEffects::Objects::ProposedCombat>(GameEffects::ProposedCombat{f.b, nullptr}));
    check(additions == 1 && observed == 1, "alliance receives one proposal");
    release = true;
    proposed.Emit(std::make_shared<GameEffects::Objects::ProposedCombat>(GameEffects::ProposedCombat{f.b, nullptr}));
    check(!collection && additions == 1 && observed == 2, "release during signal dispatch");
}

void collections_test() {
    Fixture f;
    GameEffects::Collections::PlayerCombat p{f.proposals};
    GameEffects::Collections::UnitCombat u{f.proposals};
    check(!u.GetOwner(), "unit combat starts unbound");
    GameEffects::Collections::AllianceCombats a{f.roster};
    GameEffects::Collections::EmergencyCombats e{f.roster};
    check(p.GetTypeName() == "COLLECTION_PLAYER_COMBAT" && u.GetTypeName() == "COLLECTION_UNIT_COMBAT" &&
          a.GetTypeName() == "COLLECTION_ALLIANCE_COMBATS" && e.GetTypeName() == "COLLECTION_EMERGENCY_COMBATS",
          "type names");
    check(!p.Initialize({}) && !p.Initialize(f.emergency) && !u.Initialize(f.player) &&
          !a.Initialize(f.emergency) && !e.Initialize(f.alliance), "owner interface gates");
    Objects out;
    check(p.Items(out) && out.empty() && u.Items(out) && a.Items(out) && e.Items(out),
          "unbound snapshots");
    check(p.Initialize(f.unit), "unit also exposes its player interface");
    check(p.Initialize(f.player) && u.Initialize(f.unit) && a.Initialize(f.alliance) &&
          e.Initialize(f.emergency), "valid subscriptions");
    std::vector<Id> players, units, allies, members;
    auto observe = [](GameEffects::Collections::SimpleCollection& collection, std::vector<Id>& ids) {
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

void proposal_release() {
    std::weak_ptr<GameEffects::Objects::ModifierObject> weak;
    MeleeUnit a{}, d{};
    GameEffects::ProposedCombat combat{a, d, nullptr, CombatType::melee};
    combat.AddPostCombatYield(0, 1, 20, false, false);
    combat.AddPostCombatYield(1, 2, 40, true, false);
    {
        GameEffects::CombatProposals proposals;
        const auto id = proposals.ProposeCombat(combat);
        weak = proposals.GetCollection().front();
        check(!weak.expired() && proposals.GetCombatInfo(id)->defense_yields.size() == 1, "owned proposal copy");
    }
    check(weak.expired() && combat.attack_yields.size() == 1, "service destruction releases outstanding proposals");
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
            dynamic_cast<GameEffects::Objects::ProposedCombat&>(*subject).EditCombat()->AdjustPlayerStrengthModifier(1, 257);
            return true;
        };
        e.remove = [&](const Object&, Id) { ++removed; return true; };
        return e;
    };
    f.system.GetLibrary().factories[6] = std::make_shared<GameEffects::Factories::DynamicModifierFactory>(
        Resolve{}, std::make_shared<CollectionFactory>(*factory), effect);
    auto d = std::make_shared<GameEffects::SimpleModifierDefinition>();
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
    lifetimes();
    collections_test();
    proposal_release();
    modifier_lifetime();
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}
