#include "Simulation/Stats/Units.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include <algorithm>
#include "PlotRows.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/Reporting/Notification/PromoteUnit.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "ResearchFixture.hpp"
#include "GameCore/Player/Goody_Hut.hpp"
#include "GameEffects/Collections/Roster.hpp"
#include "GameEffects/ExternalTypes.hpp"
#include "GameEffects/Effects/GoodyHut.hpp"
#include "GameEffects/Effects/UnitHealing.hpp"
#include "UnitAmountEffectFixture.hpp"

#include "GameEffects/Effects/Congress.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/City/Buildings/Relics.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/City/Training.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "ConstructionFixture.hpp"
#include "VillageRules.hpp"
#include "GameEffects/GameEventHandler.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Map/Improvement/Entry.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GovernorEffectFixture.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation;
using namespace Simulation::Village;

void expect(bool pass, const char* what) {
    if (!pass) throw std::runtime_error(what);
}

struct PlayerSubject final : GameEffects::Objects::ModifierObject, Modifiers::Events::PlayerInterface {
    PlayerSubject(Int instance, Int player) : GameEffects::Objects::ModifierObject{instance}, player{player} {}
    Modifiers::Events::Player* EditPlayer() override { return nullptr; }
    const Modifiers::Events::Player* GetPlayer() const override { return nullptr; }
    GameCore::PlayerTypes GetPlayerId() const override { return GameCore::PlayerTypes(player); }
    Int player;
};

struct Health : Combat::HealthEffects {
    int changed = 0, cleared = 0;
    void DamageChanged(const Combat::MeleeUnit&, Int, Int, Int) override { ++changed; }
    bool HealOperationAtFront(const Combat::MeleeUnit&) override { return true; }
    void ClearOperations(Combat::MeleeUnit&) override { ++cleared; }
    void UnitHealed(const Combat::MeleeUnit&, Int, Int) override { throw std::runtime_error("healed"); }
    void Kill(Combat::MeleeUnit&, bool, Int) override { throw std::runtime_error("kill"); }
};

struct Fixture : Test::ConstructionFixture {
    GameCore::Player::Goody_Hut hut{grants};
    Unit detached{0, 0, 65536};
    Unit& unit;

    Health health;
    Movement::Relations relations;
    ImprovementEntry::Rules entry{builder, relations, health};
    GameEffects::ObjectPool pool;
    GameEffects::Instance effects{pool};
    std::shared_ptr<GameEffects::SimpleModifierDefinition> definition = std::make_shared<GameEffects::SimpleModifierDefinition>();

    GameEffects::EffectParameters arguments(Modifiers::ModifierArguments args = {}) {
        definition->arguments = std::move(args);
        return {effects, std::make_shared<Modifiers::DefinitionRef>(definition), {}};
    }

    template<class T>
    std::shared_ptr<T> create(Modifiers::ModifierArguments args) {
        auto product = GameEffects::Factories::EffectFactory<T>().Create(arguments(std::move(args)));
        auto typed = std::dynamic_pointer_cast<T>(product);
        expect(typed && !product->Apply({}, 0) && !product->Remove({}, 0), "factory and rejected null subject");
        return typed;
    }

    explicit Fixture(std::optional<Hash> live = {})
        : unit(live ? grants.State(0).units.try_emplace(*live, 0, 0, *live).first->second : detached) {
        game.grants = &grants;
        for (Int i : {0, 1}) {
            game.players[i].game = &game;
            game.players[i].id = i;
        }
        entry.villages[0] = &hut;
        grants.entry = &entry;
        unit.roster = &grants;
        config.slots[0].status = 1;
        hut.Initialize(0);
        unit.operations.location = p->location;
    }
};

void lifecycle() {
    Fixture f;
    f.game.players[7].id = 7;
    struct Observer final : Simulation::ArchiveSync {
        bool released = false, detached = false;
        void Release(FAutoArchive&, const FAutoArchive::Variable& field) noexcept override {
            const auto& counts = *static_cast<const GameCore::Player::Goody_Hut::Counts*>(field.value);
            released = field.name == "m_aiPlayerGoodies" && counts.size() == 1 && counts[0] == 17;
        }
        void Detach(FAutoArchive& archive) noexcept override {
            detached = released && archive.variables.empty() && archive.GetID() == 0x1b0007;
        }
    } observer;
    {
        GameCore::Player::Goody_Hut owned(f.grants, &f.game.players[7], &observer);
        owned.types.resize(1);
        owned.Initialize(7, true);
        owned.EditPlayerGoodies()[0] = 17;
    }
    expect(observer.detached && f.game.players[7].id == 7, "live goody counts released before archive");
    GameCore::Player::Goody_Hut fresh(f.grants, &f.game.players[7]);
    expect(fresh.m_pkParent == &f.game.players[7] && fresh.owner == 7 && fresh.PlayerGoodies().empty() &&
           fresh.m_syncArchive.GetID() == Initialization::none, "parent saved before goody definitions are initialized");
    auto& h = f.hut;
    f.config.slots[7].status = 3;
    h.types.resize(2);
    h.m_applyingGoody = true;
    h.Initialize(7);
    expect(h.owner == 7 && h.m_syncArchive.GetID() == 0x1b0007 && !h.m_applyingGoody &&
           std::ranges::equal(h.PlayerGoodies(), std::vector<Int>{0, 0}), "participant initialized");
    h.EditPlayerGoodies()[0] = 4;
    h.EditPlayerGoodies()[1] = -6;
    h.m_applyingGoody = true;
    h.Uninitialize();
    expect(h.owner == 7 && h.m_syncArchive.GetID() == UINT32_MAX && h.m_applyingGoody &&
           std::ranges::equal(h.PlayerGoodies(), std::vector<Int>{4, -6}), "uninitialize only detaches archive");
    h.types.resize(3);
    h.Reset();
    expect(!h.m_applyingGoody && std::ranges::equal(h.PlayerGoodies(), std::vector<Int>{0, 0, 0}) &&
           h.m_syncArchive.GetID() == UINT32_MAX, "clear and resize");
    h.Initialize(7, false);
    expect(h.m_syncArchive.GetID() == UINT32_MAX, "explicit participant flag takes precedence");
    h.types.clear();
    h.Initialize(2);
    expect(h.owner == 2 && h.m_syncArchive.GetID() == UINT32_MAX && h.PlayerGoodies().empty(),
           "nonparticipant initialized");
}

void start_era() {
    Fixture f;
    f.hut.ignore_turn = {true, false};
    f.config.eras = {{0xa123, 12}, {0xa456, 4}, {0xa789, 7}};
    expect(!f.hut.GetIgnoreGoodyHutTurn(), "no configured era");
    f.config.start_era = 0xa123;
    expect(f.hut.GetIgnoreGoodyHutTurn(), "hashed era resolves to index");
    f.config.start_era = 1;
    expect(!f.hut.GetIgnoreGoodyHutTurn(), "false flag");
    f.config.start_era = 0;
    expect(f.hut.GetIgnoreGoodyHutTurn(), "direct era index");
    f.config.start_era = 0xa789;
    expect(!f.hut.GetIgnoreGoodyHutTurn(), "missing StartEra row");
}

void upgrades() {
    Fixture f;
    f.grants.types.resize(4);
    f.grants.types[0].upgrades = {1, 2, 3};
    f.grants.types[1].tech = f.grants.types[2].tech = 0;
    f.grants.types[2].civic = 0;
    f.techs.definitions = {{40, 1}};
    f.culture.definitions = {{20, 2}};
    f.config.eras = {{0x1234, 3}, {0x2345, 5}, {0x3456, 4}};
    f.game.players[0].era = 0;
    auto& u = f.unit;
    auto& h = f.hut;
    expect(h.GetUpgradeUnitTypeForGoodyHut(nullptr) == -1 && !h.CanUpgradeUnitWithGoodyHut(&u),
           "noncombatant excluded");
    u.health.combat = 20;
    u.health.barbarian = true;
    expect(!h.CanUpgradeUnitWithGoodyHut(&u), "barbarian excluded");
    u.health.barbarian = false;
    expect(h.GetUpgradeUnitTypeForGoodyHut(&u) == 2 && h.CanUpgradeUnitWithGoodyHut(&u),
           "first eligible upgrade, civic overrides technology");
    f.config.eras[2].chronology = 5;
    expect(h.GetUpgradeUnitTypeForGoodyHut(&u) == 3, "no prerequisites mean chronology zero");
    f.grants.types[0].upgrades.pop_back();
    expect(!h.CanUpgradeUnitWithGoodyHut(&u), "two eras ahead");
    f.config.eras[0].chronology = 4;
    expect(h.GetUpgradeUnitTypeForGoodyHut(&u) == 1, "one era ahead, no unlock required");
}

struct Veteran : Fixture {
    bool promote = false, notify = false;
    PromotionUnitType type{1, 0};
    PlayerPromotions promotions{gameplay, 5, {&type, 1}, {}};
    GameCore::Unit::Experience xp{unit, unit.health, promotions, promote, notify};
    Experience experience{xp};
    explicit Veteran(std::optional<Hash> live = {}) : Fixture(live) {
        hut.experience = [&](const Unit& u) -> Experience& {
            expect(&u == &unit, "resolve active unit");
            return experience;
        };
    }
};

void experience_modifiers() {
    Veteran f;
    auto& e = f.experience;
    expect(e.CanEarnExperience(), "missing XP2 row");
    e.xp2_can_earn = false;
    expect(!e.CanEarnExperience(), "XP2 veto");
    e.xp2_can_earn = true;
    e.can_earn = false;
    expect(!e.CanEarnExperience(), "base veto");
    e.can_earn = true;
    f.xp.at_threshold = true;
    expect(!e.CanEarnExperience(), "promotion pending");
    e.general_q8 = 320;
    e.government_bonus = 10;
    e.attacking_percent_q8 = -10 * 256;
    expect(e.GetExperienceModifier(false) == 345 && e.GetExperienceModifier(true) == 319,
           "government and attack percentages are floored separately");
    expect(f.xp.general_q8 == 320 && f.xp.attacking_q8 == -2560, "shared unit modifiers");
    f.xp.Reset();
    expect(e.GetExperienceModifier(true) == 281 && e.CanEarnExperience(),
           "reset reaches village and combat view, retaining government bonus");
    GameCore::Player::Bonuses bonuses{f.game.players[0]};
    bonuses.policies = &f.grants.State(0).policies;
    const unsigned int definitions[]{0xc819e0a3u};
    bonuses.Reset(definitions);
    bonuses.ChangeFlatBonus(GameCore::GovernmentBonusTypes{0}, 50);
    e.bonuses = &bonuses;
    expect(e.GetExperienceModifier(false) == 384, "live government experience bonus");
    f.grants.State(0).policies.anarchy_end = 1;
    expect(e.GetExperienceModifier(false) == 256, "anarchy suppresses government experience bonus");
}

void eligibility() {
    Veteran f;
    auto& h = f.hut;
    Plot tile{f.p->location};
    SubType row{1, 4};
    expect(!h.IsValid(row, nullptr, nullptr) && !h.IsValid(row, nullptr, &tile),
           "no actor or unowned tile");
    tile.owner = 1;
    row.requires_unit = true;
    expect(!h.IsValid(row, nullptr, &tile) && h.IsValid(row, &f.unit, &tile), "unit takes precedence");
    row.requires_unit = false;
    f.grants.economic = Economic{150};
    row.turn = 5;
    f.game.SetCurrentGameTurn(6);
    expect(!h.IsValid(row, nullptr, &tile) && !h.IsValid(row, &f.unit, nullptr), "below scaled turn");
    f.game.SetCurrentGameTurn(7);
    expect(h.IsValid(row, nullptr, &tile) && h.IsValid(row, &f.unit, nullptr), "truncated minimum");
    f.game.SetCurrentGameTurn(0);
    f.config.eras = {{100, 0}};
    f.config.start_era = 0;
    h.ignore_turn = {true};
    row.min_one_city = true;
    f.game.players[1].city_order.push_back(60);
    expect(h.IsValid(row, nullptr, &tile) && !h.IsValid(row, &f.unit, &tile), "actor city count");
    f.game.players[0].city_order.push_back(42);
    row.experience = true;
    f.xp.at_threshold = true;
    expect(!h.IsValid(row, &f.unit, &tile) && h.IsValid(row, nullptr, &tile), "experience gate");
    f.xp.at_threshold = false;
    row.heal = 3;
    f.unit.health.damage = 32;
    expect(!h.IsValid(row, &f.unit, &tile), "below heal threshold");
    f.unit.health.damage = 33;
    expect(h.IsValid(row, &f.unit, &tile), "integer division of max hit points");
    row.upgrade = true;
    expect(!h.IsValid(row, &f.unit, &tile) && h.IsValid(row, nullptr, &tile), "upgrade gate");

    GameCore::Trade::Manager routes{f.map};
    h.trade = &routes;
    routes.players[0].capacity = 0;
    row = {.index = 1, .weight = 4, .trader = true};
    expect(!h.IsValid(row, nullptr, &tile) && !h.IsValid(row, &f.unit, &tile), "no trade capacity");
    ++routes.players[0].capacity;
    expect(h.IsValid(row, nullptr, &tile) && h.IsValid(row, &f.unit, &tile), "parent trade capacity");

    GameCore::Game::DiplomaticRelations relations(4);
    GameCore::Player::Diplomacy owner, minor;
    owner.player = 0;
    minor.player = 2;
    relations.players[0] = &owner;
    relations.players[2] = &minor;
    h.relations = &relations;
    row.city_state = true;
    f.game.lists.minors = {2};
    expect(!h.IsValid(row, &f.unit, &tile) && h.IsValid(row, nullptr, &tile), "unmet city-state");
    relations.SetHasMet(0, 2, 1);
    expect(h.IsValid(row, &f.unit, &tile), "met living minor");
    f.game.lists.minors.clear();
    expect(!h.IsValid(row, &f.unit, &tile), "minor no longer alive");

    row.city_state = false;
    row.strategic_resources = true;
    h.plots = &f.yields;
    GameCore::Player::Resources stock(Economic{100}, {std::nullopt, GameCore::Definition::Resource_Consumption{true, 1, 1, 50}});
    h.resources[0] = &stock;
    expect(!h.IsValid(row, &f.unit, &tile) && h.IsValid(row, nullptr, &tile), "requires strategic class");
    f.defs.resources[1].class_hash = GameCore::Utilities::MakeHash("RESOURCECLASS_STRATEGIC");
    f.defs.resources[1].tech = 0;
    f.techs.definitions = {{40, 0}};
    GameCore::Player::Techs player(f.techs);
    f.viewer.techs = &player;
    f.yields.techs = &f.techs;
    expect(!h.IsValid(row, &f.unit, &tile), "hidden strategic resource");
    f.viewer.unlocked[1] = true;
    stock.Stock()[1].amounts[0] = 50;
    expect(!h.IsValid(row, &f.unit, &tile), "at cap");
    stock.Stock()[1].reserved = 1;
    expect(h.IsValid(row, &f.unit, &tile), "reservation lowers owned amount");
    expect(f.gameplay.calls == 0, "eligibility draws nothing");
}

void selection() {
    Veteran f;
    auto& h = f.hut;
    h.types = {{1, -1, {{4, 0}, {17, 1}, {5, 3}}}, {1, 42, {{9, 1}}}, {50, 43, {{3, 1}}}};
    h.Reset();
    h.EditPlayerGoodies()[0] = 1;
    auto draw = [&] {
        f.gameplay.Initialize(13);
        const auto* result = h.GetNewType(&f.unit, nullptr, 42);
        expect(f.gameplay.calls == 2 && f.gameplay.seed == 0xb61dedd3, "two gameplay draws");
        return result;
    };
    expect(draw() == &h.types[0].subtypes[2] && std::ranges::equal(h.PlayerGoodies(), std::vector<Int>{2, 0, 0}),
           "3 / 2 rounds to 2, local reference index selects global subtype 5");
    expect(draw() == &h.types[1].subtypes[0] && std::ranges::equal(h.PlayerGoodies(), std::vector<Int>{2, 1, 0}),
           "repeated category falls to 1, exact boundary selects next category");
    h.types[0].weight = -1;
    h.types[1].subtypes[0].weight = 0;
    expect(!h.GetNewType(&f.unit, nullptr, 42) && f.gameplay.calls == 2,
           "no eligible groups consume no RNG");
    h.types[1].subtypes[0].weight = 1;
    h.types[1].subtypes[0].experience = true;
    h.EditPlayerGoodies()[1] = INT32_MAX;
    int visits = 0;
    h.experience = [&](const Unit&) -> Experience& {
        f.xp.at_threshold = ++visits == 2;
        return f.experience;
    };
    expect(!h.GetNewType(&f.unit, nullptr, 42) && visits == 2 && f.gameplay.calls == 3 &&
           h.PlayerGoodies()[1] == INT32_MAX, "second pass revalidates, failed choice leaves count");
    expect(draw() && h.PlayerGoodies()[1] == INT32_MIN, "singleton draws and counter wraps");
    h.types[1].subtypes = {{3, 1}, {4, 65536}};
    expect(draw()->index == 3 && h.PlayerGoodies()[1] == INT32_MIN + 1,
           "subtype total narrows to unsigned short");
    expect(f.map_rng.calls == 0, "map stream untouched");
}

void yield_grant() {
    Fixture f;
    auto& gold = f.grants.State(0).treasury;
    f.hut.plots = &f.yields;
    f.grants.economic = Economic{150};
    auto grant = f.create<GameEffects::Effects::GrantYield>({});
    auto& reward = *grant;
    expect(reward.Initialize(f.arguments()) && !reward.m_Amount && !reward.m_ScaleWithGameSpeed && int(reward.m_Yield) == -1 &&
           reward.Initialize(f.arguments({{"Amount", "-1.00390625"}, {"YieldType", "YIELD_SCIENCE"}})) && reward.m_Amount == -2 && int(reward.m_Yield) == 3 &&
           reward.Initialize(f.arguments({{"Amount", "25.390625"}, {"Scale", "1"}, {"YieldType", "YIELD_GOLD"}})), "whole amount, scale and yield");
    expect(!reward.Apply(&f.game.players[0]) && reward.m_Amount == 37 && gold.GetGoldBalance() == 37 * 256,
           "yield effect mutates its integer amount before granting Q8");
    reward.m_ScaleWithGameSpeed = false;
    reward.Apply(&f.game.players[0]);
    expect(!reward.Remove(&f.game.players[0]) && !reward.SupportsRemove() && gold.GetGoldBalance() == 74 * 256,
           "unscaled second grant cannot be reversed");
}

void rate_grant() {
    Fixture f;
    f.hut.plots = &f.yields;
    f.defs.yields = {{PlotYield::food}, {PlotYield::production}, {PlotYield::gold},
                     {PlotYield::science}, {PlotYield::culture}, {PlotYield::faith}};
    auto& owner = f.grants.State(0);
    GameCore::Player::Influence influence;
    GameCore::Player::Resources stock{Economic{100}, {}};
    PlayerUpkeep active{f.techs, owner.techs, owner.treasury, f.culture, owner.culture, influence, stock};
    f.game.players[0].upkeep = &active;
    auto effect = f.create<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate>({});
    auto& give = *effect;
    expect(give.Initialize(f.arguments()) && int(give.m_YieldToBaseOn) == -1 && int(give.m_YieldToGrant) == -1 && !give.m_Multiplier.GetRaw() &&
           !give.Apply(&f.game.players[0]) && !owner.treasury.GetGoldBalance(), "missing arguments");
    active.science.tributaries_q8 = 3 * 256 + 128;
    expect(give.Initialize(f.arguments({{"YieldToGrant", "YIELD_GOLD"}, {"YieldToBaseOn", "YIELD_SCIENCE"},
                                        {"Multiplier", "1.5"}})) && !give.Apply(&f.game.players[0]) &&
           owner.treasury.GetGoldBalance() == 5 * 256, "multiply full Q8 science before flooring to gold");
    active.science.tributaries_q8 = 1;
    expect(give.Initialize(f.arguments({{"YieldToGrant", "YIELD_GOLD"}, {"YieldToBaseOn", "YIELD_SCIENCE"},
                                        {"Multiplier", "-0.00390625"}})) && !give.Apply(&f.game.players[0]) &&
           !give.Remove(&f.game.players[0]) && !give.SupportsRemove() && owner.treasury.GetGoldBalance() == 4 * 256 &&
           !f.gameplay.calls, "negative fractional grant rounds down and persists");
}

void healing() {
    Fixture f;
    f.processor.players[0].valid = true;
    auto& actor = *f.grants.State(0).AddUnitSlot();
    Health health;
    Test::UnitAmountFixture live{f.cities, actor};
    live.effects.units()->health = &health;
    actor.health.damage = 70;
    auto heal = Test::CreateAmount<GameEffects::Effects::AdjustUnitHeal>(live, "50");
    expect(!heal->Apply(live.subject, 1) && actor.health.damage == 20 && !health.cleared, "partial heal");
    heal->Apply(live.subject, 1);
    heal->Apply(live.subject, 1);
    expect(actor.health.damage == 0 && health.changed == 2 && health.cleared == 1,
           "full heal clears operation once");
}

void experience_grant() {
    Veteran f;
    auto effect = f.create<GameEffects::Effects::AdjustUnitGrantExperience>({});
    auto& grant = *effect;
    expect(grant.Initialize(f.arguments()) && !grant.m_Amount && grant.Initialize(f.arguments({{"Amount", "2.99609375"}})) && grant.m_Amount == 2 &&
           !grant.SupportsRemove() && !grant.Remove(&f.unit), "grant XP arguments and removal");
    f.experience.can_earn = false;
    expect(!grant.Apply(&f.unit) && !f.xp.points, "ineligible unit");
    f.experience.can_earn = true;
    grant.Apply(&f.unit);
    expect(f.xp.points == 2 && !f.promote, "flat experience");
    expect(grant.Initialize(f.arguments({{"Amount", "-0.00390625"}})) && grant.m_Amount == -1, "fractional negative fills level");
    grant.Apply(&f.unit);
    expect(f.xp.points == 15 && f.promote && f.notify, "negative fills next threshold");
}

void relic_grant() {
    Fixture f;
    Relics::Rules rules{4, {0}, {{4}, {4}}, {{8, 4}}};
    rules.buildings.resize(1);
    Relics::Culture culture{f.gameplay, rules};
    Relics::Buildings building{f.city.identity, f.city.buildings, {{0, {{8}}}}};
    Relics::Player owner{f.grants.State(0).religion, f.map, culture, {&building, 1}};
    auto& h = f.hut;
    h.relics = &owner;
    SubType row{2, 1};
    row.relic = true;
    Plot tile{f.p->location, 0, 42};
    expect(!h.IsValid(row, &f.unit, nullptr), "no building for relic");
    f.city.buildings.entries[0] = {static_cast<std::int16_t>(f.p->index)};
    expect(h.IsValid(row, &f.unit, nullptr) && h.IsValid(row, nullptr, &tile), "free slot");
    auto effect = f.create<GameEffects::Effects::GrantRelic>({});
    auto& grant = *effect;
    expect(grant.Initialize(f.arguments()) && !grant.m_Amount && unsigned(grant.m_eRelicSource) == Initialization::none &&
           grant.Initialize(f.arguments({{"Amount", "2.99609375"}, {"RelicSource", "RELIC_SOURCE_TRIBAL_VILLAGE"}})) && grant.m_Amount == 2 &&
           unsigned(grant.m_eRelicSource) == Relics::tribal_village && !grant.SupportsRemove(),
           "relic amount and optional hashed source");
    expect(!grant.Apply(&f.game.players[0]) && !grant.Apply(nullptr) && !f.gameplay.calls, "capital required for grant");
    f.game.players[0].capital = f.city.identity.location;
    expect(!grant.Apply(nullptr) && !grant.Apply(&f.game.players[0]) &&
           !grant.Remove(&f.game.players[0]), "one-shot grant and removal return false");
    expect(culture.works.size() == 1 && culture.works[0].name == "LOC_RELIC_TRIBAL_VILLAGE" &&
           f.gameplay.calls == 1 && !h.IsValid(row, nullptr, &tile), "one draw for one vacancy");
    building.works.front().slots.push_back({8});
    expect(grant.Initialize(f.arguments({{"Amount", "-0.00390625"}})) && grant.m_Amount == -1 && unsigned(grant.m_eRelicSource) == Initialization::none &&
           !grant.Apply(&f.game.players[0]) && f.gameplay.calls == 1, "negative grant skips a vacant slot");
    expect(grant.Initialize(f.arguments({{"Amount", "1"}, {"RelicSource", "RELIC_SOURCE_CITY_STATE"}})) && !grant.Apply(&f.game.players[0]) &&
           f.gameplay.calls == 2 && culture.works.size() == 2 &&
           culture.works.back().name == "LOC_RELIC_CITY_STATE", "village adapter uses live relic slots");
}

void tech_boost() {
    Fixture f;
    f.techs.definitions = {{40, 0}};
    Simulation::Test::SetResearchNodes(f.techs, {{0}});
    f.techs.iteration = {GameCore::TechTypes{0}};
    f.techs.eras = {{0, {0}}};
    f.techs.boosts = {{0, 50}};
    auto effect = f.create<GameEffects::Effects::AdjustPlayerRandomTechnologyBoostGoodyHut>({});
    auto& grant = *effect;
    expect(grant.Initialize(f.arguments()) && !grant.m_Amount && int(grant.m_eSource) == 1
        && grant.Initialize(f.arguments({{"Amount", "2.34375"}, {"Source", "CAPTURED_CITY"}})) && grant.m_Amount == 2 && int(grant.m_eSource) == 7,
        "technology boost argument conversion");
    std::vector<Int> sources;
    f.grants.State(1).research_effects.boost = [&](auto, Int, Int, Int source) {
        sources.push_back(source);
    };
    expect(!grant.Apply(&f.game.players[1]) && f.grants.State(1).techs.boost_triggered.at(0) &&
           f.gameplay.calls == 1 && sources == std::vector<Int>{7, 7}, "single technology boost");
    expect(!grant.SupportsRemove() && !grant.Remove(&f.game.players[1]) && f.gameplay.calls == 1 &&
           f.grants.State(1).techs.boost_triggered.at(0), "village technology boost persists");
}

void civic_boost() {
    Fixture f;
    f.culture.definitions = {{40, 0}};
    Simulation::Test::SetResearchNodes(f.culture, {{0}});
    f.culture.iteration = {GameCore::CivicTypes{0}};
    f.culture.eras = {{0, {0}}};
    f.culture.boosts = {{0, 50}};
    auto effect = f.create<GameEffects::Effects::AdjustPlayerRandomCivicBoostGoodyHut>({});
    auto& grant = *effect;
    expect(grant.Initialize(f.arguments({{"Amount", "-0.00390625"}, {"Source", "CAPTURED_CITY"}})) && int(grant.m_eSource) == 7 && grant.m_Amount == -1
        && grant.Initialize(f.arguments({{"Amount", "2.34375"}, {"Source", "captured_city"}})) && int(grant.m_eSource) == 1 && grant.m_Amount == 2,
        "civic boost source requires exact match");
    std::vector<Int> sources;
    Simulation::Civics::CivicEffects effects;
    f.grants.State(1).culture.effects = &effects;
    effects.boost = [&](auto, Int, Int, Int source) { sources.push_back(source); };
    expect(!grant.Apply(&f.game.players[1]) && f.grants.State(1).culture.boost_triggered.at(0) &&
           f.gameplay.calls == 1 && sources == std::vector<Int>{1, 1}, "single civic boost");
    expect(!grant.SupportsRemove() && !grant.Remove(&f.game.players[1]) && f.gameplay.calls == 1 &&
           f.grants.State(1).culture.boost_triggered.at(0), "village civic boost persists");
}

void application() {
    Veteran f;
    auto& hut = f.hut;
    auto& u = f.unit;
    u.operations.SetNeedsMovementCompletion(true);
    hut.ApplyGoodyHut(&u, nullptr, 9);
    expect(hut.m_applyingGoody && !f.gameplay.calls && u.operations.GetNeedsMovementCompletion(),
           "no selection leaves the guard set and movement pending");
    hut.types = {{1, 9, {{12, 5}}}};
    hut.ApplyGoodyHut(&u, nullptr, 9);
    expect(!f.gameplay.calls, "latched guard prevents selection");
    hut.Reset();
    hut.plots = &f.yields;
    auto& row = hut.types[0].subtypes[0];
    row.type_hash = 35;
    row.subtype_hash = 48;
    f.game.GetSignals().unit_hut_effect.Subscribe([&](Unit* unit, GameCore::GoodyHutTypes type) {
        expect(int(type) == 12 && unit == &u, "unit and selected subtype");
        f.create<GameEffects::Effects::AdjustUnitGrantExperience>({{"Amount", "3"}})->Apply(unit);
    });
    std::vector<Int> order;
    hut.complete_movement = [&](Unit& actor) {
        expect(actor.operations.GetNeedsMovementCompletion() && hut.PlayerGoodies()[0] == 1 &&
               hut.m_applyingGoody && f.gameplay.calls == 2, "movement completion follows selection");
        actor.operations.SetNeedsMovementCompletion(false);
        order.push_back(1);
    };
    hut.unit_triggered = [&](Unit& actor, const SubType& subtype) {
        expect(subtype.index == 12 && &actor == &u && f.xp.points == 3, "unit signal");
        hut.ApplyGoodyHut(&actor, nullptr, 9);
        order.push_back(2);
    };
    hut.report = [&](Report r) {
        expect(hut.m_applyingGoody && r.target.unit == &u && r.type_hash == 35 && r.subtype_hash == 48 &&
               f.xp.points == 10, "report follows modified recon experience");
        order.push_back(3);
    };
    hut.recon_types.insert(0);
    f.experience.general_q8 = 384;
    f.game.AllocateInstance(0);
    f.config.slots[0].SetAsHuman();
    Plot tile{f.p->location, 0, 42};
    hut.ApplyGoodyHut(&u, &tile, 9);
    expect(order == std::vector<Int>{1, 2, 3} && !hut.m_applyingGoody && f.gameplay.calls == 2,
           "unit before plot, recursive activation blocked");
    hut.complete_movement = {};
    hut.unit_triggered = {};
    hut.report = {};
    f.config.slots[0].SetAsAI();
    hut.ApplyGoodyHut(&u, nullptr, 9);
    expect(f.xp.points == 13, "AI gets only the modifier");
    GameCore::Map::Instance world{f.map, f.world};
    f.game.map_instance = &world;
    f.game.GetSignals().plot_hut_effect.Subscribe([&](const GameCore::Map::Plot::Instance* plot, GameCore::GoodyHutTypes type) {
        expect(plot == world.BorrowPlot(f.p->index) && int(type) == 12, "plot and selected subtype");
        auto grant = f.create<GameEffects::Effects::GrantYield>({{"YieldType", "YIELD_GOLD"}, {"Amount", "5"}});
        grant->Apply(&f.game.players[plot->tile().GetOwner()]);
    });
    hut.plot_triggered = [&](const Plot& p, const SubType& subtype) {
        expect(&p == &tile && subtype.index == 12, "plot signal");
        order.push_back(4);
    };
    hut.report = [&](Report r) {
        expect(!r.target.unit && r.target.city == 42, "report uses city");
        order.push_back(5);
    };
    hut.ApplyGoodyHut(nullptr, &tile, 9);
    tile.city_id = 99;
    hut.ApplyGoodyHut(nullptr, &tile, 9);
    tile.city_id = UINT32_MAX;
    hut.ApplyGoodyHut(nullptr, &tile, 9);
    expect(order == std::vector<Int>{1, 2, 3, 4, 5} && hut.PlayerGoodies()[0] == 5 &&
           f.gameplay.calls == 10 && !hut.m_applyingGoody &&
           f.grants.State(0).treasury.GetGoldBalance() == 5 * 256, "only resolved city gets effects");
}

// Selected endpoints in c6-re/artifacts/linux-village-research-boost/native-{1,2,3}.
// Preserve all seven category positions. Include the eligible subtype in each
// of the three nonempty groups after resolving turn, city, contact and damage.
void archived_entries() {
    struct Entry {
        Hash seed, calls, after_seed, after_calls;
        Int group, xp;
    };
    for (const Entry entry : {Entry{0x405053c0, 614, 0x06aff03e, 616, 3, 40},
                              Entry{0xfebe2ca5, 612, 0xb8d3e488, 615, 4, 20},
                              Entry{0x2b40c539, 614, 0x997a752c, 617, 0, 20}}) {
        Veteran f{196610};
        auto& h = f.hut;
        f.game.AllocateInstance(0);
        f.config.slots[0].SetAsHuman();
        f.game.SetCurrentGameTurn(3);
        f.unit.health.id = f.unit.id;
        f.unit.operations.location = {14, 21};
        f.xp.points = 15;
        f.xp.level = 2;
        h.recon_types = {f.unit.type};
        h.types.resize(7, {100, 9});
        h.types[0].subtypes = {{.index = 2, .weight = 55}};
        h.types[3].subtypes = {{.index = 11, .weight = 20, .requires_unit = true, .experience = true}};
        h.types[4].subtypes = {{.index = 15, .weight = 55}};
        Modifiers::Events::Objects objects{f.cities, f.yields, {}};
        GameEffects::GameEventHandler events{objects, f.effects.GetModifierSystem()};
        events.BindGoodyHuts();
        h.Reset();
        f.techs.definitions.resize(77);
        f.culture.definitions.resize(61);
        f.techs.eras = {{0}};
        f.culture.eras = {{0}};
        for (Int id = 0; id <= 10; ++id) {
            f.techs.definitions[id] = {id < 3 ? 25 : id < 8 ? 50 : 80, 0};
            f.techs.nodes.emplace_back(GameCore::TechTypes{id}, true, -1);
            f.techs.eras[0].technologies.push_back(id);
            f.techs.iteration.push_back(static_cast<GameCore::TechTypes>(id));
            if (id >= 3) f.techs.boosts.push_back({id, 40});
            if (id > 6) continue;
            f.culture.definitions[id] = {id < 3 ? 40 : id == 3 || id == 6 ? 50 : 70, 0};
            f.culture.nodes.emplace_back(GameCore::CivicTypes{id}, true, -1);
            f.culture.eras[0].civics.push_back(id);
            f.culture.iteration.push_back(static_cast<GameCore::CivicTypes>(id));
            if (id > 0) f.culture.boosts.push_back({id, 40});
        }
        auto& state = f.grants.State(0);
        state.techs.Reset(f.techs);
        state.culture = GameCore::Player::Culture{f.culture};
        state.techs.queue = state.culture.queue = {0};
        state.techs.TriggerBoost(f.techs, 4);
        f.gameplay.Initialize(entry.seed);
        f.gameplay.calls = entry.calls;
        h.ApplyGoodyHut(&f.unit, nullptr, 9);
        std::vector<Int> expected(7);
        expected[entry.group] = 1;
        expect(std::ranges::equal(h.PlayerGoodies(), expected) && !h.m_applyingGoody, "archived category counters");
        expect(f.gameplay.seed == entry.after_seed && f.gameplay.calls == entry.after_calls,
               "archived RNG endpoints");
        expect(f.xp.points == entry.xp && f.xp.level == 2, "archived Scout XP");
        expect(state.techs.boost_triggered[9] == (entry.group == 4) &&
               state.techs.progress_q8[9] == (entry.group == 4 ? 7936 : 0) &&
               state.techs.queue == std::vector<Int>{0}, "Bronze Working progress");
        expect(state.culture.boost_triggered[4] == (entry.group == 0) &&
               state.culture.progress_q8[4] == (entry.group == 0 ? 6912 : 0) &&
               state.culture.queue == std::vector<Int>{0}, "State Workforce progress");
    }
}

void envoy() {
    Fixture f;
    GameCore::Player::Influence player;
    GameCore::Player::Resources resources{Economic{100}, {}};
    auto& state = f.grants.State(0);
    PlayerUpkeep upkeep{f.techs, state.techs, state.treasury, f.culture, state.culture, player, resources};
    f.game.players[0].upkeep = &upkeep;
    auto effect = f.create<GameEffects::Effects::GrantInfluenceToken>({});
    auto& grant = *effect;
    expect(grant.Initialize(f.arguments({{"Amount", "1.99609375"}})) && grant.m_Amount == 1 && !grant.Apply(&f.game.players[0]) &&
           player.tokens_to_give == 1 && !player.IsGivingTokensConsidered(), "unassigned envoy");
    expect(!grant.SupportsRemove() && !grant.Remove(&f.game.players[0]) && player.tokens_to_give == 1,
           "removal leaves the granted token");
    expect(grant.Initialize(f.arguments({{"Amount", "-0.00390625"}})) && grant.m_Amount == -1 && !grant.Apply(&f.game.players[0]) &&
           !player.tokens_to_give && grant.Initialize(f.arguments()) && !grant.m_Amount,
           "signed Q8 amount floors and an omitted amount resets to zero");
}

void favor() {
    Components::Context context;
    Components::Game components{context, {}};
    Fixture f;
    auto& manager = components.CreatePlayerManager();
    f.game.components = &components;
    auto& subject = f.game.players[0];
    subject.game = &f.game;
    subject.id = 0;
    manager.congress_index = 0;
    manager.roster[0].AddComponent(GameCore::Player::Congress::Create());
    auto* player = GameCore::Player::Congress::Edit(manager, 0);
    player->ChangeEmergencyMemberFavorModifier(13);
    auto grant = f.create<GameEffects::Effects::AddFavor>({{"Amount", "20"}});
    expect(grant->Apply(&subject) && player->favor == 20 && !grant->Remove(&subject),
           "village favor is a one-shot grant without an emergency owner");
}

void technology() {
    Fixture f;
    f.techs.definitions = {{10}, {20}, {30}};
    Simulation::Test::SetResearchNodes(f.techs, {{0}, {1}, {2, true, -256, {1}}});
    f.techs.iteration = {GameCore::TechTypes{-1}, GameCore::TechTypes{1}, GameCore::TechTypes{0}, GameCore::TechTypes{2}, GameCore::TechTypes{9}};
    f.hut.GrantRandomTechs(1, 5);
    const auto& techs = f.grants.State(1).techs;
    expect(techs.acquired == std::vector<bool>{true, true, false} && f.gameplay.calls == 2,
           "snapshot excludes newly eligible technologies");
    f.hut.GrantRandomTechs(1, 1);
    expect(techs.acquired[2] && f.gameplay.calls == 3, "new technology eligible on next grant");
}

void strategic() {
    Fixture f;
    f.hut.plots = &f.yields;
    const auto strategic = GameCore::Utilities::MakeHash("RESOURCECLASS_STRATEGIC");
    f.defs.resources = PlotRows::resources({{0, strategic, "", 0}, {1, strategic, "", 1}, {2, strategic, "", 1}});
    f.viewer.unlocked = {true, true, true};
    f.techs.definitions = {{10, 1}, {10, 0}};
    f.techs.eras = {{5}, {3}};
    GameCore::Definition::Resource_Consumption row{true, 1, 1, 50};
    GameCore::Player::Resources stock(Economic{100}, {row, row, row});
    f.hut.resources[0] = &stock;
    stock.Stock()[2].amounts[0] = 45;
    auto effect = f.create<GameEffects::Effects::AdjustMostAdvancedStrategicResourceCount>({});
    auto& grant = *effect;
    expect(grant.Initialize(f.arguments({{"Amount", "-1.00390625"}})) && grant.m_Amount == -2 && grant.Initialize(f.arguments()) && grant.m_Amount == 0 &&
           grant.Initialize(f.arguments({{"Amount", "20.5"}})), "whole strategic grant");
    expect(grant.Apply(&f.game.players[0]) && stock.Stock()[2].amounts[0] == 65,
           "last tied advanced resource, no immediate cap clamp");
    expect(grant.Apply(&f.game.players[0]) && stock.Stock()[1].amounts[0] == 20, "skip full stock");
    stock.Stock()[1].amounts[0] = stock.Stock()[0].amounts[0] = 50;
    expect(!grant.Apply(&f.game.players[0]) && !grant.Remove(&f.game.players[0]) && !grant.SupportsRemove() &&
           stock.Stock()[2].amounts[0] == 65, "none eligible, earlier grants persist");
}

struct Operations : SkipTurn::Effects {
    std::optional<bool> CanStartOperation(Int, Int, Int) override { return {}; }
    void Send(Int, Hash, SkipTurn::Event) override { ++changes; }
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(Int) override {}
    Int changes = 0;
};

void replacement() {
    Fixture f;
    auto& h = f.hut;
    f.config.eras = {{0x12345, 0}};
    f.game.players[0].era = 0;
    f.grants.types.resize(3);
    for (Int i = 0; i < 3; ++i) {
        auto& type = f.grants.types[i];
        type.hash = 0x12345 + i;
        type.combat = 20 + i;
        if (i != 2) type.upgrades.push_back(i + 1);
    }
    f.grants.plot = [](const Unit&, const GameCore::Map::IInstance::Plot&) { return Initialization::PlacementPlot{}; };
    auto* first = f.grants.InitUnit(0, 0, f.p->location);
    auto& player = f.grants.State(0);
    player.movement.units.at(first->id).embarked = true;
    first->build_charges = 2;
    first->health.damage = 20;
    first->promotions = {0, 2};
    Health health;
    h.health_effects = &health;
    PromotionType definitions[3]{};
    PromotionUnitType types[3]{};
    PlayerPromotions promotions{f.gameplay, 5, types, definitions};
    struct Flags { bool can = false, notify = false; };
    std::map<Hash, Flags> flags;
    std::map<Hash, GameCore::Unit::Experience> xp;
    std::map<Hash, Experience> views;
    std::vector<Int> levels;
    h.experience = [&](const Unit& unit) -> Experience& {
        auto& state = flags[unit.id];
        auto& live = player.units.at(unit.id);
        auto& data = xp.try_emplace(unit.id, live, live.health, promotions,
                                   state.can, state.notify).first->second;
        data.report = [&](Hash type, Int value) {
            if (type == 0xa038d885) levels.push_back(value);
        };
        return views.try_emplace(unit.id, data).first->second;
    };
    auto& initial = h.experience(*first).state;
    initial.level = 2;
    initial.points = 19;
    initial.can_promote = true;
    GameCore::Unit::Manager lifetime{f.cities};
    Operations ops;
    Upgrade upgrade{f.builder, lifetime, &ops};
    f.plot.improvement = 9;
    expect(!upgrade.GoodyHutUpgradeUnit(h, nullptr), "null upgrade");
    Unit* next = upgrade.GoodyHutUpgradeUnit(h, first);
    expect(next && next != first && first->operations.delayed_death && f.plot.improvement == -1 &&
           next->type == 1 && next->health.damage == 20 && next->processed_turn &&
           player.movement.units.at(next->id).embarked && next->build_charges == 2 &&
           next->promotions == first->promotions, "replacement transfers unit state");
    expect(xp.at(next->id).points == 19 && xp.at(next->id).level == 2 &&
           xp.at(next->id).can_promote && xp.at(next->id).at_threshold &&
           levels == std::vector<Int>{2} && ops.changes == 1, "replacement experience and charges");
    h.upgrade = &upgrade;
    auto effect = f.create<GameEffects::Effects::AdjustUnitUpgradeGoodyHut>({});
    auto& grant = *effect;
    expect(grant.Initialize(f.arguments()) && !grant.m_Amount && grant.Initialize(f.arguments({{"Amount", "-0.00390625"}})) && grant.m_Amount == -1 &&
           !grant.Apply(next) && !next->operations.delayed_death, "nonpositive upgrade count skips");
    expect(grant.Initialize(f.arguments({{"Amount", "2.99609375"}})) && grant.m_Amount == 2 && !grant.SupportsRemove() && !grant.Remove(next),
           "upgrade arguments and removal");
    expect(!grant.Apply(next) && player.units.size() == 3 && next->operations.delayed_death &&
           player.units.rbegin()->second.type == 2, "follow replacement through exhausted chain");
}

void nearest_city() {
    Fixture f;
    GameCore::Map::Player::Visibility::Manager sight{f.game};
    Harvest::World world{f.builder, sight};
    auto grant = f.create<GameEffects::Effects::AdjustCityPopulation>({{"Amount", "1"}});
    UnitNearestOwnerCity collection{world, [&](CityRecord& city) { return grant->Apply(&city); }};
    std::vector<CityRecord*> items;
    expect(collection.GetItems({-1}, items) && items.empty(), "no owner");
    expect(collection.GetItems({0, &f.unit}, items) && items.size() == 1 && items[0] == &f.city,
           "unit resolves owning city");

    namespace col = Simulation::Modifiers::Collections;
    col::Roster roster;
    auto owner = std::make_shared<PlayerSubject>(10, 0);
    auto wrapper = std::make_shared<GameEffects::Objects::ModifierObject>(11);
    roster.nearest_owner_city = [&](const Modifiers::Object& obj) -> Modifiers::Object {
        const auto* player = obj ? dynamic_cast<const Modifiers::Events::PlayerInterface*>(obj.get()) : nullptr;
        std::vector<CityRecord*> found;
        collection.GetItems({player ? int(player->GetPlayerId()) : -1, &f.unit}, found);
        return found.empty() || found.front() != &f.city ? nullptr : wrapper;
    };
    auto name = GameEffects::Collections::UnitNearestOwnerCity::GetTypeName();
    expect(name == "COLLECTION_UNIT_NEAREST_OWNER_CITY", "nearest city type");
    auto factory = roster.Factory(1, name);
    expect(factory && !factory->create({}) && !factory->create(wrapper), "player interface required");
    auto bound = std::dynamic_pointer_cast<GameEffects::Collections::UnitNearestOwnerCity>(factory->create(owner));
    Modifiers::Objects out;
    expect(bound && bound->Items(out) && out == Modifiers::Objects{wrapper}, "nearest city wrapper");
    int changes = 0;
    bound->GetOnChanged().Subscribe([&] { ++changes; });
    col::City own{wrapper, {0,42}}, foreign{wrapper, {1,42}};
    roster.built.Emit(own, true);
    roster.built.Emit(foreign, false);
    roster.city_destroyed.Emit(foreign);
    roster.city_destroyed.Emit(own);
    bound->OnCityBuiltOrDestroyed(own);
    expect(changes == 3, "nearest city refresh checks owner on both events");

    f.unit.operations.location = Initialization::invalid;
    collection.GetItems({0, &f.unit}, items);
    expect(items.size() == 1, "no unit plot");
    expect(bound->Items(out) && out.empty(), "re-query after unit leaves plot");
    collection.GetItems({0, nullptr, 42}, items);
    expect(items.size() == 2 && items.back() == &f.city, "city object is its own target");
    f.city.city.population = 2;
    expect(grant->Apply(&f.city) && f.city.city.population == 3, "population effect");
    f.unit.operations.location = {5, 5};
    expect(collection(f.hut, {0, &f.unit}) && f.city.city.population == 4,
           "nearest city receives population");
}

void free_units() {
    Fixture f;
    f.grants.entry = nullptr;
    f.grants.types.resize(2);
    f.grants.types[0].hash = 0x8855;
    f.grants.types[1].hash = 0x9966;
    auto& player = f.grants.State(0);
    player.build_units = {1, 0};
    f.grants.plot = [](const Unit&, const GameCore::Map::IInstance::Plot&) { return Initialization::PlacementPlot{}; };
    GameCore::Player::Congress congress;
    Stats::UnitDefinition defs[2]{};
    defs[1].promotion_class = 4;
    GameCore::Player::Stats stats{player.treasury, congress, {}, {}, defs};
    stats.player = &player;
    CityTraining live{f.grants, stats, 0, 42, f.city.identity.location};
    PlayerUnitProduction costs;
    costs.entries.resize(2);
    TrainingDefinition types[2]{};
    UnitTraining units{types, costs, &f.city.city};
    units.creation = &live;
    f.city.queue.effects.units = &units;
    f.grants.abilities = {{.all_units = true}};
    auto free = f.create<GameEffects::Effects::GrantFreeUnitInCity>({});
    expect(int(free->m_UnitType) == -1 && !free->m_Amount && free->m_AllowUniqueOverride &&
           free->Initialize(f.arguments({{"UnitType", "UNIT_BUILDER"}, {"Amount", "-0.00390625"}, {"AllowUniqueOverride", "0"}})) &&
           free->m_Amount == -1 && !free->m_AllowUniqueOverride && free->Apply(&f.city) &&
           player.units.empty(), "defaults and negative grant quantity");
    expect(free->Initialize(f.arguments({{"UnitType", "UNIT_BUILDER"}, {"Amount", "2.99609375"}})) && free->m_Amount == 2,
           "fractional grant quantity");
    expect(free->Apply(&f.city) && stats.constructed[1] == 2, "grant two replacement units");
    player.build_units[1] = 1;
    auto recon = f.create<GameEffects::Effects::GrantFreeUnitByClass>({});
    expect(int(recon->m_eClass) == -1 && recon->Initialize(f.arguments({{"UnitPromotionClassType", "PROMOTION_CLASS_RECON"}})),
           "resolved class and fallback");
    expect(recon->Apply(&f.city) && stats.constructed[1] == 3 &&
           player.units.rbegin()->second.operations.location == f.city.identity.location,
           "best by class ignores replacement");
    for (const auto& [id, member] : player.units) {
        expect(member.veteran.HasAbility(0) && member.GetTrade().key.id == id,
               "city grants initialize embedded unit state");
    }
    expect(!free->SupportsRemove() && !recon->SupportsRemove() && !free->Remove(&f.city) &&
           !recon->Remove(&f.city) && player.units.size() == 3, "one-shot awards cannot be revoked");
    recon->m_eClass = GameCore::UnitPromotionClassTypes{9};
    expect(recon->Apply(&f.city) && player.units.size() == 3, "no class match succeeds without creating");
    units.city = nullptr;
    recon->m_eClass = GameCore::UnitPromotionClassTypes{4};
    expect(!recon->Apply(&f.city) && !free->Apply(&f.city), "failed creation");
}

void notifications() {
    Fixture f;
    auto& h = f.hut;
    f.game.AllocateInstance(0);
    f.config.slots[0].SetAsHuman();
    Simulation::Movement::Unit moving;
    SkipTurn::Context context{};
    Operations events;
    GameCore::Unit::Operations::Manager manager{moving, f.unit.operations, nullptr, context, events};
    TurnUnit unit{moving, f.unit.health, f.unit.operations};
    unit.human = true;
    UnitStart start;
    auto& actor = start.actors.try_emplace(f.unit.id, unit, manager).first->second;
    PromotionUnitType type{1, 0};
    PlayerPromotions promotions{f.gameplay, 5, {&type, 1}, {}};
    GameCore::Unit::Experience xp{f.unit, f.unit.health, promotions, actor.can_promote, actor.notify_needed};
    Experience view{xp};
    h.experience = [&](const Unit&) -> Experience& { return view; };
    h.unit_start = &start;
    GameCore::Reporting::Notification::PromoteUnit notification;
    start.find_promotion = [&](Int) { return &notification; };
    h.types = {{1, 9, {{2, 1}}}};
    auto off = f.game.GetSignals().unit_hut_effect.Subscribe([&](Unit* unit, GameCore::GoodyHutTypes) {
        f.create<GameEffects::Effects::AdjustUnitGrantExperience>({{"Amount", "20"}})->Apply(unit);
    });
    h.Reset();
    h.ApplyGoodyHut(&f.unit, nullptr, 9);
    expect(actor.can_promote && !actor.notify_needed && notification.units.size() == 1 &&
           notification.units.front().GetID() == f.unit.id, "non-recon notification after signal");

    GameCore::Player::CulturalIdentity player{0};
    Identity::Context world{.map = &f.map};
    Governors::Rules rules;
    rules.promotions.resize(2);
    GameCore::Player::Governors governors{player, world, rules};
    Test::PlayerGovernorEffectFixture live{governors};
    auto grant = Test::CreateAmount<GameEffects::Effects::AdjustPlayerGovernorPoints>(live, "1", "Delta");
    off();
    f.game.GetSignals().unit_hut_effect.Subscribe([&](Unit*, GameCore::GoodyHutTypes) {
        grant->Apply(live.recipient, 0);
    });
    h.ApplyGoodyHut(&f.unit, nullptr, 9);
    expect(governors.points == 1, "existing governor title effect");
}

} // namespace

int main() try {
    Test::VillageRules catalog;
    auto& yields = const_cast<GameCore::Definition::YieldCollection&>(GameCore::Definitions::GetYieldDefinitions());
    for (const char* name : {"YIELD_FOOD", "YIELD_PRODUCTION", "YIELD_GOLD", "YIELD_SCIENCE"}) {
        auto row = std::make_unique<GameCore::Definition::Yield>();
        row->SetYieldType(name);
        row->SetCollectionIndex(yields.size());
        yields.push_back(std::move(row));
    }
    auto builder = std::make_unique<GameCore::Definition::Unit>();
    builder->SetUnitType("UNIT_BUILDER");
    builder->SetCollectionIndex(0);
    const_cast<GameCore::Definition::UnitCollection&>(GameCore::Definitions::GetUnitDefinitions()).push_back(std::move(builder));
    auto recon = std::make_unique<GameCore::Definition::UnitPromotionClass>();
    recon->SetPromotionClassType("PROMOTION_CLASS_RECON");
    recon->SetCollectionIndex(4);
    const_cast<GameCore::Definition::UnitPromotionClassCollection&>(
        GameCore::Definitions::GetUnitPromotionClassDefinitions()).push_back(std::move(recon));
    lifecycle();
    start_era();
    upgrades();
    experience_modifiers();
    eligibility();
    selection();
    yield_grant();
    rate_grant();
    healing();
    experience_grant();
    relic_grant();
    tech_boost();
    civic_boost();
    application();
    archived_entries();
    envoy();
    favor();
    technology();
    strategic();
    replacement();
    nearest_city();
    free_units();
    notifications();
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}
