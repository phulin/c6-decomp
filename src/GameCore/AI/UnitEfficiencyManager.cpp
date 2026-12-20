#include "Simulation/Religion/Faith.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "Simulation/Movement/Plot.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/AI/UnitEfficiencyManager.hpp"

#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitAbilityModifier.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameEffects/Collections/Combat.hpp"
#include "GameEffects/GameEventHandler.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Requirements/Combat.hpp"
#include "Simulation/Modifiers/AmountEffects.hpp"
#include <algorithm>
#include <cmath>
#include <map>
#include <stdexcept>
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAiInfo.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/Definitions/Functions.hpp"

#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/Training.hpp"
#include "GameCore/Combat/Melee.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/Operations/ReligiousActions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace Simulation {
namespace {
namespace init = Initialization;
using init::Hash;
using init::Id;
using RangedOperations::Actor;
using RangedOperations::Slot;

// Unplaced previews have no external subscribers, purchases, operations or damage
// resolution. Keep their reports local, even when the host has a live game.
struct ScratchEffects final : init::Effects, Movement::Reporter, Religion::Effects,
                              Religion::FaithEffects, SkipTurn::Effects, Combat::HealthEffects {
    void Run(init::Step, Id, Id) override {}
    bool AIActive() const override { return false; }
    Hash ComponentCount() const override { return 0; }
    Id EngineLocalPlayer() const override { return -1; }
    Id HistoricalAgenda(Id) const override { return -1; }
    void SelectRandomAgendas(const init::RandomAgenda&, Id) override {}
    init::Script ResolveScriptPath() override { return init::Script::missing; }
    bool GenerateRandomMap() override { return false; }
    bool AssignStartingPositions() override { return false; }
    void ReportError(init::Error, Hash) override { throw std::logic_error("scratch player initialization"); }
    void Send(Movement::Event) override {}
    bool CanTrain(Hash, Id) override { return false; }
    bool CanConstruct(Hash, Id) override { return false; }
    Id PurchaseCost(Hash, Religion::FaithItem, Id, Id) override { return 0; }
    void NotifyPurchase(Id, Religion::FaithItem, Id) override {}
    void Notify(Id, Religion::FaithNotice) override {}
    void PurchaseSignal(Id, Id, Id) override {}
    void BalanceSignal(Id, Id) override {}
    void Report(Id, Religion::FaithReport) override {}
    void GiveFreeTokenToPlayer(Id, Id) override {}
    void CityChangedReligion(GameCore::City::Religion&, Id, Id) override {}
    void ReportReligion(const GameCore::City::Religion&, Id) override {}
    void PlayerSignal(Id, Id, Id) override {}
    void SetHasCityConvertedBy(Id, Id, const GameCore::City::Religion&) override {}
    void ReportFollowers(const GameCore::City::Religion&) override {}
    bool ReligiousAlliance(Id, Id) const override { return false; }
    Id TradePressure(const GameCore::City::Religion&, const GameCore::City::Religion&, Id, bool) const override {
        return 0;
    }
    std::optional<bool> CanStartOperation(Id, Id, Id) override { return {}; }
    void Send(Id, Hash, SkipTurn::Event) override {}
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(Id) override {}
    void Kill(Combat::MeleeUnit&, bool, Id) override { throw std::logic_error("scratch combat resolved"); }
    void DamageChanged(const Combat::MeleeUnit&, Id, Id, Id) override { throw std::logic_error("scratch combat applied"); }
    bool HealOperationAtFront(const Combat::MeleeUnit&) override { return false; }
    void ClearOperations(Combat::MeleeUnit&) override {}
    void UnitHealed(const Combat::MeleeUnit&, Id, Id) override {}
};

// Actor views borrow the actual unit, mover and formation until Destroy.
struct ScratchActor {
    SkipTurn::Context context{};
    GameCore::Unit::Operations::Manager orders;
    TurnUnit turn;
    UnitMaintenance maintenance;
    bool promote{}, notify{};
    GameCore::Unit::Experience experience;
    Actor actor;
    GameCore::Rules::Players::Shared::Instance placement;

    ScratchActor(GameCore::Unit::Instance& unit, Movement::Player& owner,
                 PlayerPromotions& promotions, ScratchEffects& effects, const GameCore::Map::IInstance& map)
        : orders{owner.units.at(unit.id), unit.operations, nullptr, context, effects},
          turn{orders.unit, unit.health, unit.operations}, maintenance{turn},
          experience{unit, unit.health, promotions, promote, notify}, actor{orders, maintenance, {experience}},
          placement{map, owner.formations.at(*orders.unit.formation), owner.units, unit.owner, orders.unit.layer} {
        context.owner = unit.owner;
        context.unit_id = unit.id;
        context.map = &map;
    }
};

// Ability owners and temporary combat subjects must refer to the scratch
// roster. Share immutable definitions with the game but no live modifiers,
// subscriptions or requirement instances.
struct ScratchAbilities {
    GameCore::Map::Improvement::Builder builder;
    Wonders::World wonders{builder};
    Harvest::World harvest;
    GameCore::Map::Terrain::Builder terrain{harvest, wonders};
    Requirements::PlotConditions plots{terrain, {}};
    Requirements::UnitConditions units{plots};
    Requirements::CombatConditions conditions{units, [](const Requirements::Object& object) {
        const auto* proposal = dynamic_cast<const GameEffects::Objects::ProposedCombat*>(object.get());
        return proposal ? proposal->GetCombat() : nullptr;
    }};
    Modifiers::Events::Objects objects;
    GameEffects::Instance effects{objects.pool, {.objects = &objects}};
    GameEffects::RequirementSystem& requirements = effects.GetRequirementSystem();
    GameEffects::ModifierSystem& system = effects.GetModifierSystem();
    GameEffects::CombatProposals& proposals = effects.GetCombatProposals();
    Modifiers::Events::GameplayEvents events{objects, system};
    bool bindSet(const GameEffects::RequirementSystem& catalog, const std::string& name) {
        if (name.empty()) return true;
        const auto set = catalog.GetRequirementSetDefinition(name);
        if (!set || !requirements.GetRequirementSetFactoryByType(set->GetTypeId())) return false;
        for (const auto& id : set->GetRequirements()) {
            const auto leaf = catalog.GetRequirementDefinition(id);
            if (!leaf || (!requirements.library.GetRequirementFactoryByType(leaf->GetTypeId()) &&
                          !requirements.GetRequirementFactoryByType(leaf->GetTypeId()))) return false;
            if (!requirements.GetRequirementDefinition(id)) requirements.AddRequirementDefinition(leaf);
        }
        requirements.AddRequirementSetDefinition(set);
        return true;
    }

    ScratchAbilities(GameCore::City::Placement& cities,
                     GameCore::Map::Improvement::Yields& tiles, GameCore::Map::Player::Visibility::Manager& vision,
                     const GameCore::Tag::Repository& tags, const GameEffects::Instance& catalog)
        : builder{cities, tiles}, harvest{builder, vision}, objects{cities, tiles, {}} {
        using GameCore::Utilities::MakeHash;
        plots.tags = &tags;
        plots.player = [](const Requirements::Object& object) {
            const auto* owner = dynamic_cast<const GameEffects::IPlayerInterface*>(object.get());
            return owner ? int(owner->GetPlayerId()) : -1;
        };
        plots.unit = [](const Requirements::Object& object) {
            const auto* owner = dynamic_cast<const GameEffects::IUnitInterface*>(object.get());
            return owner ? owner->GetUnit() : nullptr;
        };
        plots.subject.plot = [this](const Requirements::Object& object) {
            const auto* proposal = conditions.proposal(object);
            return proposal ? proposal->plot : nullptr;
        };
        // Native requirement factories obtain the scratch actor definitions
        // from their own GameEffects instance and parse the stock arguments.
        requirements.combat = &conditions;
        requirements.units = &units;
        // Instance may have loaded database defaults. Bind the live catalog's
        // resolved definitions even when it has replaced one of those rows.
        requirements.ClearAllRequirementDefinitions();
        requirements.ClearAllRequirementSetDefinitions();
        system.ClearAllModifierDefinitions();
        // Even an unplaced unit needs the negative territory tests. These
        // return NotMet for the null plot before the leaf applies Inverse.
        for (auto name : {"REQUIREMENT_UNIT_IN_OWNER_TERRITORY", "REQUIREMENT_UNIT_ON_HOME_CONTINENT",
                          "REQUIREMENT_UNIT_ADJACENT_TO_OWNER_TERRITORY"})
            units.Register(requirements, MakeHash(name), name);
        const auto collection = MakeHash("COLLECTION_UNIT_COMBAT");
        const auto strength = MakeHash("MODIFIER_UNIT_ADJUST_COMBAT_STRENGTH");
        Modifiers::ModifierRegistry registry;
        registry.resolve = requirements.Resolver();
        registry.rows.push_back({collection, MakeHash("EFFECT_ADJUST_PLAYER_STRENGTH_MODIFIER"), strength});
        Modifiers::Collections::RegisterCombatCollections(registry, proposals);
        Modifiers::RegisterEffects(registry, effects);
        system.Initialize(registry);
        for (const auto& ability : GameCore::Definitions::GetUnitAbilityDefinitions()) {
            if (!ability || ability->IsInactive()) continue;
            auto& rule = objects.rules[{Modifiers::Events::Source::ability, ability->GetCollectionIndex()}];
            rule.hash = ability->GetTypeHash();
            for (const auto* link : ability->GetUnitAbilityModifierCollection()) {
                if (!link) continue;
                const auto def = catalog.GetModifierSystem().GetModifierDefinition(link->GetModifierId());
                if (!def || def->GetTypeId() != strength ||
                    !bindSet(catalog.GetRequirementSystem(), def->GetOwnerRequirementSetId()) ||
                    !bindSet(catalog.GetRequirementSystem(), def->GetSubjectRequirementSetId())) continue;
                if (!system.GetModifierDefinition(def->GetId())) system.AddModifierDefinition(def);
                rule.modifiers.push_back(def->GetId());
            }
        }
    }

    ~ScratchAbilities() { system.ClearAllModifiers(); }
};

struct ScratchCombat {
    ScratchEffects effects;
    GameCore::Configuration::Game::Instance config;
    GameCore::Phase::Processor turns;
    // Geometry is required by the combat manager. Both units stay at the
    // invalid location assigned by InitializeInstance throughout the preview.
    Simulation::Map::LiveCityMap map{1, 1, false, false};
    init::Initializer game;
    GameCore::Game::Techs techs;
    GameCore::Game::Culture culture;
    Policies::Rules policies;
    World::Religion faith;
    init::StartingGrants grants{game, techs, culture, policies, faith, effects, effects};
    GameCore::Game::Religion religions{map, effects};
    GameCore::City::Placement cities{grants, religions};
    GameCore::Unit::Manager lifetime{cities};
    GameCore::XP2::Unit::Commands::Manager commands;
    ReligiousActions::Rules actions{lifetime, effects, commands};
    MeleeOperations::ReligiousCombat theology{actions};
    GameCore::AI::ValueManager definitions{};
    GameCore::Map::Improvement::Yields tiles{map, definitions};
    GameCore::Map::Player::Visibility::Manager vision{game};
    GameCore::Unit::Sight::Manager sight{grants, tiles, vision};
    PlayerPromotions promotions{game.gameplay, 0, {}, {}};
    std::map<Id, ScratchActor> actors;
    GameCore::Combat::Manager combat{sight, game.gameplay, effects, effects, {},
        [this](const Actor& actor) -> const auto& { return actors.at(actor.orders.unit.type).placement; }, {}};
    init::GrantPlayer* roster{};
    std::unique_ptr<ScratchAbilities> abilities;

    explicit ScratchCombat(GameCore::Game::Instance& active)
        : game{config, turns, active.gameplay, active.map, effects, &map} {
        const auto* tags = GameCore::Context::Globals::GetTags();
        const auto& catalog = GameCore::Definitions::GetUnitAbilityDefinitions();
        if (!tags || !catalog.GetCount()) return;
        grants.abilities.resize(catalog.GetCount());
        for (const auto& row : catalog) {
            if (!row) continue;
            auto& ability = grants.abilities.at(row->GetCollectionIndex());
            ability.hash = row->GetTypeHash();
            ability.inactive = row->IsInactive();
            ability.permanent = row->IsPermanent();
            ability.all_units = tags->HasTag(ability.hash, "CLASS_ALL_UNITS");
            ability.all_combat_units = tags->HasTag(ability.hash, "CLASS_ALL_COMBAT_UNITS");
            const auto keys = tags->GetTypeTags(ability.hash);
            ability.tags.insert(keys.begin(), keys.end());
        }
        for (const auto& row : GameCore::Definitions::GetUnitDefinitions())
            if (row) grants.unit_tags[row->GetCollectionIndex()] = tags->GetTypeTags(row->GetTypeHash());
        if (!active.effects) return;
        abilities = std::make_unique<ScratchAbilities>(cities, tiles, vision, *tags, *active.effects);
        abilities->events.BindUnitEffects();
    }

    bool acquire(const GameCore::Definition::UnitCollection& units) {
        game.grants = &grants;
        combat.religious = &theology;
        if (!game.InitializePlayerManager()) return false;
        auto* player = game.GetScratchPlayer(true);
        if (!player) return false;
        grants.types.resize(units.GetCount());
        for (unsigned i = 0; i < units.GetCount(); ++i) {
            const auto* row = units.At(i);
            if (!row) continue;
            auto& type = grants.types[i];
            type.hash = row->GetUnitTypeHash();
            type.formation_class = row->GetFormationClassHash();
            if (row->m_PromotionClass) type.promotion_class = *row->m_PromotionClass;
            type.domain = NameToDomainType(row->GetDomainHash());
            type.base_moves = row->m_BaseMoves;
            type.combat = row->GetCombat();
            type.ranged = row->GetRangedCombat();
            type.bombard = row->GetBombard();
            type.range = row->GetRange();
            type.sight = row->GetBaseSightRange();
            type.initial_level = row->m_InitialLevel;
            type.zoc = row->IsZoneOfControl();
            type.religious_strength = row->GetReligiousStrength();
        }
        roster = &grants.State(player->GetID());
        return true;
    }

    void create(const GameCore::Definition::UnitCollection& units, const GameCore::Definition::Unit& row) {
        auto* unit = grants.Create(init::Initializer::scratch_id, GameCore::Utilities::MakeHash(row.GetUnitType()));
        if (!unit) return;
        const auto* resolved = units.At(unit->GetType());
        if (!resolved) return;
        auto& mover = roster->movement.units.at(unit->id);
        if (!mover.formation) return;
        mover.formation_class = Harvest::GetFormationClass(grants, *unit);
        unit->health.formation_class = Combat::FormationClass(mover.formation_class);
        unit->health.domain = mover.domain;
        unit->health.anti_air_combat = resolved->GetAntiAirCombat();
        actors.try_emplace(unit->GetType(), *unit, roster->movement, promotions, effects, map);
    }

    Actor* find(Id type) {
        const auto* unit = roster->Find(type);
        auto it = actors.find(type);
        return unit && it != actors.end() && &it->second.experience.unit == unit ? &it->second.actor : nullptr;
    }

    ~ScratchCombat() {
        actors.clear();
        if (roster) {
            for (auto it = roster->Begin(); it != roster->End();) {
                auto& unit = (it++)->second;
                if (abilities) abilities->events.OnUnitDestroyed_DetachGameEffects(&unit);
                cities.Destroy(&unit);
            }
        }
        game.ReleaseScratchPlayer();
    }
};

bool matchup(ScratchCombat& scratch, GameCore::Combat::Results& attack, GameCore::Combat::Results& counter,
             const GameCore::Definition::Unit& row, const GameCore::Definition::Unit& opponent,
             unsigned other, GameCore::FixedPoint& forward, GameCore::FixedPoint& reverse) {
    // Do not retain a previous result if a replacement row is unsupported.
    forward = reverse = 0;
    auto* first = attack.GetUnit(Slot::attacker);
    auto* second = scratch.find(other);
    if (!first || !second || first->orders.unit.domain < 0 || second->orders.unit.domain < 0)
        return false;
    attack.SetUnit(Slot::defender, second);
    counter.SetUnit(Slot::attacker, second);
    GameCore::Combat::Manager::SetCombatTypeFromMembers(&attack);
    const bool generated = scratch.combat.GenerateCombatResults(attack, nullptr, true);
    GameCore::Combat::Manager::SetCombatTypeFromMembers(&counter);
    if (!scratch.combat.GenerateCombatResults(counter, nullptr, true) || !generated) return false;

    const int takenOnDefense = counter.GetDamageTo(Slot::defender);
    const int takenOnAttack = attack.GetDamageTo(Slot::attacker);
    const int dealtOnAttack = attack.GetDamageTo(Slot::defender);
    const int dealtOnDefense = counter.GetDamageTo(Slot::attacker);
    const int firstRange = row.GetRange(), secondRange = opponent.GetRange();
    const int firstMoves = row.m_BaseMoves, secondMoves = opponent.m_BaseMoves;
    const bool firstAir = first->orders.unit.domain == 1, secondAir = second->orders.unit.domain == 1;
    const int firstAA = row.GetAntiAirCombat();
    const int secondAA = opponent.GetAntiAirCombat();
    // The two XORs at 0x21bd6b4 test air and anti-air independently.
    const bool skipDelay = (firstAir != secondAir) && ((firstAA > 0) != (secondAA > 0));
    const auto delay = [](int range, int moves) {
        // cvttss2si produces INT_MIN on NaN or infinity. It blocks lag
        // as a nonzero lead before the Q8 shift drops all its bits.
        if (!moves) return INT32_MIN;
        const float turns = std::ceil((float(range) - 1.0f) / float(moves));
        return turns >= 2147483648.0f || turns < -2147483648.0f ? INT32_MIN : int(turns);
    };
    // Strict range superiority only in the first direction (0x21bd6c7..746).
    int lead = 0, lag = 0;
    if (!skipDelay && firstRange >= secondMoves && firstRange > secondRange)
        lead = delay(firstRange, secondMoves);
    if (!skipDelay && secondRange >= firstMoves && !lead)
        lag = delay(secondRange, firstMoves);

    using GameCore::FixedPoint;
    const auto turns = [](int delay, FixedPoint damage) {
        const auto duration = FixedPoint(100) / std::max(FixedPoint(1), damage);
        return std::max(FixedPoint::FromRaw(1), FixedPoint(delay) + duration);
    };
    const auto toDefeatSecond = turns(lag, FixedPoint(dealtOnAttack) + FixedPoint(dealtOnDefense));
    const auto toDefeatFirst = turns(lead, FixedPoint(takenOnDefense) + FixedPoint(takenOnAttack));
    reverse = toDefeatSecond / toDefeatFirst;
    forward = toDefeatFirst / toDefeatSecond;
    // 0x21bd8f8..a89. Cap each change against its own unadjusted value.
    const auto adjust = [](int strength, FixedPoint& air, FixedPoint& antiAir) {
        FixedPoint adjustment(0.05f);
        adjustment *= FixedPoint(strength);
        air -= std::min(air, adjustment);
        antiAir += std::min(antiAir, adjustment);
    };
    if (secondAir && firstAA > 0) adjust(firstAA, reverse, forward);
    else if (firstAir && secondAA > 0) adjust(secondAA, forward, reverse);
    return true;
}

} // namespace
} // namespace Simulation

namespace GameCore::AI {

// Linux XP2 RVA 0x21bcda0
UnitEfficiencyManager::UnitEfficiencyManager() : m_numUnitTypes(0) {}

// Linux XP2 RVA 0x21bcdd0
// Linux XP2 RVA 0x21bce40
UnitEfficiencyManager::~UnitEfficiencyManager() {
    Uninitialize();
}

// Linux XP2 RVA 0x21bcdf0
void UnitEfficiencyManager::Uninitialize() {
    available.clear();
    m_efficiencies.reset();
    m_aiTypes.reset();
    m_aiTypesMem.reset();
}

// Linux XP2 RVA 0x21bce60
void UnitEfficiencyManager::Initialize() {
    if (!Context::Globals::GetGame() || !Context::Globals::GetContext() ||
        !Context::Globals::GetDefinitions() || m_efficiencies) return;

    m_numUnitTypes = Definitions::GetUnitDefinitions().GetCount();
    auto efficiencies = std::make_unique<FixedPoint[]>(std::size_t(m_numUnitTypes) * m_numUnitTypes);
    auto aiTypes = std::make_unique<UnitAiTypeTracker[]>(m_numUnitTypes);
    aiInfoCount = Definitions::GetUnitAiInfoDefinitions().GetCount();
    // XP2 uses the byte size as an int stride at 0x21bcf81 and 0x21bd10a.
    const auto stride = UnitAiTypeTracker::GetMemSizeNeeded(aiInfoCount);
    m_aiTypesMem = std::make_unique<int32_t[]>(std::size_t(m_numUnitTypes) * stride);
    m_aiTypes = std::move(aiTypes);
    m_efficiencies = std::move(efficiencies);
    Execute(0);
}

// Linux XP2 RVA 0x21bcfe0
void UnitEfficiencyManager::Execute(uint32_t) {
    CalculateEfficiencies();
}

// Linux XP2 RVA 0x21bcff0
void UnitEfficiencyManager::CalculateEfficiencies() {
    if (!m_efficiencies) return;
    available.assign(std::size_t(m_numUnitTypes) * m_numUnitTypes, false);
    if (!m_aiTypes || !m_aiTypesMem || !Context::Globals::GetContext() ||
        !Context::Globals::GetDefinitions()) return;
    const auto& units = Definitions::GetUnitDefinitions();
    if (units.GetCount() != m_numUnitTypes ||
        Definitions::GetUnitAiInfoDefinitions().GetCount() != aiInfoCount) return;
    const auto stride = UnitAiTypeTracker::GetMemSizeNeeded(aiInfoCount);
    auto* game = Context::Globals::GetGame();
    if (!game) return;
    // Restore the caller's event state after releasing the scratch player,
    // including when a simulator service cannot create the roster.
    struct RestoreReporting {
        bool enabled = Reporting::Event::Enable(false);
        ~RestoreReporting() { Reporting::Event::Enable(enabled); }
    } reporting;
    auto scratch = std::make_unique<Simulation::ScratchCombat>(*game);
    if (!scratch->acquire(units)) return;
    const auto noncombatant = [](const Definition::Unit& unit) {
        return std::max({unit.GetCombat(), unit.GetRangedCombat(), unit.GetBombard()}) == 0 &&
               unit.GetAntiAirCombat() <= 0;
    };
    for (const auto& unit : units) {
        if (!unit) continue;
        const auto index = unit->GetCollectionIndex();
        if (index < m_numUnitTypes)
            m_aiTypes[index].Init(m_aiTypesMem.get() + std::size_t(index) * stride, aiInfoCount);
        scratch->create(units, *unit);
    }
    for (unsigned index = 0; index < m_numUnitTypes; ++index) {
        const auto* unit = units.At(index);
        if (!unit) continue;
        for (const auto* info : unit->GetAiInfoCollection()) {
            const auto* type = info ? info->GetUnitAiTypeReference() : nullptr;
            if (type) m_aiTypes[index].SetBit(type->GetCollectionIndex());
        }
        m_efficiencies[index * m_numUnitTypes + index] = 1;
        available[index * m_numUnitTypes + index] = true;
        const bool first = noncombatant(*unit);
        using Simulation::RangedOperations::Slot;
        Combat::Results attack;
        attack.SetUnit(Slot::attacker, scratch->find(index));
        Combat::Results counter;
        counter.SetUnit(Slot::defender, scratch->find(index));
        for (unsigned other = index + 1; other < m_numUnitTypes; ++other) {
            const auto* opponent = units.At(other);
            if (!opponent) continue;
            const bool second = noncombatant(*opponent);
            auto& forward = m_efficiencies[index * m_numUnitTypes + other];
            auto& reverse = m_efficiencies[other * m_numUnitTypes + index];
            if (first && second) {
                forward = reverse = 1;
            } else if (first || second) {
                forward = first ? 0.01f : 100.0f;
                // 0x21bd527 loads 1.0, unlike the 0.01 at 0x21bd540.
                reverse = first ? 100.0f : 1.0f;
            } else if (!Simulation::matchup(*scratch, attack, counter, *unit, *opponent, other, forward, reverse)) {
                continue;
            }
            available[index * m_numUnitTypes + other] = available[other * m_numUnitTypes + index] = true;
        }
    }
}

bool UnitEfficiencyManager::hasEfficiency(UnitTypes aggressor, UnitTypes defender) const {
    return !available.empty() && unsigned(aggressor) < m_numUnitTypes && unsigned(defender) < m_numUnitTypes &&
           available[unsigned(aggressor) * m_numUnitTypes + unsigned(defender)];
}

// Linux XP2 RVA 0x21bde50
GameCore::FixedPoint UnitEfficiencyManager::GetEfficiency(GameCore::UnitTypes aggressor, GameCore::UnitTypes defender) const {
    if (!hasEfficiency(aggressor, defender)) return {};
    return m_efficiencies[unsigned(aggressor) * m_numUnitTypes + unsigned(defender)];
}

// Linux XP2 RVA 0x21bde70
bool UnitEfficiencyManager::HasAiType(GameCore::UnitTypes unit, GameCore::UnitAITypes aiType) const {
    return m_aiTypes && unsigned(unit) < m_numUnitTypes &&
           m_aiTypes[unsigned(unit)].GetBit(unsigned(aiType)) != 0;
}

} // namespace GameCore::AI
