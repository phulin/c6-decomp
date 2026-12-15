#include "GameCore/AI/UnitEfficiencyManager.hpp"

#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitAbilityModifier.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Collections/Combat.hpp"
#include "GameEffects/Effects/Combat.hpp"
#include "GameEffects/GameEventHandler.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Requirements/Combat.hpp"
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

#include "GameCore/City/Founding.hpp"
#include "GameCore/City/Training.hpp"
#include "GameCore/Combat/Melee.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/Operations/ReligiousActions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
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
    GameEffects::RequirementSystem requirements;
    GameEffects::ModifierSystem system;
    GameEffects::CombatProposals proposals{&system};
    Modifiers::Events::Objects objects;
    Modifiers::Events::GameplayEvents events{objects, system};
    Modifiers::Collections::Roster players;
    Congress::EmergencyStore emergencies;
    GameCore::Game::DiplomaticRelations diplomacy{0};
    Modifiers::Collections::DiplomaticRoster groups{players, emergencies, diplomacy};
    Modifiers::Collections::CombatRoster roster{groups, proposals};
    Combat::ProposalBindings bindings;

    bool bindSet(const GameEffects::RequirementSystem& catalog, const std::string& name) {
        if (name.empty() || requirements.GetRequirementSetDefinition(name)) return true;
        const auto set = catalog.GetRequirementSetDefinition(name);
        if (!set || !requirements.GetRequirementSetFactoryByType(set->GetTypeId())) return false;
        for (const auto& id : set->GetRequirements()) {
            const auto leaf = catalog.GetRequirementDefinition(id);
            if (!leaf || !requirements.GetRequirementFactoryByType(leaf->GetTypeId())) return false;
            if (!requirements.GetRequirementDefinition(id)) requirements.AddRequirementDefinition(leaf);
        }
        requirements.AddRequirementSetDefinition(set);
        return true;
    }

    ScratchAbilities(init::Initializer& game, GameCore::City::Placement& cities,
                     GameCore::Map::Improvement::Yields& tiles, GameCore::Map::Player::Visibility::Manager& vision,
                     const GameCore::Tag::Repository& tags, const GameEffects::Instance& catalog)
        : builder{cities, tiles}, harvest{builder, vision}, objects{cities, tiles, {}}, bindings{game} {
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
        units.proposal = conditions.proposal;
        units.arguments = [](const Requirements::Parameters& p) {
            GameEffects::ArgumentProcessor args(p.definition->GetArguments(), {});
            Requirements::UnitArguments result;
            result.tag = args.GetStringValue("Tag", "");
            result.promotion_class = args.GetStringValue("UnitPromotionClass", "");
            return result;
        };
        conditions.arguments = [](const Requirements::Parameters& p) {
            GameEffects::ArgumentProcessor args(p.definition->GetArguments(), {});
            Requirements::CombatArguments result;
            result.combat_type = args.GetStringValue("CombatType", "");
            return result;
        };
        for (auto name : {"REQUIREMENT_OPPONENT_UNIT_TAG_MATCHES", "REQUIREMENT_OPPONENT_UNIT_PROMOTION_CLASS_MATCHES",
                          "REQUIREMENT_COMBAT_TYPE_MATCHES", "REQUIREMENT_OPPONENT_IS_DISTRICT"})
            conditions.Register(requirements, MakeHash(name), name);
        Combat::CombatQueries queries{conditions.proposal, plots.player};
        queries.Register(requirements, MakeHash("REQUIREMENT_PLAYER_IS_ATTACKING"), "REQUIREMENT_PLAYER_IS_ATTACKING");
        // Even an unplaced unit needs the negative territory tests. These
        // return NotMet for the null plot before the leaf applies Inverse.
        for (auto name : {"REQUIREMENT_UNIT_IN_OWNER_TERRITORY", "REQUIREMENT_UNIT_ON_HOME_CONTINENT",
                          "REQUIREMENT_UNIT_ADJACENT_TO_OWNER_TERRITORY"})
            units.Register(requirements, MakeHash(name), name);
        requirements.set_types[MakeHash("REQUIREMENTSET_TEST_ALL")] = [] {
            return std::make_shared<GameEffects::RequirementSets::TestAll>();
        };
        requirements.set_types[MakeHash("REQUIREMENTSET_TEST_ANY")] = [] {
            return std::make_shared<GameEffects::RequirementSets::TestAny>();
        };

        proposals.objects = &objects;
        bindings.unit = [](const Modifiers::Object& object) {
            const auto* owner = object->QueryInterface<GameEffects::IUnitInterface>();
            return owner ? owner->GetUnit() : nullptr;
        };
        bindings.player = [](const Modifiers::Object& object) {
            const auto* owner = object->QueryInterface<GameEffects::IPlayerInterface>();
            return owner ? owner->GetPlayer() : nullptr;
        };
        roster.unit = [this](const Modifiers::Object& object) {
            const auto* unit = bindings.unit(object);
            return unit ? &unit->health : nullptr;
        };
        const auto collection = roster.Factory(MakeHash("COLLECTION_UNIT_COMBAT"), "COLLECTION_UNIT_COMBAT");
        const auto effect = bindings.Factory(MakeHash("EFFECT_ADJUST_PLAYER_STRENGTH_MODIFIER"),
                                             "EFFECT_ADJUST_PLAYER_STRENGTH_MODIFIER");
        const auto strength = MakeHash("MODIFIER_UNIT_ADJUST_COMBAT_STRENGTH");
        system.GetLibrary().factories[strength] = std::make_shared<GameEffects::Factories::DynamicModifierFactory>(
            requirements.Resolver(), std::make_shared<Modifiers::CollectionFactory>(collection.value()),
            std::make_shared<Modifiers::EffectFactory>(effect.value()));
        for (const auto& ability : GameCore::Definitions::GetUnitAbilityDefinitions()) {
            if (!ability || ability->IsInactive()) continue;
            auto& rule = objects.rules[{Modifiers::Events::Source::ability, ability->GetCollectionIndex()}];
            rule.hash = ability->GetTypeHash();
            for (const auto* link : ability->GetUnitAbilityModifierCollection()) {
                if (!link) continue;
                const auto def = catalog.GetModifierSystem().GetModifierDefinition(link->GetModifierId());
                if (!def || def->GetTypeId() != strength || !def->GetOwnerRequirementSetId().empty() ||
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
    GameCore::Map::IInstance map{1, 1, false, false};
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
        abilities = std::make_unique<ScratchAbilities>(game, cities, tiles, vision, *tags, *active.effects);
        combat.proposals = &abilities->proposals;
        grants.ability_signal = [this](GameCore::Unit::Instance& unit, Id type, bool earned) {
            if (earned) abilities->events.OnUnitAbilityEarned_AttachGameEffects(&unit, type);
            else abilities->events.OnUnitAbilityRevoked_DetachGameEffects(&unit, type);
        };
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
    const int firstRange = first->xp.state.unit.range, secondRange = second->xp.state.unit.range;
    const int firstMoves = *first->orders.unit.base_moves, secondMoves = *second->orders.unit.base_moves;
    const bool firstAir = first->orders.unit.domain == 1, secondAir = second->orders.unit.domain == 1;
    const int firstAA = first->maintenance.unit.health.anti_air_combat;
    const int secondAA = second->maintenance.unit.health.anti_air_combat;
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
    /* XP2 assembly
    0x21bcff0: push   rbp
    0x21bcff1: push   r15
    0x21bcff3: push   r14
    0x21bcff5: push   r13
    0x21bcff7: push   r12
    0x21bcff9: push   rbx
    0x21bcffa: sub    rsp,0x2058
    0x21bd001: mov    r12,rdi
    0x21bd004: xor    edi,edi
    0x21bd006: call   1f3f900 <GameCore::Reporting::Event::Enable(bool)@plt>
    0x21bd00b: mov    r14d,eax
    0x21bd00e: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21bd013: mov    rbp,QWORD PTR [rax]
    0x21bd016: lea    rdx,[rip+0xc755db]        # 2e325f8 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Planning::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Planning::Manager*, void (GameCore::AI::Planning::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x108>
    0x21bd01d: mov    esi,0x7dc77f75
    0x21bd022: xor    ecx,ecx
    0x21bd024: xor    r8d,r8d
    0x21bd027: mov    rdi,rax
    0x21bd02a: call   QWORD PTR [rbp+0x40]
    0x21bd02d: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21bd032: mov    rbx,rax
    0x21bd035: mov    rax,QWORD PTR [rbx]
    0x21bd038: mov    rbp,QWORD PTR [rax+0x28]
    0x21bd03c: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21bd041: mov    rcx,QWORD PTR [rax]
    0x21bd044: mov    esi,0x10b39140
    0x21bd049: mov    rdi,rax
    0x21bd04c: call   QWORD PTR [rcx+0x20]
    0x21bd04f: movzx  edx,al
    0x21bd052: mov    esi,0x7dc77f75
    0x21bd057: mov    rdi,rbx
    0x21bd05a: call   rbp
    0x21bd05c: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x21bd061: mov    rbp,rax
    0x21bd064: mov    rdi,rbp
    0x21bd067: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x21bd06c: mov    DWORD PTR [r12+0x28],eax
    0x21bd071: call   1ec9000 <GameCore::Definitions::GetUnitAiInfoDefinitions()@plt>
    0x21bd076: mov    rdi,rax
    0x21bd079: call   1f0dbb0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo>::GetCount() const@plt>
    0x21bd07e: mov    ebx,eax
    0x21bd080: mov    edi,ebx
    0x21bd082: call   1e53c10 <Types::DynamicBitField<int>::GetMemSizeNeeded(unsigned int)@plt>
    0x21bd087: mov    r15d,eax
    0x21bd08a: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21bd08f: mov    esi,0x1
    0x21bd094: mov    rdi,rax
    0x21bd097: call   1e0f510 <GameCore::Player::Manager::GetScratchPlayer(bool)@plt>
    0x21bd09c: mov    r13,rax
    0x21bd09f: test   r13,r13
    0x21bd0a2: je     21bdd9c
    0x21bd0a8: mov    BYTE PTR [rsp+0x17],r14b
    0x21bd0ad: mov    rdi,rbp
    0x21bd0b0: call   1f2fb40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin() const@plt>
    0x21bd0b5: mov    r14d,ebx
    0x21bd0b8: mov    rbx,rax
    0x21bd0bb: mov    QWORD PTR [rsp+0x30],rbp
    0x21bd0c0: mov    rdi,rbp
    0x21bd0c3: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x21bd0c8: mov    DWORD PTR [rsp+0x10],r15d
    0x21bd0cd: mov    r15,rax
    0x21bd0d0: cmp    rbx,r15
    0x21bd0d3: mov    QWORD PTR [rsp+0x40],r13
    0x21bd0d8: je     21bd171
    0x21bd0de: xchg   ax,ax
    0x21bd0e0: mov    ebp,r14d
    0x21bd0e3: mov    r14,QWORD PTR [r12+0x38]
    0x21bd0e8: mov    rdi,QWORD PTR [rbx]
    0x21bd0eb: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x21bd0f0: mov    r13d,eax
    0x21bd0f3: shl    r13,0x4
    0x21bd0f7: add    r13,r14
    0x21bd0fa: mov    r14d,ebp
    0x21bd0fd: mov    rbp,QWORD PTR [r12+0x40]
    0x21bd102: mov    rdi,QWORD PTR [rbx]
    0x21bd105: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x21bd10a: imul   eax,DWORD PTR [rsp+0x10]
    0x21bd10f: lea    rsi,[rax*4+0x0]
    0x21bd117: add    rsi,rbp
    0x21bd11a: mov    rdi,r13
    0x21bd11d: mov    r13,QWORD PTR [rsp+0x40]
    0x21bd122: mov    edx,r14d
    0x21bd125: call   1e8a2e0 <Types::DynamicBitField<int>::Init(int*, unsigned int)@plt>
    0x21bd12a: lea    rbp,[rsp+0x108]
    0x21bd132: mov    rdi,rbp
    0x21bd135: call   1e193e0 <GameCore::Unit::InitializationParameters::InitializationParameters()@plt>
    0x21bd13a: mov    rdi,QWORD PTR [rbx]
    0x21bd13d: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x21bd142: mov    rdi,rax
    0x21bd145: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21bd14a: mov    DWORD PTR [rsp+0x10c],eax
    0x21bd151: mov    rdi,r13
    0x21bd154: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x21bd159: mov    rdi,rax
    0x21bd15c: mov    rsi,rbp
    0x21bd15f: call   1e27100 <GameCore::Player::Units::Create(GameCore::Unit::InitializationParameters const&)@plt>
    0x21bd164: add    rbx,0x8
    0x21bd168: cmp    r15,rbx
    0x21bd16b: jne    21bd0e0
    0x21bd171: cmp    DWORD PTR [r12+0x28],0x0
    0x21bd177: mov    QWORD PTR [rsp+0x18],r12
    0x21bd17c: mov    r15,QWORD PTR [rsp+0x30]
    0x21bd181: je     21bdb33
    0x21bd187: xor    r14d,r14d
    0x21bd18a: mov    rdi,r15
    0x21bd18d: mov    esi,r14d
    0x21bd190: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x21bd195: mov    QWORD PTR [rsp+0x68],rax
    0x21bd19a: mov    rdi,rax
    0x21bd19d: call   1e7d7a0 <GameCore::Definition::Unit::GetAiInfoCollection() const@plt>
    0x21bd1a2: mov    rbp,rax
    0x21bd1a5: mov    rdi,rbp
    0x21bd1a8: call   1f0e7b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::begin() const@plt>
    0x21bd1ad: mov    rbx,rax
    0x21bd1b0: mov    rdi,rbp
    0x21bd1b3: call   1e15290 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::end() const@plt>
    0x21bd1b8: mov    r15,rax
    0x21bd1bb: cmp    rbx,r15
    0x21bd1be: je     21bd1ef
    0x21bd1c0: mov    rdi,QWORD PTR [rbx]
    0x21bd1c3: mov    rbp,r14
    0x21bd1c6: shl    rbp,0x4
    0x21bd1ca: add    rbp,QWORD PTR [r12+0x38]
    0x21bd1cf: call   1fadf80 <GameCore::Definition::UnitAiInfo::GetUnitAiTypeReference() const@plt>
    0x21bd1d4: mov    rdi,rax
    0x21bd1d7: call   1e85010 <GameCore::Definition::UnitAiType::GetCollectionIndex() const@plt>
    0x21bd1dc: mov    rdi,rbp
    0x21bd1df: mov    esi,eax
    0x21bd1e1: call   1ecadf0 <Types::DynamicBitField<int>::SetBit(unsigned int)@plt>
    0x21bd1e6: add    rbx,0x8
    0x21bd1ea: cmp    r15,rbx
    0x21bd1ed: jne    21bd1c0
    0x21bd1ef: mov    rax,QWORD PTR [r12+0x30]
    0x21bd1f4: mov    ecx,DWORD PTR [r12+0x28]
    0x21bd1f9: imul   ecx,r14d
    0x21bd1fd: mov    QWORD PTR [rsp+0x28],r14
    0x21bd202: add    ecx,r14d
    0x21bd205: lea    rdi,[rax+rcx*4]
    0x21bd209: movss  xmm0,DWORD PTR [rip+0xc3da5b]        # 2dfac6c <_fini+0xc98>
    0x21bd211: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x21bd216: mov    rbx,QWORD PTR [rsp+0x68]
    0x21bd21b: mov    rdi,rbx
    0x21bd21e: call   1f5b350 <GameCore::Definition::Unit::GetCombat() const@plt>
    0x21bd223: mov    r14d,eax
    0x21bd226: mov    rdi,rbx
    0x21bd229: call   1f3f160 <GameCore::Definition::Unit::GetRangedCombat() const@plt>
    0x21bd22e: mov    ebp,eax
    0x21bd230: mov    rdi,rbx
    0x21bd233: call   1f2efb0 <GameCore::Definition::Unit::GetBombard() const@plt>
    0x21bd238: mov    rdi,rbx
    0x21bd23b: cmp    ebp,eax
    0x21bd23d: jle    21bd250
    0x21bd23f: call   1f3f160 <GameCore::Definition::Unit::GetRangedCombat() const@plt>
    0x21bd244: jmp    21bd255
    0x21bd246: cs nop WORD PTR [rax+rax*1+0x0]
    0x21bd250: call   1f2efb0 <GameCore::Definition::Unit::GetBombard() const@plt>
    0x21bd255: mov    r15,QWORD PTR [rsp+0x30]
    0x21bd25a: mov    rdi,rbx
    0x21bd25d: cmp    r14d,eax
    0x21bd260: jle    21bd270
    0x21bd262: call   1f5b350 <GameCore::Definition::Unit::GetCombat() const@plt>
    0x21bd267: mov    ebp,eax
    0x21bd269: mov    r14,QWORD PTR [rsp+0x28]
    0x21bd26e: jmp    21bd299
    0x21bd270: call   1f3f160 <GameCore::Definition::Unit::GetRangedCombat() const@plt>
    0x21bd275: mov    ebp,eax
    0x21bd277: mov    rdi,rbx
    0x21bd27a: call   1f2efb0 <GameCore::Definition::Unit::GetBombard() const@plt>
    0x21bd27f: cmp    ebp,eax
    0x21bd281: mov    r14,QWORD PTR [rsp+0x28]
    0x21bd286: mov    rdi,rbx
    0x21bd289: jle    21bd292
    0x21bd28b: call   1f3f160 <GameCore::Definition::Unit::GetRangedCombat() const@plt>
    0x21bd290: jmp    21bd297
    0x21bd292: call   1f2efb0 <GameCore::Definition::Unit::GetBombard() const@plt>
    0x21bd297: mov    ebp,eax
    0x21bd299: mov    rdi,rbx
    0x21bd29c: call   1f5b350 <GameCore::Definition::Unit::GetCombat() const@plt>
    0x21bd2a1: mov    rdi,rbx
    0x21bd2a4: call   1e52790 <GameCore::Definition::Unit::GetRange() const@plt>
    0x21bd2a9: mov    DWORD PTR [rsp+0x3c],eax
    0x21bd2ad: mov    rdi,rbx
    0x21bd2b0: call   1f994f0 <GameCore::Definition::Unit::GetBaseMoves() const@plt>
    0x21bd2b5: mov    DWORD PTR [rsp+0x60],eax
    0x21bd2b9: mov    rdi,rbx
    0x21bd2bc: call   1e16630 <GameCore::Definition::Unit::GetAntiAirCombat() const@plt>
    0x21bd2c1: mov    DWORD PTR [rsp+0xcc],eax
    0x21bd2c8: test   eax,eax
    0x21bd2ca: setle  BYTE PTR [rsp+0x15]
    0x21bd2cf: test   ebp,ebp
    0x21bd2d1: sete   BYTE PTR [rsp+0xf]
    0x21bd2d6: mov    rdi,rbx
    0x21bd2d9: call   1f5fe00 <GameCore::Definition::Unit::GetDomainHash() const@plt>
    0x21bd2de: mov    edi,eax
    0x21bd2e0: call   1f7d110 <GameCore::Definition::Utility::NameToDomainType(int)@plt>
    0x21bd2e5: mov    DWORD PTR [rsp+0x5c],eax
    0x21bd2e9: lea    rbx,[rsp+0x108]
    0x21bd2f1: mov    rdi,rbx
    0x21bd2f4: call   1f47560 <GameCore::Combat::Results::Results()@plt>
    0x21bd2f9: mov    rdi,r13
    0x21bd2fc: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21bd301: mov    rdi,rax
    0x21bd304: mov    esi,r14d
    0x21bd307: call   1eb6ac0 <GameCore::Player::Units::Find(GameCore::UnitTypes) const@plt>
    0x21bd30c: xor    esi,esi
    0x21bd30e: mov    rdi,rbx
    0x21bd311: mov    rdx,rax
    0x21bd314: call   1ef2640 <GameCore::Combat::Results::SetUnit(GameCore::Combat::CombatMemberTypes, GameCore::Unit::Instance*)@plt>
    0x21bd319: lea    rdi,[rsp+0x10b0]
    0x21bd321: call   1f47560 <GameCore::Combat::Results::Results()@plt>
    0x21bd326: mov    rdi,r13
    0x21bd329: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21bd32e: mov    rdi,rax
    0x21bd331: mov    esi,r14d
    0x21bd334: call   1eb6ac0 <GameCore::Player::Units::Find(GameCore::UnitTypes) const@plt>
    0x21bd339: mov    esi,0x1
    0x21bd33e: lea    rdi,[rsp+0x10b0]
    0x21bd346: mov    rdx,rax
    0x21bd349: call   1ef2640 <GameCore::Combat::Results::SetUnit(GameCore::Combat::CombatMemberTypes, GameCore::Unit::Instance*)@plt>
    0x21bd34e: lea    rcx,[r14+0x1]
    0x21bd352: mov    eax,DWORD PTR [r12+0x28]
    0x21bd357: mov    QWORD PTR [rsp+0xd0],rcx
    0x21bd35f: cmp    rcx,rax
    0x21bd362: jae    21bdb00
    0x21bd368: mov    al,BYTE PTR [rsp+0xf]
    0x21bd36c: and    al,BYTE PTR [rsp+0x15]
    0x21bd370: mov    BYTE PTR [rsp+0xf],al
    0x21bd374: cmp    DWORD PTR [rsp+0x5c],0x1
    0x21bd379: setne  BYTE PTR [rsp+0x16]
    0x21bd37e: mov    eax,DWORD PTR [rsp+0x3c]
    0x21bd382: cvtsi2ss xmm0,eax
    0x21bd386: addss  xmm0,DWORD PTR [rip+0xc6ab3e]        # 2e27ecc <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x8c>
    0x21bd38e: movss  DWORD PTR [rsp+0xc8],xmm0
    0x21bd397: mov    eax,DWORD PTR [rsp+0x60]
    0x21bd39b: xorps  xmm0,xmm0
    0x21bd39e: cvtsi2ss xmm0,eax
    0x21bd3a2: movss  DWORD PTR [rsp+0xc4],xmm0
    0x21bd3ab: mov    rax,QWORD PTR [rsp+0xd0]
    0x21bd3b3: mov    esi,eax
    0x21bd3b5: mov    rdi,r15
    0x21bd3b8: mov    DWORD PTR [rsp+0x10],esi
    0x21bd3bc: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x21bd3c1: mov    r15,rax
    0x21bd3c4: mov    rdi,r15
    0x21bd3c7: call   1f5b350 <GameCore::Definition::Unit::GetCombat() const@plt>
    0x21bd3cc: mov    ebx,eax
    0x21bd3ce: mov    rdi,r15
    0x21bd3d1: call   1f3f160 <GameCore::Definition::Unit::GetRangedCombat() const@plt>
    0x21bd3d6: mov    ebp,eax
    0x21bd3d8: mov    rdi,r15
    0x21bd3db: call   1f2efb0 <GameCore::Definition::Unit::GetBombard() const@plt>
    0x21bd3e0: mov    rdi,r15
    0x21bd3e3: cmp    ebp,eax
    0x21bd3e5: jle    21bd3f0
    0x21bd3e7: call   1f3f160 <GameCore::Definition::Unit::GetRangedCombat() const@plt>
    0x21bd3ec: jmp    21bd3f5
    0x21bd3ee: xchg   ax,ax
    0x21bd3f0: call   1f2efb0 <GameCore::Definition::Unit::GetBombard() const@plt>
    0x21bd3f5: mov    rdi,r15
    0x21bd3f8: cmp    ebx,eax
    0x21bd3fa: jle    21bd410
    0x21bd3fc: call   1f5b350 <GameCore::Definition::Unit::GetCombat() const@plt>
    0x21bd401: jmp    21bd435
    0x21bd403: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21bd410: call   1f3f160 <GameCore::Definition::Unit::GetRangedCombat() const@plt>
    0x21bd415: mov    ebx,eax
    0x21bd417: mov    rdi,r15
    0x21bd41a: call   1f2efb0 <GameCore::Definition::Unit::GetBombard() const@plt>
    0x21bd41f: mov    rdi,r15
    0x21bd422: cmp    ebx,eax
    0x21bd424: jle    21bd430
    0x21bd426: call   1f3f160 <GameCore::Definition::Unit::GetRangedCombat() const@plt>
    0x21bd42b: jmp    21bd435
    0x21bd42d: nop    DWORD PTR [rax]
    0x21bd430: call   1f2efb0 <GameCore::Definition::Unit::GetBombard() const@plt>
    0x21bd435: mov    ebx,eax
    0x21bd437: mov    rdi,r15
    0x21bd43a: call   1f5b350 <GameCore::Definition::Unit::GetCombat() const@plt>
    0x21bd43f: mov    rdi,r15
    0x21bd442: call   1e52790 <GameCore::Definition::Unit::GetRange() const@plt>
    0x21bd447: mov    r14d,eax
    0x21bd44a: mov    rdi,r15
    0x21bd44d: call   1f994f0 <GameCore::Definition::Unit::GetBaseMoves() const@plt>
    0x21bd452: mov    r12d,eax
    0x21bd455: mov    rdi,r15
    0x21bd458: call   1e16630 <GameCore::Definition::Unit::GetAntiAirCombat() const@plt>
    0x21bd45d: mov    ebp,eax
    0x21bd45f: test   ebp,ebp
    0x21bd461: setle  r13b
    0x21bd465: test   ebx,ebx
    0x21bd467: sete   bl
    0x21bd46a: mov    rdi,r15
    0x21bd46d: call   1f5fe00 <GameCore::Definition::Unit::GetDomainHash() const@plt>
    0x21bd472: mov    edi,eax
    0x21bd474: call   1f7d110 <GameCore::Definition::Utility::NameToDomainType(int)@plt>
    0x21bd479: mov    DWORD PTR [rsp+0x64],eax
    0x21bd47d: and    bl,r13b
    0x21bd480: cmp    BYTE PTR [rsp+0xf],0x0
    0x21bd485: je     21bd4e0
    0x21bd487: mov    rax,QWORD PTR [rsp+0x18]
    0x21bd48c: mov    edi,DWORD PTR [rax+0x28]
    0x21bd48f: imul   edi,DWORD PTR [rsp+0x28]
    0x21bd494: add    edi,DWORD PTR [rsp+0x10]
    0x21bd498: shl    rdi,0x2
    0x21bd49c: add    rdi,QWORD PTR [rax+0x30]
    0x21bd4a0: test   bl,bl
    0x21bd4a2: je     21bd540
    0x21bd4a8: movss  xmm0,DWORD PTR [rip+0xc3d7bc]        # 2dfac6c <_fini+0xc98>
    0x21bd4b0: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x21bd4b5: mov    rcx,QWORD PTR [rsp+0x18]
    0x21bd4ba: mov    rax,QWORD PTR [rcx+0x30]
    0x21bd4be: mov    ecx,DWORD PTR [rcx+0x28]
    0x21bd4c1: imul   ecx,DWORD PTR [rsp+0x10]
    0x21bd4c6: add    ecx,DWORD PTR [rsp+0x28]
    0x21bd4ca: lea    rdi,[rax+rcx*4]
    0x21bd4ce: movss  xmm0,DWORD PTR [rip+0xc3d796]        # 2dfac6c <_fini+0xc98>
    0x21bd4d6: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x21bd4db: jmp    21bdad0
    0x21bd4e0: test   bl,bl
    0x21bd4e2: je     21bd580
    0x21bd4e8: mov    rcx,QWORD PTR [rsp+0x18]
    0x21bd4ed: mov    rax,QWORD PTR [rcx+0x30]
    0x21bd4f1: mov    ecx,DWORD PTR [rcx+0x28]
    0x21bd4f4: imul   ecx,DWORD PTR [rsp+0x28]
    0x21bd4f9: add    ecx,DWORD PTR [rsp+0x10]
    0x21bd4fd: lea    rdi,[rax+rcx*4]
    0x21bd501: movss  xmm0,DWORD PTR [rip+0xc75073]        # 2e3257c <typeinfo name for GameCore::Message::Slot<GameCore::AI::Planning::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Planning::Manager*, void (GameCore::AI::Planning::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x8c>
    0x21bd509: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x21bd50e: mov    rcx,QWORD PTR [rsp+0x18]
    0x21bd513: mov    rax,QWORD PTR [rcx+0x30]
    0x21bd517: mov    ecx,DWORD PTR [rcx+0x28]
    0x21bd51a: imul   ecx,DWORD PTR [rsp+0x10]
    0x21bd51f: add    ecx,DWORD PTR [rsp+0x28]
    0x21bd523: lea    rdi,[rax+rcx*4]
    0x21bd527: movss  xmm0,DWORD PTR [rip+0xc3d73d]        # 2dfac6c <_fini+0xc98>
    0x21bd52f: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x21bd534: jmp    21bdad0
    0x21bd539: nop    DWORD PTR [rax+0x0]
    0x21bd540: movss  xmm0,DWORD PTR [rip+0xc4063c]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x21bd548: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x21bd54d: mov    rcx,QWORD PTR [rsp+0x18]
    0x21bd552: mov    rax,QWORD PTR [rcx+0x30]
    0x21bd556: mov    ecx,DWORD PTR [rcx+0x28]
    0x21bd559: imul   ecx,DWORD PTR [rsp+0x10]
    0x21bd55e: add    ecx,DWORD PTR [rsp+0x28]
    0x21bd562: lea    rdi,[rax+rcx*4]
    0x21bd566: movss  xmm0,DWORD PTR [rip+0xc7500e]        # 2e3257c <typeinfo name for GameCore::Message::Slot<GameCore::AI::Planning::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Planning::Manager*, void (GameCore::AI::Planning::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x8c>
    0x21bd56e: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x21bd573: jmp    21bdad0
    0x21bd578: nop    DWORD PTR [rax+rax*1+0x0]
    0x21bd580: mov    rdi,QWORD PTR [rsp+0x40]
    0x21bd585: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21bd58a: mov    rdi,rax
    0x21bd58d: mov    esi,DWORD PTR [rsp+0x10]
    0x21bd591: call   1eb6ac0 <GameCore::Player::Units::Find(GameCore::UnitTypes) const@plt>
    0x21bd596: mov    esi,0x1
    0x21bd59b: lea    rdi,[rsp+0x108]
    0x21bd5a3: mov    rdx,rax
    0x21bd5a6: call   1ef2640 <GameCore::Combat::Results::SetUnit(GameCore::Combat::CombatMemberTypes, GameCore::Unit::Instance*)@plt>
    0x21bd5ab: mov    rdi,QWORD PTR [rsp+0x40]
    0x21bd5b0: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21bd5b5: mov    rdi,rax
    0x21bd5b8: mov    esi,DWORD PTR [rsp+0x10]
    0x21bd5bc: call   1eb6ac0 <GameCore::Player::Units::Find(GameCore::UnitTypes) const@plt>
    0x21bd5c1: xor    esi,esi
    0x21bd5c3: lea    rdi,[rsp+0x10b0]
    0x21bd5cb: mov    rdx,rax
    0x21bd5ce: call   1ef2640 <GameCore::Combat::Results::SetUnit(GameCore::Combat::CombatMemberTypes, GameCore::Unit::Instance*)@plt>
    0x21bd5d3: lea    rdi,[rsp+0x108]
    0x21bd5db: call   1ea7a40 <GameCore::Combat::Manager::SetCombatTypeFromMembers(GameCore::Combat::Results*)@plt>
    0x21bd5e0: mov    esi,0x1
    0x21bd5e5: mov    edx,0x1
    0x21bd5ea: lea    rdi,[rsp+0x108]
    0x21bd5f2: call   1f58060 <GameCore::Combat::Manager::GenerateCombatResults(GameCore::Combat::Results*, bool, bool)@plt>
    0x21bd5f7: lea    rdi,[rsp+0x10b0]
    0x21bd5ff: call   1ea7a40 <GameCore::Combat::Manager::SetCombatTypeFromMembers(GameCore::Combat::Results*)@plt>
    0x21bd604: mov    esi,0x1
    0x21bd609: mov    edx,0x1
    0x21bd60e: lea    rdi,[rsp+0x10b0]
    0x21bd616: call   1f58060 <GameCore::Combat::Manager::GenerateCombatResults(GameCore::Combat::Results*, bool, bool)@plt>
    0x21bd61b: mov    esi,0x1
    0x21bd620: lea    rdi,[rsp+0x10b0]
    0x21bd628: call   1f16c50 <GameCore::Combat::Results::GetDamageTo(GameCore::Combat::CombatMemberTypes) const@plt>
    0x21bd62d: lea    rdi,[rsp+0x70]
    0x21bd632: mov    esi,eax
    0x21bd634: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bd639: xor    esi,esi
    0x21bd63b: lea    rbx,[rsp+0x108]
    0x21bd643: mov    rdi,rbx
    0x21bd646: call   1f16c50 <GameCore::Combat::Results::GetDamageTo(GameCore::Combat::CombatMemberTypes) const@plt>
    0x21bd64b: lea    rdi,[rsp+0xb8]
    0x21bd653: mov    esi,eax
    0x21bd655: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bd65a: mov    esi,0x1
    0x21bd65f: mov    rdi,rbx
    0x21bd662: call   1f16c50 <GameCore::Combat::Results::GetDamageTo(GameCore::Combat::CombatMemberTypes) const@plt>
    0x21bd667: lea    rdi,[rsp+0xb0]
    0x21bd66f: mov    esi,eax
    0x21bd671: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bd676: xor    esi,esi
    0x21bd678: lea    rdi,[rsp+0x10b0]
    0x21bd680: call   1f16c50 <GameCore::Combat::Results::GetDamageTo(GameCore::Combat::CombatMemberTypes) const@plt>
    0x21bd685: lea    rdi,[rsp+0xa8]
    0x21bd68d: mov    esi,eax
    0x21bd68f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bd694: cmp    DWORD PTR [rsp+0x64],0x1
    0x21bd699: sete   al
    0x21bd69c: test   ebp,ebp
    0x21bd69e: setg   cl
    0x21bd6a1: cmp    DWORD PTR [rsp+0x5c],0x1
    0x21bd6a6: sete   bl
    0x21bd6a9: cmp    DWORD PTR [rsp+0xcc],0x0
    0x21bd6b1: setg   dl
    0x21bd6b4: xor    dl,cl
    0x21bd6b6: xor    bl,al
    0x21bd6b8: and    bl,dl
    0x21bd6ba: mov    DWORD PTR [rsp+0x58],0x0
    0x21bd6c2: mov    eax,0x0
    0x21bd6c7: cmp    DWORD PTR [rsp+0x3c],r12d
    0x21bd6cc: mov    ecx,r14d
    0x21bd6cf: jl     21bd703
    0x21bd6d1: mov    eax,0x0
    0x21bd6d6: cmp    DWORD PTR [rsp+0x3c],ecx
    0x21bd6da: jle    21bd703
    0x21bd6dc: mov    eax,0x0
    0x21bd6e1: test   bl,bl
    0x21bd6e3: jne    21bd703
    0x21bd6e5: cvtsi2ss xmm1,r12d
    0x21bd6ea: movss  xmm0,DWORD PTR [rsp+0xc8]
    0x21bd6f3: divss  xmm0,xmm1
    0x21bd6f7: call   1e1c460 <ceilf@plt>
    0x21bd6fc: mov    ecx,r14d
    0x21bd6ff: cvttss2si eax,xmm0
    0x21bd703: mov    DWORD PTR [rsp+0xc0],eax
    0x21bd70a: test   eax,eax
    0x21bd70c: setne  al
    0x21bd70f: cmp    ecx,DWORD PTR [rsp+0x60]
    0x21bd713: jl     21bd748
    0x21bd715: or     bl,al
    0x21bd717: lea    rbx,[rsp+0xa0]
    0x21bd71f: jne    21bd750
    0x21bd721: xorps  xmm0,xmm0
    0x21bd724: cvtsi2ss xmm0,ecx
    0x21bd728: addss  xmm0,DWORD PTR [rip+0xc6a79c]        # 2e27ecc <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x8c>
    0x21bd730: divss  xmm0,DWORD PTR [rsp+0xc4]
    0x21bd739: call   1e1c460 <ceilf@plt>
    0x21bd73e: cvttss2si eax,xmm0
    0x21bd742: mov    DWORD PTR [rsp+0x58],eax
    0x21bd746: jmp    21bd750
    0x21bd748: lea    rbx,[rsp+0xa0]
    0x21bd750: mov    rdi,rbx
    0x21bd753: lea    rsi,[rsp+0xb0]
    0x21bd75b: lea    rdx,[rsp+0xa8]
    0x21bd763: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x21bd768: mov    esi,0x1
    0x21bd76d: lea    r12,[rsp+0x20]
    0x21bd772: mov    rdi,r12
    0x21bd775: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bd77a: mov    rdi,rbx
    0x21bd77d: mov    rsi,r12
    0x21bd780: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21bd785: test   al,al
    0x21bd787: je     21bd796
    0x21bd789: mov    esi,0x1
    0x21bd78e: mov    rdi,rbx
    0x21bd791: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x21bd796: lea    rdi,[rsp+0x20]
    0x21bd79b: lea    rsi,[rsp+0x70]
    0x21bd7a0: lea    rdx,[rsp+0xb8]
    0x21bd7a8: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x21bd7ad: lea    r14,[rsp+0x100]
    0x21bd7b5: mov    esi,0x1
    0x21bd7ba: mov    rdi,r14
    0x21bd7bd: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bd7c2: lea    rdi,[rsp+0x20]
    0x21bd7c7: mov    rsi,r14
    0x21bd7ca: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21bd7cf: test   al,al
    0x21bd7d1: je     21bd7e2
    0x21bd7d3: mov    esi,0x1
    0x21bd7d8: lea    rdi,[rsp+0x20]
    0x21bd7dd: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x21bd7e2: lea    rdi,[rsp+0x98]
    0x21bd7ea: mov    esi,DWORD PTR [rsp+0x58]
    0x21bd7ee: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bd7f3: mov    esi,0x64
    0x21bd7f8: lea    rdi,[rsp+0x90]
    0x21bd800: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bd805: lea    rdi,[rsp+0x50]
    0x21bd80a: lea    rsi,[rsp+0x90]
    0x21bd812: mov    rdx,rbx
    0x21bd815: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x21bd81a: mov    rdi,r14
    0x21bd81d: lea    rsi,[rsp+0x98]
    0x21bd825: lea    rdx,[rsp+0x50]
    0x21bd82a: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x21bd82f: lea    rdi,[rsp+0x88]
    0x21bd837: mov    esi,DWORD PTR [rsp+0xc0]
    0x21bd83e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bd843: mov    esi,0x64
    0x21bd848: lea    rbp,[rsp+0xf8]
    0x21bd850: mov    rdi,rbp
    0x21bd853: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bd858: lea    rdx,[rsp+0x20]
    0x21bd85d: lea    rbx,[rsp+0x50]
    0x21bd862: lea    r12,[rsp+0x38]
    0x21bd867: mov    rdi,r12
    0x21bd86a: mov    rsi,rbp
    0x21bd86d: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x21bd872: mov    rdi,rbx
    0x21bd875: lea    rsi,[rsp+0x88]
    0x21bd87d: mov    rdx,r12
    0x21bd880: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x21bd885: xor    esi,esi
    0x21bd887: mov    rdi,r12
    0x21bd88a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bd88f: mov    rbp,r12
    0x21bd892: mov    rdi,rbx
    0x21bd895: mov    rsi,rbp
    0x21bd898: call   1f09140 <FixedPointT<8u>::operator<=(FixedPointT<8u> const&) const@plt>
    0x21bd89d: test   al,al
    0x21bd89f: je     21bd8ae
    0x21bd8a1: mov    esi,0x1
    0x21bd8a6: mov    rdi,rbx
    0x21bd8a9: call   1ed8ed0 <FixedPointT<8u>::SetRaw(int)@plt>
    0x21bd8ae: xor    esi,esi
    0x21bd8b0: mov    rdi,rbp
    0x21bd8b3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bd8b8: lea    r12,[rsp+0xf0]
    0x21bd8c0: mov    rdi,r14
    0x21bd8c3: mov    rsi,rbp
    0x21bd8c6: call   1f09140 <FixedPointT<8u>::operator<=(FixedPointT<8u> const&) const@plt>
    0x21bd8cb: test   al,al
    0x21bd8cd: je     21bd8dc
    0x21bd8cf: mov    esi,0x1
    0x21bd8d4: mov    rdi,r14
    0x21bd8d7: call   1ed8ed0 <FixedPointT<8u>::SetRaw(int)@plt>
    0x21bd8dc: mov    rdi,rbp
    0x21bd8df: mov    rsi,r14
    0x21bd8e2: mov    rdx,rbx
    0x21bd8e5: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x21bd8ea: mov    rdi,r12
    0x21bd8ed: mov    rsi,rbx
    0x21bd8f0: mov    rdx,r14
    0x21bd8f3: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x21bd8f8: cmp    DWORD PTR [rsp+0x64],0x1
    0x21bd8fd: setne  al
    0x21bd900: or     al,BYTE PTR [rsp+0x15]
    0x21bd904: je     21bd9d0
    0x21bd90a: or     r13b,BYTE PTR [rsp+0x16]
    0x21bd90f: jne    21bda8e
    0x21bd915: lea    rbx,[rsp+0xd8]
    0x21bd91d: mov    rdi,rbx
    0x21bd920: movss  xmm0,DWORD PTR [rip+0xc45fa0]        # 2e038c8 <typeinfo name for GameCore::AI::CultureAi_GreatWorks::Execute(unsigned int)::$_5+0x38>
    0x21bd928: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21bd92d: mov    rdi,r15
    0x21bd930: call   1e16630 <GameCore::Definition::Unit::GetAntiAirCombat() const@plt>
    0x21bd935: lea    r13,[rsp+0x80]
    0x21bd93d: mov    rdi,r13
    0x21bd940: mov    esi,eax
    0x21bd942: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bd947: lea    rbp,[rsp+0x48]
    0x21bd94c: mov    rdi,rbp
    0x21bd94f: mov    rsi,rbx
    0x21bd952: mov    rdx,r13
    0x21bd955: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21bd95a: mov    rdi,rbp
    0x21bd95d: mov    rsi,r12
    0x21bd960: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21bd965: test   al,al
    0x21bd967: mov    rsi,r12
    0x21bd96a: cmovne rsi,rbp
    0x21bd96e: mov    rdi,r12
    0x21bd971: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x21bd976: lea    rdi,[rsp+0x78]
    0x21bd97b: movss  xmm0,DWORD PTR [rip+0xc45f45]        # 2e038c8 <typeinfo name for GameCore::AI::CultureAi_GreatWorks::Execute(unsigned int)::$_5+0x38>
    0x21bd983: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21bd988: mov    rdi,r15
    0x21bd98b: call   1e16630 <GameCore::Definition::Unit::GetAntiAirCombat() const@plt>
    0x21bd990: mov    rdi,r13
    0x21bd993: mov    esi,eax
    0x21bd995: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bd99a: lea    rbx,[rsp+0x48]
    0x21bd99f: mov    rdi,rbx
    0x21bd9a2: lea    rsi,[rsp+0x78]
    0x21bd9a7: mov    rdx,r13
    0x21bd9aa: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21bd9af: lea    rbp,[rsp+0x38]
    0x21bd9b4: mov    rdi,rbp
    0x21bd9b7: mov    rsi,rbx
    0x21bd9ba: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21bd9bf: test   al,al
    0x21bd9c1: mov    rsi,rbp
    0x21bd9c4: cmovne rsi,rbx
    0x21bd9c8: mov    rdi,rbp
    0x21bd9cb: jmp    21bda89
    0x21bd9d0: lea    r15,[rsp+0xe8]
    0x21bd9d8: mov    rdi,r15
    0x21bd9db: movss  xmm0,DWORD PTR [rip+0xc45ee5]        # 2e038c8 <typeinfo name for GameCore::AI::CultureAi_GreatWorks::Execute(unsigned int)::$_5+0x38>
    0x21bd9e3: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21bd9e8: mov    rdi,QWORD PTR [rsp+0x68]
    0x21bd9ed: call   1e16630 <GameCore::Definition::Unit::GetAntiAirCombat() const@plt>
    0x21bd9f2: lea    r13,[rsp+0x80]
    0x21bd9fa: mov    rdi,r13
    0x21bd9fd: mov    esi,eax
    0x21bd9ff: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bda04: lea    rbp,[rsp+0x48]
    0x21bda09: mov    rdi,rbp
    0x21bda0c: mov    rsi,r15
    0x21bda0f: mov    rdx,r13
    0x21bda12: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21bda17: mov    rdi,rbp
    0x21bda1a: lea    rbx,[rsp+0x38]
    0x21bda1f: mov    rsi,rbx
    0x21bda22: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21bda27: test   al,al
    0x21bda29: mov    rsi,rbx
    0x21bda2c: cmovne rsi,rbp
    0x21bda30: mov    rdi,rbx
    0x21bda33: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x21bda38: lea    rbx,[rsp+0xe0]
    0x21bda40: mov    rdi,rbx
    0x21bda43: movss  xmm0,DWORD PTR [rip+0xc45e7d]        # 2e038c8 <typeinfo name for GameCore::AI::CultureAi_GreatWorks::Execute(unsigned int)::$_5+0x38>
    0x21bda4b: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21bda50: mov    rdi,QWORD PTR [rsp+0x68]
    0x21bda55: call   1e16630 <GameCore::Definition::Unit::GetAntiAirCombat() const@plt>
    0x21bda5a: mov    rdi,r13
    0x21bda5d: mov    esi,eax
    0x21bda5f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bda64: mov    rdi,rbp
    0x21bda67: mov    rsi,rbx
    0x21bda6a: mov    rdx,r13
    0x21bda6d: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x21bda72: mov    rdi,r12
    0x21bda75: mov    rsi,rbp
    0x21bda78: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21bda7d: test   al,al
    0x21bda7f: mov    rsi,r12
    0x21bda82: cmovne rsi,rbp
    0x21bda86: mov    rdi,r12
    0x21bda89: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21bda8e: mov    rbp,QWORD PTR [rsp+0x18]
    0x21bda93: mov    rax,QWORD PTR [rbp+0x30]
    0x21bda97: mov    ecx,DWORD PTR [rbp+0x28]
    0x21bda9a: mov    r15,QWORD PTR [rsp+0x28]
    0x21bda9f: imul   ecx,r15d
    0x21bdaa3: mov    ebx,DWORD PTR [rsp+0x10]
    0x21bdaa7: add    ecx,ebx
    0x21bdaa9: lea    rdi,[rax+rcx*4]
    0x21bdaad: mov    rsi,r12
    0x21bdab0: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21bdab5: mov    rax,QWORD PTR [rbp+0x30]
    0x21bdab9: mov    ecx,DWORD PTR [rbp+0x28]
    0x21bdabc: imul   ecx,ebx
    0x21bdabf: add    ecx,r15d
    0x21bdac2: lea    rdi,[rax+rcx*4]
    0x21bdac6: lea    rsi,[rsp+0x38]
    0x21bdacb: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21bdad0: mov    esi,DWORD PTR [rsp+0x10]
    0x21bdad4: add    esi,0x1
    0x21bdad7: mov    r12,QWORD PTR [rsp+0x18]
    0x21bdadc: cmp    esi,DWORD PTR [r12+0x28]
    0x21bdae1: mov    r13,QWORD PTR [rsp+0x40]
    0x21bdae6: mov    r15,QWORD PTR [rsp+0x30]
    0x21bdaeb: jb     21bd3b5
    0x21bdaf1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21bdb00: lea    rdi,[rsp+0x10b0]
    0x21bdb08: call   1f904e0 <GameCore::Combat::Results::~Results()@plt>
    0x21bdb0d: lea    rdi,[rsp+0x108]
    0x21bdb15: call   1f904e0 <GameCore::Combat::Results::~Results()@plt>
    0x21bdb1a: mov    eax,DWORD PTR [r12+0x28]
    0x21bdb1f: mov    rcx,QWORD PTR [rsp+0xd0]
    0x21bdb27: mov    r14,rcx
    0x21bdb2a: cmp    rcx,rax
    0x21bdb2d: jb     21bd18a
    0x21bdb33: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21bdb38: mov    rcx,QWORD PTR [rax]
    0x21bdb3b: mov    esi,0x7dc77f75
    0x21bdb40: mov    rdi,rax
    0x21bdb43: call   QWORD PTR [rcx+0x48]
    0x21bdb46: mov    r14,rax
    0x21bdb49: test   r14,r14
    0x21bdb4c: je     21bdce0
    0x21bdb52: mov    rax,QWORD PTR [r14]
    0x21bdb55: mov    rdi,r14
    0x21bdb58: call   QWORD PTR [rax+0x38]
    0x21bdb5b: test   al,al
    0x21bdb5d: je     21bdce0
    0x21bdb63: lea    rsi,[rip+0xc3f1e8]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x21bdb6a: lea    rdi,[rsp+0x108]
    0x21bdb72: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21bdb77: mov    rdi,r15
    0x21bdb7a: call   1f2fb40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin() const@plt>
    0x21bdb7f: mov    rbx,rax
    0x21bdb82: mov    rdi,r15
    0x21bdb85: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x21bdb8a: cmp    rbx,rax
    0x21bdb8d: je     21bdbd1
    0x21bdb8f: lea    r15,[rip+0xc465b7]        # 2e0414d <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x5ad>
    0x21bdb96: lea    rbp,[rsp+0x108]
    0x21bdb9e: xchg   ax,ax
    0x21bdba0: mov    rdi,rbp
    0x21bdba3: mov    rsi,r15
    0x21bdba6: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x21bdbab: mov    rdi,QWORD PTR [rbx]
    0x21bdbae: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x21bdbb3: mov    rdi,rbp
    0x21bdbb6: mov    rsi,rax
    0x21bdbb9: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x21bdbbe: add    rbx,0x8
    0x21bdbc2: mov    rdi,QWORD PTR [rsp+0x30]
    0x21bdbc7: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x21bdbcc: cmp    rbx,rax
    0x21bdbcf: jne    21bdba0
    0x21bdbd1: mov    rax,QWORD PTR [r14]
    0x21bdbd4: mov    rbx,QWORD PTR [rax+0x10]
    0x21bdbd8: lea    rdi,[rsp+0x108]
    0x21bdbe0: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21bdbe5: mov    rcx,rax
    0x21bdbe8: xor    eax,eax
    0x21bdbea: mov    rdi,r14
    0x21bdbed: mov    rsi,rcx
    0x21bdbf0: call   rbx
    0x21bdbf2: lea    r15,[rsp+0x10b0]
    0x21bdbfa: lea    r13,[rsp+0x70]
    0x21bdbff: lea    r12,[rip+0xc6a5dc]        # 2e281e2 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x3a2>
    0x21bdc06: xor    ebp,ebp
    0x21bdc08: jmp    21bdc1d
    0x21bdc0a: mov    rdi,r13
    0x21bdc0d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21bdc12: mov    rdi,r15
    0x21bdc15: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21bdc1a: add    ebp,0x1
    0x21bdc1d: mov    rdi,QWORD PTR [rsp+0x30]
    0x21bdc22: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x21bdc27: cmp    ebp,eax
    0x21bdc29: jae    21bdcce
    0x21bdc2f: mov    rdi,QWORD PTR [rsp+0x30]
    0x21bdc34: mov    esi,ebp
    0x21bdc36: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x21bdc3b: mov    rdi,rax
    0x21bdc3e: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x21bdc43: mov    rdi,r15
    0x21bdc46: mov    rsi,rax
    0x21bdc49: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21bdc4e: mov    rdi,r13
    0x21bdc51: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x21bdc56: mov    rcx,QWORD PTR [rsp+0x18]
    0x21bdc5b: mov    eax,DWORD PTR [rcx+0x28]
    0x21bdc5e: test   eax,eax
    0x21bdc60: je     21bdcad
    0x21bdc62: xor    ebx,ebx
    0x21bdc64: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21bdc70: mov    rcx,QWORD PTR [rcx+0x30]
    0x21bdc74: imul   eax,ebp
    0x21bdc77: add    eax,ebx
    0x21bdc79: lea    rdi,[rcx+rax*4]
    0x21bdc7d: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x21bdc82: cvtss2sd xmm0,xmm0
    0x21bdc86: mov    al,0x1
    0x21bdc88: mov    rdi,r13
    0x21bdc8b: mov    rsi,r12
    0x21bdc8e: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x21bdc93: mov    rdi,r15
    0x21bdc96: mov    rsi,r13
    0x21bdc99: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21bdc9e: add    ebx,0x1
    0x21bdca1: mov    rcx,QWORD PTR [rsp+0x18]
    0x21bdca6: mov    eax,DWORD PTR [rcx+0x28]
    0x21bdca9: cmp    ebx,eax
    0x21bdcab: jb     21bdc70
    0x21bdcad: mov    rax,QWORD PTR [r14]
    0x21bdcb0: mov    rbx,QWORD PTR [rax+0x10]
    0x21bdcb4: mov    rdi,r15
    0x21bdcb7: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21bdcbc: mov    rcx,rax
    0x21bdcbf: xor    eax,eax
    0x21bdcc1: mov    rdi,r14
    0x21bdcc4: mov    rsi,rcx
    0x21bdcc7: call   rbx
    0x21bdcc9: jmp    21bdc0a
    0x21bdcce: lea    rdi,[rsp+0x108]
    0x21bdcd6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21bdcdb: mov    r13,QWORD PTR [rsp+0x40]
    0x21bdce0: mov    rdi,r13
    0x21bdce3: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x21bdce8: mov    r15,rax
    0x21bdceb: mov    rdi,r15
    0x21bdcee: call   1f84760 <GameCore::Player::Units::Begin()@plt>
    0x21bdcf3: mov    QWORD PTR [rsp+0x108],rax
    0x21bdcfb: mov    rdi,r15
    0x21bdcfe: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x21bdd03: mov    QWORD PTR [rsp+0x10b0],rax
    0x21bdd0b: lea    rdi,[rsp+0x108]
    0x21bdd13: lea    rsi,[rsp+0x10b0]
    0x21bdd1b: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x21bdd20: test   al,al
    0x21bdd22: je     21bdd85
    0x21bdd24: lea    rbp,[rsp+0x108]
    0x21bdd2c: lea    r14,[rsp+0x10b0]
    0x21bdd34: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21bdd40: mov    rdi,r13
    0x21bdd43: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x21bdd48: mov    rbx,rax
    0x21bdd4b: mov    rdi,rbp
    0x21bdd4e: call   1e522b0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x21bdd53: mov    rdi,rbx
    0x21bdd56: mov    rsi,rax
    0x21bdd59: call   1e41660 <GameCore::Player::Units::Destroy(GameCore::Unit::Instance*)@plt>
    0x21bdd5e: mov    rdi,rbp
    0x21bdd61: call   1e055c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x21bdd66: mov    rdi,r15
    0x21bdd69: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x21bdd6e: mov    QWORD PTR [rsp+0x10b0],rax
    0x21bdd76: mov    rdi,rbp
    0x21bdd79: mov    rsi,r14
    0x21bdd7c: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x21bdd81: test   al,al
    0x21bdd83: jne    21bdd40
    0x21bdd85: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21bdd8a: mov    rdi,rax
    0x21bdd8d: call   1e2d7b0 <GameCore::Player::Manager::ReleaseScratchPlayer()@plt>
    0x21bdd92: movzx  edi,BYTE PTR [rsp+0x17]
    0x21bdd97: call   1f3f900 <GameCore::Reporting::Event::Enable(bool)@plt>
    0x21bdd9c: add    rsp,0x2058
    0x21bdda3: pop    rbx
    0x21bdda4: pop    r12
    0x21bdda6: pop    r13
    0x21bdda8: pop    r14
    0x21bddaa: pop    r15
    0x21bddac: pop    rbp
    0x21bddad: ret
    0x21bddae: jmp    21bde0c
    0x21bddb0: jmp    21bde2b
    0x21bddb2: jmp    21bde2b
    0x21bddb4: jmp    21bde2b
    0x21bddb6: jmp    21bde2b
    0x21bddb8: jmp    21bde2b
    0x21bddba: jmp    21bde2b
    0x21bddbc: mov    rbx,rax
    0x21bddbf: jmp    21bddfd
    0x21bddc1: jmp    21bddf0
    0x21bddc3: jmp    21bde0c
    0x21bddc5: jmp    21bde2b
    0x21bddc7: jmp    21bde2b
    0x21bddc9: jmp    21bde2b
    0x21bddcb: jmp    21bde2b
    0x21bddcd: jmp    21bde2b
    0x21bddcf: jmp    21bde2b
    0x21bddd1: jmp    21bde2b
    0x21bddd3: jmp    21bde0c
    0x21bddd5: jmp    21bde2b
    0x21bddd7: jmp    21bde2b
    0x21bddd9: jmp    21bde2b
    0x21bdddb: jmp    21bde2b
    0x21bdddd: jmp    21bde2b
    0x21bdddf: jmp    21bde2b
    0x21bdde1: jmp    21bde2b
    0x21bdde3: jmp    21bde2b
    0x21bdde5: jmp    21bde2b
    0x21bdde7: jmp    21bde2b
    0x21bdde9: jmp    21bde2b
    0x21bddeb: mov    rbx,rax
    0x21bddee: jmp    21bde3b
    0x21bddf0: mov    rbx,rax
    0x21bddf3: lea    rdi,[rsp+0x70]
    0x21bddf8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21bddfd: lea    rdi,[rsp+0x10b0]
    0x21bde05: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21bde0a: jmp    21bde0f
    0x21bde0c: mov    rbx,rax
    0x21bde0f: lea    rdi,[rsp+0x108]
    0x21bde17: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21bde1c: mov    rdi,rbx
    0x21bde1f: call   1f76d40 <_Unwind_Resume@plt>
    0x21bde24: jmp    21bde2b
    0x21bde26: mov    rbx,rax
    0x21bde29: jmp    21bde3b
    0x21bde2b: mov    rbx,rax
    0x21bde2e: lea    rdi,[rsp+0x10b0]
    0x21bde36: call   1f904e0 <GameCore::Combat::Results::~Results()@plt>
    0x21bde3b: lea    rdi,[rsp+0x108]
    0x21bde43: call   1f904e0 <GameCore::Combat::Results::~Results()@plt>
    0x21bde48: mov    rdi,rbx
    0x21bde4b: call   1f76d40 <_Unwind_Resume@plt>
    */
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
            } else if (!Simulation::matchup(*scratch, attack, counter, other, forward, reverse)) {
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
