#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Player/SpyRecords.hpp"
#include "Simulation/Movement/Relations.hpp"
#include "Simulation/TurnUnit.hpp"
#include "GameCore/AI/Control/Callbacks.hpp"
#include "GameCore/Reporting/Notification/Instance.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/Elimination.hpp"
#include "SpyEffectFixture.hpp"

#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Player/Processor.hpp"

#include <array>
#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation;
constexpr PlotCoord target{4, 7}, home{1, 1};
constexpr WorkerCityID city{3, 0x80000001u};

void check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

struct Fixture {
    GameCore::Random rng;
    PromotionUnitType types[2]{{10, 2}, {11, 0}};
    PromotionType definitions[5]{{10}, {10, {3, 0}}, {10}, {10}, {11}};
    PlayerPromotions player{rng, 5, types, definitions, {}, {{0, 0}, {1, 0}, {4, 0}, {2, -1}, {3, 1}}};
    GameCore::Unit::Instance unit{2, 0, 0x80000008u};
    Combat::MeleeUnit health;
    bool ready = false, notify = false;
    GameCore::Unit::Experience xp{unit, health, player, ready, notify};
    SpyUnit spy{xp};
    GameCore::Player::Espionage spies{2};
    Fixture() {
        rng.seed = 9;
        health.owner = unit.owner;
        health.id = unit.id;
    }
};

void constructors() {
    using GameCore::Player::CapturedSpy;
    using GameCore::Player::CityWithSources;
    using GameCore::Player::OffMapSpy;
    static_assert(sizeof(CapturedSpy) == 48 && offsetof(CapturedSpy, m_ePromotions) == 24);
    static_assert(sizeof(OffMapSpy) == 72 && offsetof(OffMapSpy, m_ePromotions) == 40 &&
                  offsetof(OffMapSpy, m_iOldUnitID) == 64);
    static_assert(sizeof(CityWithSources) == 12);
    check(CityWithSources{} == SpyRecords::Source({-1, 0}, 0), "default source owner, ID and expiry");
    CapturedSpy prisoner;
    check(prisoner.m_eOwningPlayer == GameCore::PlayerTypes(-1) && !prisoner.m_eUnitTypeHash &&
          prisoner.m_iNameIndex == -1 && prisoner.m_iLevel == 1 &&
          prisoner.m_ePromotion == GameCore::UnitPromotionTypes(-1) && prisoner.m_ePromotions.empty(),
          "captured spy defaults");
    const auto captive = SpyRecords::Captive(3, 0xf0012345, 17, 4, {7, 3, 7}, 6);
    const auto same_fields = [&](const CapturedSpy& spy) {
        return spy.m_eOwningPlayer == captive.m_eOwningPlayer && spy.m_eUnitTypeHash == captive.m_eUnitTypeHash &&
               spy.m_iNameIndex == captive.m_iNameIndex && spy.m_iLevel == captive.m_iLevel &&
               spy.m_ePromotion == captive.m_ePromotion;
    };
    CapturedSpy clone(captive);
    check(same_fields(clone) && clone.m_ePromotions.data() != captive.m_ePromotions.data() &&
          std::ranges::equal(clone.m_ePromotions, captive.m_ePromotions), "captured spy copy owns promotions");
    const auto* block = clone.m_ePromotions.data();
    CapturedSpy transfer(std::move(clone));
    check(same_fields(transfer) && same_fields(clone) && !clone.m_ePromotions.data() &&
          transfer.m_ePromotions.data() == block, "move construction transfers only the promotion block");
    prisoner.m_ePromotions = SpyRecords::Promotions({2});
    check(&(prisoner = captive) == &prisoner && same_fields(prisoner) &&
          prisoner.m_ePromotions.data() != captive.m_ePromotions.data() &&
          std::ranges::equal(prisoner.m_ePromotions, captive.m_ePromotions), "captured copy assignment");
    prisoner = SpyRecords::Captive(1, 18, 8, 2, {1}, 3);
    check(&(prisoner = std::move(transfer)) == &prisoner && same_fields(prisoner) && same_fields(transfer) &&
          prisoner.m_ePromotions.data() == block && transfer.m_ePromotions.empty() &&
          !transfer.m_ePromotions.data(), "captured move assignment replaces owned promotions");

    GameCore::Player::OffMapSpy blank;
    check(!blank.m_eUnitTypeHash && blank.m_iNameIndex == -1 && blank.m_iLevel == 1 && !blank.m_iExperiencePoints &&
          !blank.m_iReturnTurn && blank.m_aiController == UINT32_MAX && blank.m_kReturnLocation == PlotCoord{-9999, -9999} &&
          blank.m_eReturnCityOwner == GameCore::PlayerTypes(-1) && blank.m_ePromotions.empty() && blank.m_iOldUnitID == UINT32_MAX,
          "off-map spy defaults");
    const auto original = SpyRecords::Traveler(0xabcd4321, 8, 3, 115, -1, 0xff001122, target,
                                               34, {9, 2, 9}, 0x80001234);
    GameCore::Player::OffMapSpy duplicate(original);
    check(duplicate == original && duplicate.m_ePromotions.data() != original.m_ePromotions.data(),
          "off-map spy copy owns promotions");
    const auto* storage = duplicate.m_ePromotions.data();
    GameCore::Player::OffMapSpy moved(std::move(duplicate));
    check(moved == original && moved.m_ePromotions.data() == storage && duplicate.m_kReturnLocation == target &&
          duplicate.m_iOldUnitID == original.m_iOldUnitID, "move transfers promotions and retains source IDs");
    blank.m_ePromotions = SpyRecords::Promotions({5});
    check(&(blank = original) == &blank && blank == original &&
          blank.m_ePromotions.data() != original.m_ePromotions.data(), "off-map copy assignment");
    blank = SpyRecords::Traveler(1, 2, 4, 7, 2, 35, home, 9, {7, 5}, 17);
    check(&(blank = std::move(moved)) == &blank && blank == original &&
          blank.m_ePromotions.data() == storage && !moved.m_ePromotions.data() &&
          moved.m_iOldUnitID == original.m_iOldUnitID && moved.m_kReturnLocation == target,
          "off-map move assignment transfers promotions and copies the trailing old ID");
    Fixture f;
    Elimination::Captivity captivity;
    captivity.spies.push_back(SpyRecords::Captive(1, 20, 42, 1));
    GameCore::Player::Espionage spies{2, captivity};
    check(spies.owner == 2 && !spies.parent && !spies.capacity &&
          std::ranges::none_of(spies.subscriptions, &GameCore::Message::Handle::get) &&
          !spies.global_offense && !spies.global_defense && !spies.extra_boosts &&
          spies.sources.empty() && spies.off_map.empty() && spies.history.empty() && captivity.spies.empty() &&
          spies.target_yields.empty() && spies.counter_yields.empty(), "new player espionage resets owned lists");
    f.unit.promotions = {1, 4};
    f.unit.citizen_name = 4;
    f.unit.veteran_name = "old";
    f.ready = f.notify = true;
    auto xp = GameCore::Unit::Experience::Create(f.unit, f.player, f.ready, f.notify);
    check(!f.ready && !f.notify && xp.level == 1 && !xp.points && xp.general_q8 == 256 &&
          !xp.attacking_q8 && f.unit.promotions.empty() && f.unit.citizen_name == -1 &&
          f.unit.veteran_name.empty(), "new experience calls reset");
    check(xp.m_pUnit.IsNULL() && xp.m_uiPromotionArraySize == 5, "default component has no parent");
    xp.Initialize();
    f.unit.promotions = {0, 3};
    f.unit.veteran_name = "veteran";
    f.unit.citizen_name = 7;
    f.unit.stored_promotions = 2;
    xp.level = 3;
    xp.points = 41;
    xp.general_q8 = 413;
    xp.attacking_q8 = -27;
    xp.no_finish_moves = 4;
    xp.at_threshold = f.ready = true;
    GameCore::Unit::Instance next{2, 0, 10};
    bool ready = false, notify = true;
    auto bound = xp;
    bound.points++;
    check(&bound.unit == &xp.unit && &bound.health == &xp.health && &bound.player == &xp.player &&
          &bound.can_promote == &f.ready && &bound.notify_needed == &f.notify &&
          bound.points == 42 && xp.points == 41, "view copy keeps bindings and copies points");
    auto copy = GameCore::Unit::Experience::Copy(xp, next, ready, notify);
    check(ready && !notify && copy.at_threshold && copy.points == 41 && copy.level == 3 &&
          copy.general_q8 == 413 && copy.attacking_q8 == -27 && copy.no_finish_moves == 4 &&
          next.stored_promotions == 2 && next.veteran_name == "veteran" && next.citizen_name == 7 &&
          next.promotions == f.unit.promotions && &copy.health == &next.health, "experience copy");
    check(copy.m_pUnit.get() == &f.unit && copy.m_uiPromotionArraySize == 5, "copy carries parent and flag extent");
    copy.Reset();
    std::weak_ptr<int> observer;
    {
        auto other = f.player;
        other.definitions = other.definitions.first(2);
        auto view = GameCore::Unit::Experience::Create(next, other, ready, notify);
        view.Initialize();
        next.promotions = {1};
        check(view.m_pUnit.get() == &next && view.m_uiPromotionArraySize == 2, "destination initialized separately");
        auto token = std::make_shared<int>(1);
        observer = token;
        view.promoted = [token](int) {};
        check(&(view = xp) == &view && &view.unit == &next && view.promoted && view.points == 41 &&
              next.promotions == f.unit.promotions && ready && !notify, "assignment preserves destination observer");
        check(view.m_pUnit.get() == &f.unit && view.m_uiPromotionArraySize == 5 &&
              &view.health == &next.health && &view.player == &other && !view.HasPromotion(1) &&
              view.HasPromotion(3) && view.GetPromotions().size() == 2, "sparse flags replace destination without clipping");
        auto& alias = view;
        check(&(view = alias) == &view && view.HasPromotion(3) && next.veteran_name == "veteran", "self assignment");
        GameCore::Unit::Instance blank_unit{2, 0, 11};
        bool blank_ready = false, blank_notify = false;
        auto empty = GameCore::Unit::Experience::Create(blank_unit, other, blank_ready, blank_notify);
        view = empty;
        check(view.m_pUnit.IsNULL() && view.m_uiPromotionArraySize == 2 && next.promotions.empty() &&
              next.veteran_name.empty() && !ready && !notify && !view.at_threshold && view.level == 1 &&
              view.points == 0 && view.promoted, "default assignment clears parent and stored experience");
    }
    check(observer.expired() && !f.unit.promotions.empty(), "experience view releases observer only");
    check(f.unit.promotions.size() == 2 && f.ready && f.unit.veteran_name == "veteran" &&
          !f.rng.calls, "copy owns independent promotions and consumes no RNG");
}

void sources() {
    GameCore::Player::Espionage spies{2};
    spies.TurnStartExpireSources(1);
    check(!spies.IsCityWithSources(city) && !spies.GetSourceTurnsRemaining(nullptr, 1), "empty sources");
    spies.AddCityWithSources(city, 10, 3, 3, Economic{67});
    spies.AddCityWithSources({4, city.id}, 11, 3, 3, Economic{100});
    spies.AddCityWithSources(city, 12, 5, 2, Economic{150});
    WorkerCityID other{3, 1};
    check(spies.sources[0].m_iExpireTurn == 16 && spies.IsCityWithSources(city) &&
          !spies.IsCityWithSources(other) && !spies.IsCityWithSources({5, city.id}) &&
          spies.GetSourceTurnsRemaining(&other, 17) == 0 &&
          spies.GetSourceTurnsRemaining(&city, 17) == -1, "whole speed scaling and first match");
    spies.TurnStartExpireSources(16);
    check(spies.sources == std::vector{SpyRecords::Source({4, city.id}, 20), SpyRecords::Source(city, 27)} &&
          spies.GetSourceTurnsRemaining(&city, 16) == 11, "expiry inclusive, duplicates retained");
    spies.TurnStartExpireSources(30);
    check(spies.sources.empty(), "overdue");
    spies.AddCityWithSources(city, INT32_MAX, 1, 1, Economic{100});
    check(spies.sources[0].m_iExpireTurn == INT32_MIN &&
          spies.GetSourceTurnsRemaining(&city, INT32_MAX) == 1, "turn arithmetic wraps");
}

void promotion_choices() {
    Fixture f;
    auto& p = f.player;
    check(p.IsPromotionOfValidClass(0, 3) && !p.IsPromotionOfValidClass(0, 4) &&
          !p.IsPromotionOfValidClass(-1, 3) && !p.IsPromotionOfValidClass(0, -1), "class and indices");
    check(!p.UnitTypeReceievesUnlimitedPromotionChoices(0) && !p.HasProposedPromotions(7),
          "ordinary limited choices");
    auto pool = p.selections;
    GameCore::Random sample;
    sample.seed = 9;
    check(PlayerPromotions::RemoveAtRandom(pool, sample) == RandomPromotionSelection{1, 0} &&
          pool == std::vector<RandomPromotionSelection>{{0, 0}, {4, 0}, {2, -1}, {3, 1}} &&
          sample.calls == 1, "erase at random preserves order");
    p.GenerateRandomPromotions(0, 7);
    // Seed 9 removes promotion indices 1, 3, 0, 2. The last has the smallest count.
    check(p.proposed == std::vector<ProposedPromotion>{{2, 7}, {1, 7}} &&
          f.rng.calls == 4 && f.rng.seed == 0x349f93c5, "full shuffle, signed count, stable ties");
    p.unlimited = {0};
    check(p.UnitTypeReceievesUnlimitedPromotionChoices(0), "unlimited list");
    p.GenerateRandomPromotions(0, 8);
    check(p.proposed == std::vector<ProposedPromotion>{{2, 7}, {1, 7}, {0, 8}, {1, 8}, {2, 8}, {3, 8}} &&
          f.rng.calls == 4, "unlimited ignores count and does not draw");
    p.SwapProposedPromotionUnitID(7, 9);
    check(!p.HasProposedPromotions(7) && p.HasProposedPromotions(9) &&
          p.IsProposedPromotion(9, 1) && p.IsProposedPromotion(9, 2) &&
          !p.IsProposedPromotion(9, 0) && !p.IsProposedPromotion(7, 1), "swap all matches");
    p.SetPromotionSelected(8, 3, false);
    p.SetPromotionSelected(8, 100, true);
    check(p.selections.back().count == 2 &&
          p.proposed == std::vector<ProposedPromotion>{{2, 9}, {1, 9}}, "increment and clear independent");
    p.unlimited.clear();
    const std::vector<PromotionType> expanded(29, PromotionType{10});
    p.definitions = expanded;
    p.selections.clear();
    for (int i = 0; i < 29; ++i) p.selections.push_back({i, 0});
    auto tied = p.selections;
    PlayerPromotions::SortByCount(std::span{tied}.first(28));
    check(tied == p.selections, "insertion pass keeps all 28 ties");
    PlayerPromotions::SortByCount(tied);
    for (int i = 0; i < 29; ++i) check(tied[i].promotion == 28 - i, "partition reverses 29 ties");
    p.proposed.clear();
    p.GenerateRandomPromotions(0, 3);
    check(f.rng.calls == 33 && f.rng.seed == 0x3c0a8f6e &&
          p.proposed == std::vector<ProposedPromotion>{{23, 3}, {0, 3}}, "large shuffled pool");
}

void promotion_predicates() {
    const RandomPromotionSelection low{11, INT32_MIN}, high{10, INT32_MAX};
    check(RandomPromotionSelection::LessByCount(low, high) &&
          !RandomPromotionSelection::LessByCount(high, low) &&
          !RandomPromotionSelection::LessByCount(low, {10, INT32_MIN}), "signed order without tie break");
    check(low.Matches(11) && !low.Matches(10), "selected promotion ignores count");
    const ProposedPromotion row{3, 0x80000001};
    check(row.Matches(0x80000001, 3) && !row.Matches(1, 3) && !row.Matches(0x80000001, 2),
          "match promotion and full recycled ID");

    Fixture f;
    auto& p = f.player;
    p.AddUnlimitedPromotionChoiceUnitType(0);
    p.AddUnlimitedPromotionChoiceUnitType(1);
    p.AddUnlimitedPromotionChoiceUnitType(0);
    check(p.unlimited == std::vector{0, 1}, "idempotent append");
    p.unlimited.push_back(0);
    p.RemoveUnlimitedPromotionChoiceUnitType(0);
    p.RemoveUnlimitedPromotionChoiceUnitType(0);
    check(p.unlimited == std::vector{1}, "remove every occurrence, including duplicate loaded data");
    Test::PlayerAmountFixture live;
    using Product = GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices;
    auto effect = Test::SpyEffect<Product>(live);
    check(!effect->Apply(live.recipient, 1), "requires a promotion manager");
    Test::PromotionEffects binding{live.roster.grants, p, 0};
    check(effect->Apply(live.recipient, 1) && p.unlimited.back() == -1 &&
          effect->Remove(live.recipient, 1) && p.unlimited == std::vector{1}, "unresolved unit type uses sentinel");
    effect = Test::SpyEffect<Product>(live, {{"UnitType", "UNIT_SPY"}});
    check(effect->Apply(live.recipient, 1) && effect->Apply(live.recipient, 1), "grant unlimited options");
    f.xp.ChangeExperience(15);
    check(effect->Remove(live.recipient, 1) && !p.UnitTypeReceievesUnlimitedPromotionChoices(0) &&
          f.rng.calls == 0 && p.proposed.size() == 4 && f.xp.CanEarnPromotion(GameCore::UnitPromotionTypes{3}, false),
          "one remove drops duplicate grants and preserves already generated choices");
}

void reset_experience() {
    Fixture f;
    auto& xp = f.xp;
    int reports = 0;
    xp.report = [&](auto, auto) { ++reports; };
    xp.SetLevelAndExperience(3, 90);
    xp.SetVeteranName(19);
    xp.SetPromotion(2);
    check(xp.GetVeteranName() == 19 && xp.GetExperienceForLevel(0) == 0 &&
          xp.GetExperienceForLevel(2) == 45 && xp.GetExperienceForLevel(3) == 90 &&
          xp.GetExperienceForLevel(-2) == 15, "name index and level thresholds");
    xp.ChangePromoteNoFinishMoves(-1);
    check(xp.no_finish_moves == 1, "negative argument increments");
    xp.no_finish_moves = INT32_MAX;
    xp.ChangePromoteNoFinishMoves(0);
    check(xp.no_finish_moves == INT32_MIN, "zero argument also increments and wraps");
    f.unit.stored_promotions = 4;
    xp.ChangeGeneralExperienceModifier(-15);
    xp.ChangeAttackingExperienceModifier(33);
    check(xp.GetExperienceModifier(false, 0) == 217 && xp.GetExperienceModifier(true, 0) == 301,
          "general and attacking modifiers store different scales");
    xp.Reset();
    check(!f.ready && !f.notify && !xp.at_threshold && !xp.points && xp.level == 1 &&
          xp.GetVeteranName() == -1 && !f.unit.stored_promotions && !xp.no_finish_moves &&
          xp.general_q8 == 256 && !xp.attacking_q8 && f.unit.promotions.empty() &&
          f.player.proposed.size() == 2 && f.rng.calls == 4 && reports == 3,
          "reset clears unit state only, without reports or new draws");
    xp.SetExperienceLocked(true);
    xp.ChangeExperience(10);
    check(!xp.points && !f.ready && !f.notify, "lock independently gates experience");
    xp.SetExperienceLocked(false);
    xp.ChangeExperience(10);
    check(xp.points == 10 && reports == 4, "unlock restores accrual");
    xp.Initialize();
    check(&xp.unit == &f.unit && xp.points == 0 && reports == 4 && f.player.proposed.size() == 2,
          "initialization resets the bound parent without touching choices");
}

void experience() {
    Fixture f;
    auto& xp = f.xp;
    std::vector<int> events;
    xp.report = [&](auto type, int value) {
        check(type == (value == -1 ? 0xa479f83f : 0x661109d9), "event type");
        events.push_back(value);
    };
    xp.SetVeteranName(22);
    check(events == std::vector<int>{-1} && f.unit.citizen_name == 22, "veteran name");
    xp.SetLevelAndExperience(2, 7);
    check(xp.GetLevel() == 2 && xp.GetExperienceForNextLevel() == 45 &&
          xp.GetExperiencePoints() == 7 && !f.ready && !f.notify, "below threshold");
    xp.ChangeExperience(0);
    xp.ChangeExperience(-1);
    f.health.damage = 100;
    xp.ChangeExperience(98);
    f.health.damage = 0;
    f.health.barbarian = true;
    xp.ChangeExperience(98);
    f.health.barbarian = false;
    check(events.size() == 2 && xp.points == 7 && f.rng.calls == 0, "rejected experience");
    xp.ChangeExperience(39);
    xp.ChangeExperience(1);
    check(events.size() == 3 && xp.points == 45 && f.ready && f.notify && xp.at_threshold &&
          f.rng.calls == 4 && f.player.IsProposedPromotion(f.unit.id, 1), "cap and generate once");
    xp.SetLevelAndExperience(1, -2);
    check(!f.ready && !f.notify && !xp.at_threshold && !xp.points && events.size() == 3, "reset flags");
    check(!xp.CanEarnPromotion(GameCore::UnitPromotionTypes{1}, false) && !xp.CanEarnPromotion(GameCore::UnitPromotionTypes{1}, true) &&
          !xp.CanEarnPromotion(GameCore::UnitPromotionTypes{0}, false) && xp.CanEarnPromotion(GameCore::UnitPromotionTypes{0}, true) &&
          !xp.CanEarnPromotion(GameCore::UnitPromotionTypes{-1}, true) && !xp.CanEarnPromotion(GameCore::UnitPromotionTypes{4}, true), "prerequisite, class, choices");
    xp.promoted = [&](int p) {
        check(xp.HasPromotion(p), "state before promotion signal");
        events.push_back(10 + p);
    };
    xp.SetPromotion(0);
    check(xp.CanEarnPromotion(GameCore::UnitPromotionTypes{1}, false), "one matching prerequisite suffices");
    xp.GrantPromotion(1, false);
    xp.GrantPromotion(1, true);
    xp.GrantPromotion(3, false);
    xp.GrantPromotion(3, true);
    xp.GrantPromotion(4, true);
    check(events == std::vector<int>{-1, -1, -1, 10, 0, 11, 1, 13, 3} &&
          std::ranges::equal(xp.GetPromotions(), SpyRecords::Promotions({0, 1, 3})) && f.player.selections[1].count == 1 &&
          f.player.HasProposedPromotions(f.unit.id), "grant retains choices and rejects duplicates");
}

void transfer() {
    Fixture f;
    auto& m = f.spies;
    f.spy.SetAiController(11);
    f.unit.citizen_name = 5;
    f.unit.promotions = {3, 0};
    f.xp.points = 15;
    m.city_at = [](PlotCoord p) -> std::optional<WorkerCityID> {
        if (p == target) return city;
        return {};
    };
    int destroyed = 0;
    m.destroy = [&](SpyUnit& u, bool flag, int by) {
        ++destroyed;
        check(&u == &f.spy && flag && by == -1 && m.GetNumSpiesOffMap() == unsigned(destroyed),
              "destroy after snapshot");
    };
    m.MoveSpyOffMap(f.spy, 0x12345678, 12, target);
    f.unit.promotions.clear();
    m.MoveSpyOffMap(f.spy, 0x12345678, -1, home);
    check(m.GetNthOffMapSpy(1).m_ePromotions.empty(), "empty travel snapshot");
    auto saved = m.GetNthOffMapSpy(0);
    check(saved == SpyRecords::Traveler(0x12345678, 5, 1, 15, 12, 11, target, 3, {0, 3}, f.unit.id) &&
          destroyed == 2 && m.GetNthOffMapSpy(1).m_eReturnCityOwner == GameCore::PlayerTypes(-1), "off-map fields");
    m.init_unit = [](int, PlotCoord, unsigned, bool) -> SpyUnit* { return nullptr; };
    check(!m.AddReturningSpy(saved), "creation failure");
    GameCore::AI::Control::Manager ai;
    GameCore::AI::Control::Callbacks callbacks;
    ai.controllers.AddAt(saved.m_aiController)->Initialize(saved.m_aiController, &callbacks);
    m.control = &ai;
    f.player.proposed = {{2, f.unit.id}};
    f.unit.id = f.health.id = 27;
    f.unit.promotions.clear();
    f.spy.controller = 4;
    f.unit.citizen_name = -1;
    std::vector<int> events;
    m.init_unit = [&](int owner, PlotCoord p, unsigned hash, bool flag) {
        check(owner == 2 && p == target && hash == saved.m_eUnitTypeHash && flag, "init params");
        return &f.spy;
    };
    f.xp.report = [&](unsigned, int value) {
        if (events.empty()) check(f.unit.citizen_name == 5 &&
            f.player.HasProposedPromotions(saved.m_iOldUnitID), "name before proposal swap");
        events.push_back(value);
    };
    m.unit_created = [&](SpyUnit& u) {
        check(u.controller == 11 && f.ready && f.notify && f.unit.promotions.size() == 2 &&
              f.player.IsProposedPromotion(27, 2), "restore before signal");
        events.push_back(8);
    };
    m.report = [&](SpyUnit& u, unsigned event, unsigned subtype) {
        check(&u == &f.spy && event == 0xb653d624 && subtype == 0x79f8c073, "spy added transfer");
        events.push_back(9);
    };
    check(m.AddReturningSpy(saved) == &f.spy && f.rng.calls == 0 &&
          events == std::vector<int>{-1, -1, 0, 3, 8, 9}, "proposal transfer prevents redraw");
    saved.m_iOldUnitID = UINT32_MAX;
    f.player.proposed = {{2, UINT32_MAX}};
    f.spy.controller = 5;
    ai.DestroyController(saved.m_aiController);
    m.unit_created = {};
    check(m.AddReturningSpy(saved) == &f.spy && f.spy.controller == 5 &&
          f.player.HasProposedPromotions(UINT32_MAX) && f.rng.calls == 4, "missing controller and old id");
}

void returns() {
    GameCore::Player::Espionage m{2};
    m.TurnStartReturnSpies(3);
    Simulation::Movement::Relations relations{4};
    relations.alliance_types.assign(6, 1);
    m.relations = &relations;
    auto make = [](unsigned type, int turn, int owner) {
        return SpyRecords::Traveler(type, 1, 2, 8, turn, 5, target, owner);
    };
    m.off_map = {make(1, -1, 4), make(2, 11, 3), make(3, 10, 3), make(4, 9, -1),
                 make(5, 90, 4), make(6, 20, -1), make(7, 13, 3), make(8, 9, 2)};
    int queries = 0, capitals = 0;
    m.city_at = [&](PlotCoord p) -> std::optional<WorkerCityID> {
        check(p == target, "lookup coordinate");
        if (++queries == 1 || queries == 6) return {};
        return city;
    };
    m.capital = [&]() -> std::optional<PlotCoord> {
        if (++capitals == 3) return {};
        return home;
    };
    std::vector<unsigned> order;
    m.init_unit = [&](int, PlotCoord p, unsigned type, bool) -> SpyUnit* {
        check(p == (type >= 5 ? home : target), "valid or redirected");
        if (type == 3) {
            check(m.off_map.size() == 2, "snapshot cleared then survivors rebuilt");
            m.off_map.push_back(make(9, 1, 3));
        }
        order.push_back(type);
        return nullptr;
    };
    m.notify = [&](int owner, const GameCore::Reporting::Notification::Instance& record) {
        check(owner == 2 && record.type == 0xc50ce99b && record.location == home, "abort at capital");
        order.push_back(0);
    };
    m.TurnStartReturnSpies(10);
    check(queries == 8 && capitals == 3 && order == std::vector<unsigned>{3, 4, 5, 0, 6, 0} &&
          m.off_map == std::vector<GameCore::Player::OffMapSpy>{make(1, -1, 4), make(2, 11, 3), make(9, 1, 3),
                                              make(7, 13, 3)}, "no retries, no capital, future returns");
}

void turn() {
    GameCore::Player::Espionage m{5};
    std::vector<unsigned> types;
    m.notify = [&](int owner, const GameCore::Reporting::Notification::Instance& r) {
        check(owner == 5 && m.off_map.empty() && m.sources.empty(), "requests after expiry and return");
        types.push_back(r.type);
    };
    m.CheckNotifications();
    check(types == std::vector<unsigned>{0x23d49db5, 0x652183a2}, "two unconditional requests");
    m.sources.push_back(SpyRecords::Source(city, 8));
    auto& returning = m.off_map.emplace_back();
    returning.m_iReturnTurn = 8;
    returning.m_kReturnLocation = target;
    m.city_at = [&](PlotCoord) {
        check(m.sources.empty(), "expiry first");
        return city;
    };
    m.init_unit = [&](int, PlotCoord, unsigned, bool) -> SpyUnit* {
        types.push_back(0);
        return nullptr;
    };
    m.DoTurn(8);
    check(types == std::vector<unsigned>{0x23d49db5, 0x652183a2, 0, 0x23d49db5, 0x652183a2},
          "activation order");
}

void decisions() {
    GameCore::Player::Espionage m{2};
    Fixture f, g;
    Simulation::Movement::Unit a, b;
    TurnUnit first{a, f.health, f.unit.operations}, next{b, g.health, g.unit.operations};
    std::array<SpyDecisionUnit, 2> rows{{{first, true, true, 2}, {next, true, true, 2}}};
    check(!m.HasEscapingSpy({}) && !m.GetNextEscapingSpy({}) && !m.IsTrackingSpy(rows) &&
          !m.GetNextPursuedSpy(rows), "empty and own units");
    check(m.HasEscapingSpy(rows) && m.GetNextEscapingSpy(rows) == &first, "first escape, no plot gate");
    f.health.delayed_death = true;
    check(m.GetNextEscapingSpy(rows) == &next, "skip delayed death");
    rows[1].spy = false;
    check(!m.HasEscapingSpy(rows), "non-spy");
    f.health.owner = g.health.owner = 7;
    f.health.delayed_death = false;
    rows[1].spy = true;
    check(!m.IsTrackingSpy(rows), "invalid location");
    next.location = target;
    check(m.IsTrackingSpy(rows) && m.GetNextPursuedSpy(rows) == &next, "foreign escape here");
    first.location = home;
    check(m.GetNextPursuedSpy(rows) == &first, "major roster order");
    rows[0].plot_owner = 4;
    rows[1].escaping = false;
    check(!m.IsTrackingSpy(rows) && !m.GetNextPursuedSpy(rows), "other territory or not escaping");
}
} // namespace

int main() {
    constructors();
    sources();
    promotion_choices();
    promotion_predicates();
    reset_experience();
    experience();
    transfer();
    returns();
    turn();
    decisions();
    std::cout << "espionage checks passed\n";
}


// XP2 test 0x2af5460 MissionHistoryRecord::toString

// XP2 test 0x2af5340 OffMapSpy::toString

// XP2 test 0x2c18dd0 Experience::toString
