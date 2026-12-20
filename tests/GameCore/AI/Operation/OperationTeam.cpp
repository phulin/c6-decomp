#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/AI/Operation/OperationTeam.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Game/Instance.hpp"

// XP2 test 0x215cd50 OperationTeam::toString
// XP2 test 0x2160330 OperationTeam::LogStatus

#include "GameCore/AI/BehaviorTree/MakeFormationNode.hpp"
#include "GameCore/AI/BehaviorTree/OpRecruitEvaluator.hpp"
#include "GameCore/Unit/Promotions.hpp"
#include "String/Basic.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/BehaviorTree/OperationChangeTarget.hpp"
#include "GameCore/AI/BehaviorTree/OperationIsReadyNode.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Definition/TargetType.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Definition/UnitAiInfo.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitAbilityModifier.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "ConstructionFixture.hpp"
#include "BehaviorTreeGame.hpp"
#include "AssaultRules.hpp"
#include "GameCore/AI/BehaviorTree/RecruitUnitsNode.hpp"
#include "GameCore/AI/Control/UnitRequestContract.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/Definition/District_XP2.hpp"
#include <source_location>

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

namespace {
using Q8 = FixedPointT<8>;
using namespace GameCore::AI;
using namespace GameCore::AI::Operation;
using GameCore::PlayerTypes;
using GameCore::UnitTypes;
constexpr PlayerTypes noEnemy{-1};

void check(bool ok, std::source_location at = std::source_location::current()) {
    if (!ok) throw std::runtime_error("operation team check failed at " + std::to_string(at.line()));
}

struct Definitions {
    Simulation::Test::DefinitionContext context;
    unsigned melee, ranged, priority;
    Definitions() {
        using namespace GameCore::Definition;
        auto& repo = *(context.context.m_pkDefinitions = std::make_unique<Repository>());
        auto& types = const_cast<UnitAiTypeCollection&>(repo.GetUnitAiTypeDefinitions());
        auto& infos = const_cast<UnitAiInfoCollection&>(repo.GetUnitAiInfoDefinitions());
        auto& units = const_cast<UnitCollection&>(repo.GetUnitDefinitions());
        auto tag = [&](const char* name, bool preferred) {
            auto type = std::make_unique<UnitAiType>();
            type->SetCollectionIndex(types.size());
            type->SetAiType(name);
            type->SetIsPriority(preferred);
            auto info = std::make_unique<UnitAiInfo>();
            info->SetAiType(name);
            info->SetUnitAiTypeReference(type.get());
            const unsigned hash = type->GetAiTypeHash();
            types.push_back(std::move(type));
            infos.push_back(std::move(info));
            return hash;
        };
        melee = tag("UNITAI_COMBAT", false);
        ranged = tag("UNITAI_RANGED", false);
        priority = tag("UNITAI_SIEGE", true);
        auto unit = [&](const char* name, std::initializer_list<unsigned> tags) {
            auto row = std::make_unique<Unit>();
            row->SetUnitType(name);
            if (units.size() == 2) row->SetBombard(23);
            row->SetCollectionIndex(units.size());
            UnitAiInfoReferenceCollection refs;
            for (auto index : tags) refs.push_back(infos.At(index));
            row->SetAiInfoCollection(std::move(refs));
            units.push_back(std::move(row));
        };
        unit("UNIT_WARRIOR", {0});
        unit("UNIT_ARCHER", {1});
        unit("UNIT_CATAPULT", {1, 2});
        infos.push_back(std::make_unique<UnitAiInfo>());
        unit("UNIT_PARTIALLY_RESOLVED", {99, 3, 1});
    }
};

void ScratchMatchups(GameCore::Definition::UnitCollection& units, GameCore::Game::Instance& game) {
    using GameCore::Definition::Unit;
    const auto seed = game.gameplay.GetSeed();
    const auto calls = game.gameplay.GetCallCount();
    auto original = std::move(units);
    units = {};
    auto add = [&](const char* name, const char* domain, int strength) -> Unit& {
        auto row = std::make_unique<Unit>();
        row->SetCollectionIndex(units.size());
        row->SetUnitType(name);
        row->SetDomain(domain);
        row->SetBaseMoves(2);
        row->SetCombat(strength);
        auto& result = *row;
        units.push_back(std::move(row));
        return result;
    };
    auto& plane = add("UNIT_PLANE", "DOMAIN_AIR", 20);
    plane.SetRange(6);
    plane.SetRangedCombat(20);
    auto& ship = add("UNIT_SHIP", "DOMAIN_SEA", 20);
    ship.SetAntiAirCombat(20);
    auto& fighter = add("UNIT_FIGHTER", "DOMAIN_AIR", 20);
    fighter.SetPromotionClass("PROMOTION_CLASS_AIR_FIGHTER");
    fighter.SetRange(1);
    auto& gun = add("UNIT_GUN", "DOMAIN_IMMOBILE", 0);
    gun.SetBaseMoves(0);
    gun.SetAntiAirCombat(20);
    gun.SetFormationClass("FORMATION_CLASS_SUPPORT");
    auto& bow = add("UNIT_BOW", "DOMAIN_HOVER", 0);
    bow.SetRangedCombat(20);
    auto& siege = add("UNIT_SIEGE", "DOMAIN_LAND", 0);
    siege.SetBombard(20);
    auto& priest = add("UNIT_PRIEST", "DOMAIN_LAND", 20);
    priest.SetReligiousStrength(20);
    auto& monk = add("UNIT_MONK", "DOMAIN_LAND", 20);
    monk.SetReligiousStrength(15);
    UnitEfficiencyManager matrix;
    matrix.Initialize();
    auto score = [&](const Unit& a, const Unit& b) {
        const auto i = UnitTypes(a.GetCollectionIndex()), j = UnitTypes(b.GetCollectionIndex());
        check(matrix.hasEfficiency(i, j));
        return matrix.GetEfficiency(i, j).raw;
    };
    // Each exchange deals 30 both ways. Both row orders skip range delay
    // and shift 20 * trunc(0.05 * 256) raw points independently.
    check(score(plane, ship) == 16 && score(ship, plane) == 496);
    check(score(ship, fighter) == 496 && score(fighter, ship) == 16);
    check(score(bow, siege) == 256 && score(siege, bow) == 256);
    check(score(priest, monk) == 369 && score(monk, priest) == 177);
    // Zero strength against the plane deals one, while the return hit
    // inflicts 65. The air strike trades 30 for 30 against the gun.
    check(score(plane, gun) == 545 && score(gun, plane) == 166);
    plane.SetRange(1);
    namespace events = GameCore::Reporting::Event;
    const bool previous = events::Enable(false);
    matrix.Execute(2);
    check(!events::IsEnabled());
    events::Enable(true);
    matrix.Execute(2);
    check(events::IsEnabled());
    events::Enable(previous);
    check(score(plane, fighter) == 127 && score(fighter, plane) == 512);
    // If both air units have anti-air, only the first branch executes.
    plane.SetAntiAirCombat(20);
    fighter.SetAntiAirCombat(20);
    matrix.Execute(0);
    check(score(plane, fighter) == 496 && score(fighter, plane) == 16);
    plane.SetAntiAirCombat(0);
    fighter.SetAntiAirCombat(0);
    fighter.SetPromotionClass(nullptr);
    ship.SetCombat(22);
    ship.SetAntiAirCombat(22);
    plane.SetCombat(22);
    plane.SetRangedCombat(22);
    matrix.Execute(0);
    check(score(plane, ship) == 0 && score(ship, plane) == 512);
    // Hash lookup resolves the last duplicate, leaving no slot for the first.
    ship.SetUnitType("UNIT_PLANE");
    matrix.Execute(0);
    check(!matrix.hasEfficiency(UnitTypes{0}, UnitTypes{1}) &&
          !matrix.hasEfficiency(UnitTypes{1}, UnitTypes{0}) && matrix.hasEfficiency(UnitTypes{1}, UnitTypes{2}) &&
          score(bow, siege) == 256);
    ship.SetUnitType("UNIT_SHIP");
    matrix.Execute(0);
    check(score(plane, ship) == 0 && score(ship, plane) == 512);
    matrix.Uninitialize();
    check(!matrix.hasEfficiency(UnitTypes{0}, UnitTypes{1}) &&
          game.gameplay.GetSeed() == seed && game.gameplay.GetCallCount() == calls);
    units = std::move(original);
}

void InitialAbilities(Definitions& defs, GameCore::Game::Instance& game) {
    using namespace GameCore::Definition;
    using GameCore::Utilities::MakeHash;
    using Tags = GameCore::Tag::Repository;
    auto& context = defs.context.context;
    auto& repository = *context.m_pkDefinitions;
    auto& units = const_cast<UnitCollection&>(repository.GetUnitDefinitions());
    auto original = std::move(units);
    units = {};
    auto add = [&](const char* name, const char* promotion, int strength) -> Unit& {
        auto unit = std::make_unique<Unit>();
        unit->SetUnitType(name);
        unit->SetCollectionIndex(units.size());
        unit->SetDomain("DOMAIN_LAND");
        unit->SetPromotionClass(promotion);
        unit->SetCombat(strength);
        unit->SetBaseMoves(2);
        auto& result = *unit;
        units.push_back(std::move(unit));
        return result;
    };
    auto& warrior = add("UNIT_WARRIOR", "PROMOTION_CLASS_MELEE", 20);
    auto& spear = add("UNIT_SPEARMAN", "PROMOTION_CLASS_ANTI_CAVALRY", 25);
    auto& abilities = const_cast<UnitAbilityCollection&>(repository.GetUnitAbilityDefinitions());
    auto ability = std::make_unique<UnitAbility>();
    ability->SetUnitAbilityType("ABILITY_ANTI_SPEAR");
    UnitAbilityModifier link;
    link.SetModifierId("ANTI_SPEAR_COMBAT_BONUS");
    UnitAbilityModifierReferenceCollection links;
    links.push_back(&link);
    ability->SetUnitAbilityModifierCollection(std::move(links));
    const Tags::TypeRow types[]{{ability->GetTypeName(), ability->GetTypeHash(), "KIND_ABILITY"},
                                {warrior.GetTypeName(), warrior.GetTypeHash(), "KIND_UNIT"}};
    const Tags::TagRow tags[]{{"CLASS_MELEE", "ABILITY_CLASS"}};
    const Tags::Link associations[]{{ability->GetTypeName(), "CLASS_MELEE"}, {warrior.GetTypeName(), "CLASS_MELEE"}};
    const std::string vocabularies[]{"ABILITY_CLASS"};
    context.m_pkTags = std::make_unique<Tags>(Tags::Construct(types, vocabularies, tags, associations));
    abilities.push_back(std::move(ability));

    GameEffects::ObjectPool pool;
    GameEffects::Instance effects{pool};
    game.effects = &effects;
    const auto calls = game.gameplay.GetCallCount();
    auto bonus = std::make_shared<GameEffects::SimpleModifierDefinition>();
    bonus->id = link.GetModifierId();
    bonus->type = MakeHash("MODIFIER_UNIT_ADJUST_COMBAT_STRENGTH");
    bonus->arguments.emplace_back("Amount", "5");
    bonus->subject_set = "ANTI_SPEAR_OPPONENT_REQUIREMENTS";
    effects.GetModifierSystem().AddModifierDefinition(bonus);
    auto opponent = std::make_shared<GameEffects::SimpleRequirementDefinition>(
        "OPPONENT_IS_ANTI_CAVALRY", MakeHash("REQUIREMENT_OPPONENT_UNIT_PROMOTION_CLASS_MATCHES"));
    opponent->arguments.emplace_back("UnitPromotionClass", "PROMOTION_CLASS_ANTI_CAVALRY");
    effects.GetRequirementSystem().AddRequirementDefinition(opponent);
    effects.GetRequirementSystem().AddRequirementSetDefinition(std::make_shared<GameEffects::SimpleRequirementSetDefinition>(
        std::vector<std::string>{opponent->id}, bonus->subject_set, MakeHash("REQUIREMENTSET_TEST_ALL")));

    UnitEfficiencyManager matrix;
    matrix.Initialize();
    const UnitTypes first{0}, second{1};
    auto score = [&] { return matrix.GetEfficiency(first, second).raw; };
    // The warrior attacks at parity. With both actors owned by 64, the
    // opponent of that player during the counter is the warrior itself.
    check(score() == 213 && matrix.GetEfficiency(second, first).raw == 307);
    // The owner requirement runs on the ability bearer, separately from
    // the combat proposal's opponent requirement.
    auto bearer = std::make_shared<GameEffects::SimpleRequirementDefinition>(
        "BEARER_IS_MELEE", MakeHash("REQUIREMENT_UNIT_PROMOTION_CLASS_MATCHES"));
    bearer->arguments.emplace_back("UnitPromotionClass", "PROMOTION_CLASS_MELEE");
    bonus->owner_set = "MELEE_OWNER";
    effects.GetRequirementSystem().AddRequirementDefinition(bearer);
    effects.GetRequirementSystem().AddRequirementSetDefinition(std::make_shared<GameEffects::SimpleRequirementSetDefinition>(
        std::vector<std::string>{bearer->id}, bonus->owner_set, MakeHash("REQUIREMENTSET_TEST_ALL")));
    matrix.Execute(0);
    check(score() == 213);
    warrior.SetPromotionClass("PROMOTION_CLASS_RECON");
    matrix.Execute(0);
    check(score() == 177);
    warrior.SetPromotionClass("PROMOTION_CLASS_MELEE");
    bonus->owner_set.clear();
    abilities.m_Definitions[0]->SetIsInactive(true);
    matrix.Execute(0);
    check(score() == 177);
    abilities.m_Definitions[0]->SetIsInactive(false);
    spear.SetPromotionClass("PROMOTION_CLASS_MELEE");
    matrix.Execute(0);
    check(score() == 177);
    spear.SetPromotionClass("PROMOTION_CLASS_ANTI_CAVALRY");
    warrior.SetRangedCombat(21);
    matrix.Execute(0);
    const auto ranged = score();
    warrior.SetRangedCombat(0);
    warrior.SetBombard(38); // Offset the 17 point land penalty.
    matrix.Execute(0);
    check(score() == ranged);
    auto attackType = std::make_shared<GameEffects::SimpleRequirementDefinition>(
        "RANGED_ATTACK", MakeHash("REQUIREMENT_COMBAT_TYPE_MATCHES"));
    attackType->arguments.emplace_back("CombatType", "COMBAT_RANGED");
    effects.GetRequirementSystem().AddRequirementDefinition(attackType);
    bonus->subject_set = "RANGED_VS_ANTI_CAVALRY";
    effects.GetRequirementSystem().AddRequirementSetDefinition(std::make_shared<GameEffects::SimpleRequirementSetDefinition>(
        std::vector<std::string>{opponent->id, attackType->id}, bonus->subject_set, MakeHash("REQUIREMENTSET_TEST_ALL")));
    matrix.Execute(0);
    check(score() < ranged);
    warrior.SetBombard(0);
    warrior.SetRangedCombat(21);
    matrix.Execute(0);
    check(score() == ranged && !effects.GetRequirementSystem().combat && !effects.GetRequirementSystem().units &&
          effects.GetCombatProposals().GetCollection().empty());
    abilities.m_Definitions[0]->SetIsInactive(true);
    matrix.Execute(0);
    check(score() < ranged && game.gameplay.GetCallCount() == calls &&
          effects.GetModifierSystem().GetAllModifiers().empty());
    // Reuse the tag-based initial ability grant for an any-of cavalry
    // requirement. A match in the second member must still apply.
    abilities.m_Definitions[0]->SetIsInactive(false);
    warrior.SetRangedCombat(0);
    const Tags::TypeRow tagged[]{types[0], {spear.GetTypeName(), spear.GetTypeHash(), "KIND_UNIT"}, types[1]};
    const Tags::TagRow classes[]{{"CLASS_HEAVY_CAVALRY", "ABILITY_CLASS"}, {"CLASS_LIGHT_CAVALRY", "ABILITY_CLASS"},
                                 {"CLASS_MELEE", "ABILITY_CLASS"}};
    const Tags::Link taggedLinks[]{associations[0], {spear.GetTypeName(), "CLASS_LIGHT_CAVALRY"}, associations[1]};
    *context.m_pkTags = Tags::Construct(tagged, vocabularies, classes, taggedLinks);
    bonus->subject_set = "ANTI_CAVALRY_OPPONENT_REQUIREMENTS";
    std::vector<std::string> members;
    for (const auto* tag : {"CLASS_HEAVY_CAVALRY", "CLASS_LIGHT_CAVALRY"}) {
        auto leaf = std::make_shared<GameEffects::SimpleRequirementDefinition>(
            tag, MakeHash("REQUIREMENT_OPPONENT_UNIT_TAG_MATCHES"));
        leaf->arguments.emplace_back("Tag", tag);
        effects.GetRequirementSystem().AddRequirementDefinition(leaf);
        members.emplace_back(tag);
    }
    effects.GetRequirementSystem().AddRequirementSetDefinition(std::make_shared<GameEffects::SimpleRequirementSetDefinition>(
        members, bonus->subject_set, MakeHash("REQUIREMENTSET_TEST_ANY")));
    matrix.Execute(0);
    check(score() == 213 && matrix.GetEfficiency(second, first).raw == 307);
    game.effects = nullptr;
    context.m_pkTags.reset();
    abilities = {};
    units = std::move(original);
}

void ScratchSlots() {
    using Simulation::Initialization::Initializer;
    auto fixture = std::make_unique<Simulation::Test::ConstructionFixture>();
    auto& grants = fixture->grants;
    auto& game = fixture->game;
    game.grants = &grants;
    constexpr auto scratch = Initializer::scratch_id;
    check(!game.GetScratchPlayer(true));
    check(game.InitializePlayerManager() && game.GetScratchPlayer(true));
    grants.types = {{.hash = 101, .combat = 20}, {.hash = 102, .domain = 1, .combat = 22}};
    auto& roster = grants.State(scratch);
    check(!grants.Create(scratch, 103) && roster.units.empty());
    auto* first = grants.Create(scratch, 101);
    auto* second = grants.Create(scratch, 102);
    check(first && second && !first->operations.location.IsValid() && !second->operations.location.IsValid() &&
          roster.Find(0) == first && roster.Find(1) == second && roster.movement.formations.size() == 2);
    for (auto it = roster.Begin(); it != roster.End();) fixture->cities.Destroy(&(it++)->second);
    check(roster.units.empty() && roster.movement.units.empty() && !roster.movement.formations.size());
    game.ReleaseScratchPlayer();
    check(!game.GetPlayer(scratch) && !fixture->gameplay.GetCallCount());
}

void RoleCache(Definitions& defs, GameCore::Game::Instance& game) {
    using GameCore::UnitAITypes;
    using GameCore::Context::Globals;
    using namespace GameCore::Definition;
    using Bits = Types::DynamicBitField<int>;
    static_assert(sizeof(Bits) == 16);
    check(Bits::GetMemSizeNeeded(0) == 0 && Bits::GetMemSizeNeeded(32) == 4 &&
          Bits::GetMemSizeNeeded(33) == 8);
    int words[2]{};
    Bits bits;
    check(!bits.GetBit(0));
    bits.Init(words, 33);
    bits.SetBit(31);
    bits.SetBit(32);
    check(bits.GetBit(31) == INT32_MIN && words[1] == 1 && !bits.GetBit(64));

    const auto seed = game.gameplay.GetSeed();
    const auto calls = game.gameplay.GetCallCount();
    auto& global = defs.context.global_ai;
    auto& repo = *defs.context.context.m_pkDefinitions;
    auto& infos = const_cast<UnitAiInfoCollection&>(repo.GetUnitAiInfoDefinitions());
    auto& units = const_cast<UnitCollection&>(repo.GetUnitDefinitions());
    UnitAiType high;
    high.SetCollectionIndex(32);
    while (infos.size() <= 32) infos.push_back(std::make_unique<UnitAiInfo>());
    infos.m_Definitions[32]->SetUnitAiTypeReference(&high);
    UnitAiInfoReferenceCollection roles;
    roles.push_back(infos.At(32));
    roles.push_back(infos.At(0));
    roles.push_back(infos.At(2));
    roles.push_back(infos.At(2));
    units.m_Definitions[0]->SetAiInfoCollection(std::move(roles));
    const UnitTypes warrior{0};
    auto has = [&](int role) { return UnitProduction::HasUnitAiType(warrior, UnitAITypes(role)); };
    auto best = [&] { return int(UnitProduction::DefaultUnitAi(warrior)); };
    Globals::ms_pkCurrentGame = nullptr;
    check(!GlobalAi::IsInstanced() && !has(0) && best() == -1);
    global.Initialize();
    check(!global.IsInitialized());
    global.m_unitEfficiencies.Initialize();
    check(!global.GetUnitEfficiencyManager().HasAiType(warrior, UnitAITypes{0}));
    Globals::ms_pkCurrentGame = &game;
    check(!game.HasGlobalAi() && !GlobalAi::IsInstanced() && !has(0));
    auto probe = std::make_unique<UnitEfficiencyManager>();
    Globals::ms_pkCurrentContext = nullptr;
    global.Initialize();
    check(!global.IsInitialized());
    probe->Initialize();
    check(!probe->HasAiType(warrior, UnitAITypes{0}));
    Globals::ms_pkCurrentContext = &defs.context.context;
    ScratchSlots();
    ScratchMatchups(units, game);
    InitialAbilities(defs, game);
    probe->Initialize();
    check(probe->HasAiType(warrior, UnitAITypes{32}));
    game.global_ai = &global;
    check(GlobalAi::IsInstanced() && &GlobalAi::Get() == &global && !global.IsInitialized());
    check(!has(0) && best() == -1);
    global.Initialize();
    const auto& cache = global.GetUnitEfficiencyManager();
    check(global.IsInitialized() && &cache == &global.m_unitEfficiencies);
    check(has(0) && has(32) && !has(1) && best() == 2);
    check(!cache.HasAiType(UnitTypes{1}, UnitAITypes{32}) && !has(64));
    check(UnitProduction::DefaultUnitAi(UnitTypes{-1}) == UnitAITypes{-1});

    UnitAiInfoReferenceCollection original;
    original.push_back(infos.At(0));
    units.m_Definitions[0]->SetAiInfoCollection(std::move(original));
    infos.m_Definitions[32]->SetUnitAiTypeReference(nullptr);
    probe->Execute(7);
    check(probe->HasAiType(warrior, UnitAITypes{32})); // The second pass ORs into existing words.
    probe.reset();
    global.Initialize();
    global.m_unitEfficiencies.Initialize();
    check(has(32) && best() == 2);
    GameCore::Game::Instance other;
    GlobalAi second;
    other.global_ai = &second;
    Globals::ms_pkCurrentGame = &other;
    second.Initialize();
    check(best() == 0 && !has(32) && &GlobalAi::Get() == &second);
    second.Uninitialize();
    Globals::ms_pkCurrentGame = &game;
    check(has(32) && best() == 2);
    global.Uninitialize();
    check(!global.IsInitialized() && !has(0) && best() == -1 &&
          !cache.HasAiType(warrior, UnitAITypes{32}));
    global.Initialize();
    check(best() == 0 && !has(32));
    check(game.gameplay.GetSeed() == seed && game.gameplay.GetCallCount() == calls);
}

void Selection(UnitProduction& production, const Definitions& defs) {
    using GameCore::UnitAITypes;
    check(!production.HasUnitAiType(UnitTypes{-1}, UnitAITypes{1}));
    check(!production.HasUnitAiType(UnitTypes{1}, UnitAITypes{-1}));
    check(!production.HasUnitAiType(UnitTypes{99}, UnitAITypes{1}));
    check(!production.HasUnitAiType(UnitTypes{3}, UnitAITypes{0}));
    check(production.HasUnitAiType(UnitTypes{3}, UnitAITypes{1}));
    auto& rows = production.m_offenseUnits;
    check(rows.empty());
    rows.resize(3);
    for (int i = 0; i < 3; ++i) {
        auto& row = rows[i];
        check(row.UnitType == UnitTypes{-1} && int(row.MaintenainceResource) == -1);
        check(!row.NumInUse && !row.IsObsolete && row.EfficiencyAgainstPlayer.empty());
        row.UnitType = UnitTypes{i};
        row.CanBuild = true;
        row.MaxDamage = 100;
        row.IsRanged = i != 0;
        row.IsNaval = row.HasZoneOfControl = row.CivUnique = row.ExcludeFromEfficiencyCalculation = false;
        row.Speed = row.Range = row.Defense = 0;
        row.MainCombatStrength = 10 + i;
        row.EfficiencyAgainstEveryone = 8 - i;
        row.EfficiencyAgainstAllEnemies = 9 - i;
        row.EfficiencyAgainstPlayer.resize(1);
        row.EfficiencyAgainstPlayer[0] = i;
    }
    auto copy = rows.front();
    copy = rows.back();
    copy.EfficiencyAgainstPlayer.at(0) = 99;
    check(rows.back().EfficiencyAgainstPlayer[0].AsInt() == 2);
    auto moved = std::move(copy);
    copy = std::move(moved);
    check(copy.EfficiencyAgainstPlayer[0].AsInt() == 99);
    struct ExposedProduction : UnitProduction { using UnitProduction::Init; } probe;
    probe.m_offenseUnits = {rows[1], rows[1]};
    probe.m_offenseUnits[0].IsObsolete = true;
    probe.m_offenseUnits[0].RawEfficiency = Q8::FromRaw(259);
    probe.m_offenseUnits[1].RawEfficiency = Q8{8};
    probe.Init(12);
    check(probe.IsUnitOfConcern(UnitTypes{1}, false) && !probe.IsUnitOfConcern(UnitTypes{1}, true));
    check(probe.IsObsoleteUnitOfConcern(UnitTypes{1}) && probe.GetUnitEfficiency(UnitTypes{1}).raw == 259);
    check(!probe.IsUnitOfConcern(UnitTypes{2}, false) && !probe.IsObsoleteUnitOfConcern(UnitTypes{2}) &&
          !probe.GetUnitEfficiency(UnitTypes{2}).raw);
    check(production.HasUnitTagHashes(UnitTypes{2}, {0xdeadbeef, defs.ranged}, {0xdeadbeef}));
    check(!production.HasUnitTagHashes(UnitTypes{2}, {0xdeadbeef}, {}));
    check(production.HasUnitTagHashes(UnitTypes{2}, {defs.ranged}, {}));
    check(!production.HasUnitTagHashes(UnitTypes{2}, {defs.ranged}, {defs.priority}));
    check(production.GetBestUnitWith({defs.melee, defs.ranged}, {}, noEnemy) == UnitTypes{0});
    check(production.GetBestUnitWith({defs.priority, defs.melee}, {}, noEnemy) == UnitTypes{2});
    check(production.GetBestUnitWith({defs.ranged, defs.priority}, {}, noEnemy) == UnitTypes{1});
    check(production.GetBestUnitWith({defs.ranged}, {defs.priority}, noEnemy) == UnitTypes{1});
    check(production.GetBestUnitWith({0xdeadbeef}, {}, noEnemy) == UnitTypes{-1});
    rows[1].IsObsolete = true;
    rows[2].CanBuild = false;
    check(production.GetBestUnitWith({defs.ranged}, {}, noEnemy) == UnitTypes{-1});
    check(!production.HasUnitTagHashes(UnitTypes{1}, {defs.ranged}, {}));
    rows[1].IsObsolete = false;
    rows[2].CanBuild = true;
    rows[2].EfficiencyAgainstEveryone = 12;
    check(production.GetBestUnitWith({defs.ranged}, {}, PlayerTypes{0}) == UnitTypes{2});
    check(production.GetBestUnitWith({defs.ranged}, {}, noEnemy) == UnitTypes{1});
    check(rows[0].UnitType == UnitTypes{0} && rows[2].UnitType == UnitTypes{2});

    // At 33..41 the median of three moves the last row to the front.
    // Insertion sort through 32 and the nine-sample pivot at 42 leave
    // the first tied ranged row ahead in this input.
    auto original = std::move(rows);
    for (int count : {32, 33, 41, 42}) {
        rows.assign(count, original.front());
        rows[1].UnitType = UnitTypes{1};
        rows.back().UnitType = UnitTypes{2};
        rows[1].EfficiencyAgainstPlayer[0] = rows.back().EfficiencyAgainstPlayer[0] = 2;
        check(production.GetBestUnitWith({defs.ranged}, {}, noEnemy) == UnitTypes{1});
        check(production.GetBestUnitWith({defs.ranged}, {}, PlayerTypes{0}) == UnitTypes{count == 33 || count == 41 ? 2 : 1});
        check(rows[1].UnitType == UnitTypes{1} && rows.back().UnitType == UnitTypes{2});
    }
    rows = std::move(original);
}

void RecruitNode(Simulation::Test::ConstructionFixture& world, GameCore::Player::Instance& player,
                 OperationDef& def) {
    namespace BT = GameCore::AI::BehaviorTree;
    using enum BT::ACTION_STATE;
    using enum BT::DataTypes;
    using enum Simulation::AICities::Progress;
    static_assert(sizeof(BT::RecruitUnitsData) == 0x90);
    auto& roster = *player.EditUnits();
    auto view = [&](unsigned id) {
        auto* unit = roster.FindByID(id);
        unit->SetAiController(UINT32_MAX);
        return Simulation::NpcUnit{.record = unit};
    };
    auto first = view(71), second = view(72), third = view(73);

    Simulation::Test::AssaultRules rules;
    def.BehaviorTreeName = "Free Cities Assault";
    Simulation::Test::BehaviorTreeGame activeGame(&GameCore::Context::Globals::GetGame()->GetGlobalAi());
    auto& factory = BT::Factory::Edit();
    check(!GameCore::AI::GlobalAi::IsInstanced(nullptr) &&
          GameCore::AI::GlobalAi::IsInstanced(&activeGame.components) &&
          &GameCore::AI::GlobalAi::Get(&activeGame.components) == activeGame.game.global_ai);
    BT::BehaviorTree::InitializeUpdateFunctions();

    world.config.slots[0].status = 1;
    world.config.slots[0].level = Simulation::Initialization::free_cities;
    world.processor.players[0].valid = true;
    world.game.player_to_index[0] = 0;
    Control::Manager control;
    control.player = player.GetID();
    control.initialized = true;
    player.ai_control = &control;
    player.player_signals = std::make_unique<GameCore::Player::Signals>();
    BT::Manager trees;
    trees.grants = &world.grants;
    trees.Initialize(&player);
    player.behavior_trees = &trees;
    auto& op = player.GetMilitaryAI().install(0x1001b, player);
    auto start = [&]() -> BT::BehaviorTree& {
        check(op.Initialize(&player, 0x1001b, def, noEnemy, {10, 4}, {5, 4}));
        auto* tree = trees.FindById(op.GetTreeManagerId());
        check(tree && tree->GetOperation() == &op && tree->GetControlId() == op.GetTreeControlId() && op.IsActive());
        return *tree;
    };
    auto finish = [&] {
        const unsigned id = op.GetTreeManagerId();
        op.Uninitialize();
        trees.DestroyTree(id, UINT32_MAX);
        check(control.controllers.empty());
    };

    auto db = std::move(rules.context.m_pGameplayDatabase);
    factory.Initialize();
    check(!trees.CreateBehaviorTree(def.BehaviorTreeName.c_str(), "no database", nullptr, nullptr));
    rules.context.m_pGameplayDatabase = std::move(db);
    factory.Initialize();
    {
        Simulation::Test::BehaviorTreeGame separate;
        check(&BT::Factory::Get() != &factory);
        check(!GameCore::AI::GlobalAi::IsInstanced(&separate.components) &&
              !GameCore::AI::GlobalAi::IsInstanced(&activeGame.components));
        BT::Factory::Edit().Initialize();
        check(!trees.CreateBehaviorTree(def.BehaviorTreeName.c_str(), "other", nullptr, nullptr));
        bool rejected = false;
        try { factory.Initialize(); } catch (const std::logic_error&) { rejected = true; }
        check(rejected);
    }
    auto& tree = start();
    check(tree.nodeCount() == 16 && tree.GetTreeName() == def.BehaviorTreeName.c_str());
    const auto& states = tree.decisions();
    check(states[0].Jump == 16 && states[0].FirstChild == 1 && states[0].LastChild == 9 && states[0].StartAt == 1);
    check(states[2].Parent == 0 && states[2].Jump == 6 && states[2].LastChild == 5);
    check(states[3].Parent == 2 && states[3].Jump == 5 && states[3].LastChild == 4);
    check(states[4].Parent == 3 && states[5].Parent == 2 && states[6].Parent == 0);
    check(states[6].Jump == 9 && states[6].LastChild == 8 && states[8].Parent == 6);
    check(states[9].Jump == 16 && states[9].LastChild == 15 && states[15].Parent == 9);
    check(tree.definitions()[4].NodeType == BT::NODE_TYPE::NT_CITY_THREATENED);
    const auto& attack = tree.editDefinitions()[5].Data.get<BT::OperationAttackUnitsData>();
    const auto& move = tree.editDefinitions()[8].Data.get<BT::OperationMoveData>();
    const auto& pillage = tree.editDefinitions()[14].Data.get<BT::OperationPillageData>();
    check(attack.NearbyUnits.Get() && *attack.NearbyUnits.Get() && attack.LineOfMarch.Get() && !*attack.LineOfMarch.Get());
    check(tree.definitions()[8].NumSharedData == 2 && !move.MovePosition.Get() && move.NearestUnit.Get() && move.InterUnitDistance.Get() &&
          *move.NearestUnit.Get() == 2 && *move.InterUnitDistance.Get() == 2);
    check(pillage.PillageDistricts.Get() && !*pillage.PillageDistricts.Get() &&
          pillage.PillageImprovements.Get() && *pillage.PillageImprovements.Get());
    auto& node = tree.editDefinitions()[1];
    check(node.NodeShape == BT::NODE_SHAPE::NS_DECISION && node.NodeType == BT::NODE_TYPE::NT_RECRUIT_UNITS &&
          node.NumSharedData == 0);
    BT::BehaviorTree detached;
    check(BT::RecruitUnitsNode::Update(node.Data, BT_READY, false, player, detached) == BT_ERROR);
    auto& d = node.Data.get<BT::RecruitUnitsData>();
    auto& team = op.editTeams()[0];
    check(op.GetNeededUnit() == UnitTypes{0} && !d.UnitContract.Get());
    auto step = [&] { return tree.UpdateNode(1, player, node, tree.editDecisions()[1]); };
    const auto id = tree.GetControlId();
    control.units = {&first};
    first.controller = id;
    first.record->SetAiController(id);
    first.SetAIType(4);
    op.editTargetStrength() = 21;
    check(step() == BT_RUNNING && !team.MeetsMinimumRequirements() && team.HasUnit(first.record));
    check(d.LastNumUnits == 1 && d.CurNumUnits == 1 && d.UnitToMake == UnitTypes{0});
    check(first.GetAIType() == 0 && first.record->ai_type == 0 && first.controller == id);

    // The second warrior meets the minimum. The third reaches the target strength.
    control.units = {&first, &second, &third};
    // Follow successful recruitment into the stock priority and Not nodes.
    tree.editActions()[1] = step();
    check(tree.actions()[1] == BT_SUCCESS && tree.Next(1) == 2 && tree.GetActionState() == BT_SUCCESS);
    for (unsigned i : {2u, 3u, 4u})
        tree.editActions()[i] = tree.UpdateNode(i, player, tree.editDefinitions()[i], tree.editDecisions()[i]);
    check(op.IsFinished() && tree.actions()[4] == BT_SUCCESS && tree.Next(4) == 5 &&
          tree.actions()[3] == BT_FAILURE);
    // Stepping the prefix manually skips Update's action pass. Execute the
    // successful recruit node before checking that it cleared the request.
    check(d.UnitToMake == UnitTypes{0});
    tree.DoGameCoreActions(def.Priority);
    check(d.RecruitedToReady && d.LastNumUnits == 1 && d.CurNumUnits == 3 && d.UnitToMake == UnitTypes{-1});
    check(team.m_teamMembers == GameCore::IdList{71, 72, 73} && op.GetCombatStrength() == 30 && op.IsReady());
    for (auto* unit : control.units)
        check(unit->controller == id && unit->record->GetAiController() == id && unit->GetAIType() == 0);
    control.FreeUnits(id);
    control.units.clear();
    tree.Reset(def.Priority, true);
    check(step() == BT_FAILURE && d.RecruitedToReady && !d.CurNumUnits && !team.size());
    finish();

    // Synthetic overrides exercise all optional recruitment slots on reload.
    // A parent-specific value must not override the parentless request.
    rules.execute(R"(
        INSERT INTO TreeData(DefnId,NodeId,TreeName,DefaultData) VALUES
            (0,1,'Free Cities Assault','0'), (1,1,'Free Cities Assault','-1'),
            (2,1,'Free Cities Assault','1'), (3,1,'Free Cities Assault','1'),
            (4,1,'Free Cities Assault','9'), (5,1,'Free Cities Assault','4'),
            (6,1,'Free Cities Assault','1'), (7,1,'Free Cities Assault','1');
        INSERT INTO TreeData VALUES (2,1,'Free Cities Assault',NULL,'99','other');
    )");
    factory.Initialize();
    BT::BehaviorTree independent;
    factory.CopyBehaviorTree(independent, def.BehaviorTreeName.c_str(), "independent", trees);
    check(independent.nodeCount() == 16 && independent.definitions()[1].NumSharedData == 8);
    auto& source = independent.editDefinitions()[1].Data.get<BT::RecruitUnitsData>();
    auto& military = player.GetMilitaryAI();
    check(military.GetLevyCosts().empty() && military.GetLevyValues().empty() &&
          &military.GetLevyCosts() != &military.GetLevyValues());
    auto& retry = start();
    auto& request = retry.editDefinitions()[1].Data;
    auto& fields = request.get<BT::RecruitUnitsData>();
    check(fields.UnitContract.Get() != source.UnitContract.Get() && *fields.AllowedRange.Get() == 1);
    player.GetGrandStrategicAI().unitPriorityBoosts().assign(3, 0);
    player.GetGrandStrategicAI().unitPriorityBoosts()[0] = 2;
    retry.SetRecruitPriority(Control::ControlPriority{4});
    retry.SetPresentValue(Q8::FromRaw(45 * 256 + 32));
    unsigned offers = 0;
    auto signal = player.GetSignals().request_units.Subscribe([&](auto priority, int value, bool steal, unsigned owner) {
        check(int(priority) == 4 && value == 45 && steal && owner == retry.GetControlId());
        ++offers;
        return GameCore::IdList{};
    });
    check(retry.Update(def.Priority) && retry.GetActionState() == BT_RUNNING && offers == 1);
    check(*source.UnitContract.Get() == -1 && fields.UnitToMake == UnitTypes{-1});
    auto contract = retry.GetContract(*fields.UnitContract.Get());
    check(contract && contract->GetProgress() == CP_SUBMITTED && control.FindContract(contract->GetId()) == contract.get());
    check(contract->GetTimeLimit() == 4 && contract->GetPresentValue().AsInt() == 9 &&
          contract->GetPriority() == int(def.Priority) + 2 && contract->GetOwner() == retry.GetControlId());
    check(contract.As<Control::UnitRequestContract>()->GetUnit() == UnitTypes{0});
    contract->MarkContractAccepted();
    retry.Reset(def.Priority, false);
    check(retry.Update(def.Priority) && retry.GetActionState() == BT_RUNNING && retry.contracts().size() == 1);
    check(unsigned(*fields.UnitContract.Get()) == contract->GetId());
    auto update = [&] { return BT::RecruitUnitsNode::Update(request, BT_READY, false, player, retry); };
    fields.UnitToMake = UnitTypes{2};
    control.human = true;
    BT::RecruitUnitsNode::Execute(request, retry, trees, player);
    check(fields.UnitToMake == UnitTypes{-1} && contract->GetProgress() == CP_ACCEPTED);
    control.human = false;
    fields.UnitToMake = UnitTypes{2};
    BT::RecruitUnitsNode::Execute(request, retry, trees, player);
    check(contract->GetProgress() == CP_CANCELLED && !retry.GetContract(contract->GetId()));
    contract = retry.GetContract(*fields.UnitContract.Get());
    check(contract && contract.As<Control::UnitRequestContract>()->GetUnit() == UnitTypes{2} &&
          contract->GetPresentValue().AsInt() == 27);
    contract->SetStatus(CP_FAILED);
    check(update() == BT_FAILURE);
    auto* flags = trees.EditBlackboard().GetList<bool>(BOOL_DATA);
    flags->at(fields.AllowCreation.Index()) = false;
    contract->CompleteContract();
    check(update() == BT_RUNNING && retry.contracts().empty());
    check(update() == BT_FAILURE && !fields.RecruitedToReady);
    flags->at(fields.OperationInProgress.Index()) = true;
    check(update() == BT_SUCCESS && fields.RecruitedToReady && !op.IsReady());
    player.GetSignals().request_units.Unsubscribe(signal);
    contract.Release();
    finish();
    independent.Uninitialize();

    // A mismatched data type must not expose a partially populated prototype.
    rules.execute("UPDATE NodeDataDefinitions SET DataType='bool' WHERE NodeType='Recruit Units' AND DefnId=2");
    factory.Initialize();
    check(!trees.CreateBehaviorTree(def.BehaviorTreeName.c_str(), "unsupported", nullptr, nullptr));
    rules.execute("UPDATE NodeDataDefinitions SET DataType='int' WHERE NodeType='Recruit Units' AND DefnId=2");
    factory.Initialize();
    factory.Initialize(nullptr);
    check(!trees.CreateBehaviorTree(def.BehaviorTreeName.c_str(), "no parent", nullptr, nullptr));
    player.behavior_trees = nullptr;
    player.ai_control = nullptr;
}

void Recruitment(Simulation::Test::ConstructionFixture& world, GameCore::Player::Instance& player,
                 const Definitions& defs) {
    using Pool = std::vector<GameCore::Unit::Instance*>;
    using GameCore::AI::BehaviorTree::OpRecruitEvaluator;
    const auto seed = world.gameplay.GetSeed();
    const auto calls = world.gameplay.GetCallCount();
    auto& roster = *player.EditUnits();
    Simulation::TrainingDefinition rows[3]{};
    Simulation::PlayerUnitProduction costs{};
    Simulation::UnitTraining training{rows, costs, nullptr};
    Simulation::PlayerPromotions promotions{world.gameplay, 1, {}, {}};
    Simulation::Initialization::UnitManager manager{roster, training, promotions};
    roster.unit_manager = &manager;
    auto add = [&](unsigned id, int type, int x) {
        auto& unit = roster.units.try_emplace(id, 0, type, id).first->second;
        unit.operations.location = {x, 4};
        unit.health.combat = 10;
        unit.SetAiController(UINT32_MAX);
        roster.movement.units[id].owner = 0;
        return &unit;
    };
    auto* low = add(71, 0, 4);
    auto* high = add(73, 0, 6);
    auto* middle = add(72, 0, 4);
    auto* distant = add(74, 0, 10);
    auto* ranged = add(75, 1, 5);
    auto* siege = add(76, 2, 8);
    auto* secondSiege = add(77, 2, 9);
    auto* dying = add(78, 0, 5);
    dying->operations.delayed_death = true;

    GameCore::AI::Operation::Operation op;
    op.m_player = &player;
    op.editOpDefinition().OpName = "Free Cities Raid";
    auto& teams = op.editOpDefinition().Teams;
    auto requirement = [](unsigned tag, int minimum, int maximum = -1) {
        TeamRequirement row;
        row.UnitTagHash = int(tag);
        row.MinUnits = minimum;
        row.MaxUnits = maximum;
        return row;
    };
    auto reset = [&] {
        op.InitializeTeamDefs();
        op.SetTargetAndRallyPoints({10, 4}, {5, 4});
        op.GetAutoArchive().variables[2].dirty = false;
    };
    check(op.GetNeededUnit() == UnitTypes{-1});
    Pool pool{high, low};
    OpRecruitEvaluator initial(op, false, 1);
    check(!initial.ChooseUnitsFrom(pool) && pool.empty() && op.GetAutoArchive().variables[2].dirty);
    OperationTeam unbound;
    pool = {low};
    check(!unbound.ChooseForRecruiting(pool, {}, nullptr, false, 0, "") && pool == Pool{low});
    TeamDefinition def;
    unbound.Initialize(nullptr, def);
    check(!unbound.ChooseForRecruiting(pool, {}, nullptr, false, 0, "") && pool.empty());

    // The first tied pick follows the original offer. The next team sees ID order.
    teams.resize(2);
    for (auto& team : teams) team.Requirements = {requirement(defs.melee, 1)};
    reset();
    op.editTeams()[1].m_neededUnit = UnitTypes{2};
    check(op.GetNeededUnit() == UnitTypes{2});
    op.editTeams()[0].m_neededUnit = UnitTypes{1};
    check(op.GetNeededUnit() == UnitTypes{1});
    reset();
    pool = {distant, high, middle, low};
    check(initial.ChooseUnitsFrom(pool) && pool == Pool{high, low});
    check(op.teams()[0].GetNewUnits() == GameCore::IdList{73} && op.teams()[1].GetNewUnits() == GameCore::IdList{71});
    check(op.GetAutoArchive().variables[2].dirty && high->GetAiController() == UINT32_MAX);
    teams.resize(1);
    teams[0].Requirements[0].MinUnits = 2;
    reset();
    pool = {high, low, distant};
    check(initial.ChooseUnitsFrom(pool) && pool == Pool{low, high});
    check(op.teams()[0].m_teamMembers == GameCore::IdList{73, 71});
    check(op.teams()[0].m_perRequirement == std::vector{2} && op.teams()[0].MeetsMinimumRequirements());

    // A short minimum still commits picks. Only ongoing recruitment continues to strength.
    teams[0].Requirements.push_back(requirement(defs.ranged, 0));
    op.editTargetStrength() = 40;
    reset();
    pool = {low, ranged};
    check(initial.ChooseUnitsFrom(pool) && pool == Pool{low} && !op.teams()[0].MeetsMinimumRequirements());
    OpRecruitEvaluator ongoing(op, true, 1);
    pool = {high, distant, secondSiege};
    check(ongoing.ChooseUnitsFrom(pool) && pool == Pool{distant, secondSiege});
    check(op.teams()[0].GetNewUnits() == GameCore::IdList{71, 74, 77});
    reset();
    pool = {ranged};
    check(op.ChooseForRecruiting(pool, true, -1) && pool == Pool{ranged} && !op.teams()[0].MeetsMinimumRequirements());

    // Missing roles with a 100% minimum, matching caps, and obsolete units veto candidates.
    teams[0].Requirements = {requirement(defs.ranged, 1), requirement(defs.priority, 0, 0)};
    op.editTargetStrength() = 0;
    rows[1].obsolete_tech = 8;
    int techChecks = 0;
    training.has_tech = [&](int tech) { ++techChecks; return tech == 8; };
    reset();
    pool = {siege, ranged};
    check(!op.ChooseForRecruiting(pool, false, 0) && pool.empty() && techChecks == 1);
    rows[1].obsolete_tech = -1;
    teams[0].Requirements[1].MaxUnits = -1;
    teams[0].Requirements[1].MaxPercentage = .5f;
    reset();
    pool = {siege};
    check(!op.ChooseForRecruiting(pool, false, 0) && pool.empty());
    teams[0].Requirements[1].MaxPercentage = 1;
    teams[0].Requirements[1].MinPercentage = 1;
    reset();
    pool = {ranged, siege};
    check(op.ChooseForRecruiting(pool, false, 0) && pool == Pool{siege});
    teams[0].Requirements[1].MinUnits = 1;
    reset();
    pool = {siege};
    check(op.ChooseForRecruiting(pool, false, 0) && pool == Pool{siege, siege});
    check(op.teams()[0].size() == 1 && op.teams()[0].m_perRequirement == std::vector{1, 1});

    // Strength uses the last hero, then the previous hero, before the nearer ranged unit.
    teams[0].Requirements = {requirement(defs.ranged, 0), requirement(defs.melee, 0)};
    world.grants.types[2].hash = 0xabba;
    world.grants.hero_types = {0xabba};
    op.editTargetStrength() = 21;
    reset();
    pool = {siege, ranged, secondSiege, dying};
    check(op.ChooseForRecruiting(pool, false, 0) && pool == Pool{ranged, siege, secondSiege});
    check(op.teams()[0].m_teamMembers == GameCore::IdList{77, 76, 75});
    world.grants.hero_types.clear();
    // A damaged ranged member contributes all 30 to recruitment. Readiness deducts damage.
    ranged->health.damage = 30;
    op.editTargetStrength() = 20;
    teams[0].StrengthAdvantage = .546875f;
    teams[0].OngoingStrengthAdvantage = .55078125f;
    reset();
    pool = {low, ranged, dying};
    check(op.ChooseForRecruiting(pool, false, 0) && pool == Pool{ranged});
    check(!op.teams()[0].IsReady(&player, false));
    pool = {high, low};
    check(op.ChooseForRecruiting(pool, true, 0) && pool == Pool{high});
    check(op.teams()[0].m_teamMembers == GameCore::IdList{75, 73});

    // The actual control manager assigns the first pass before requesting additional offers.
    teams[0].StrengthAdvantage = -40;
    teams[0].OngoingStrengthAdvantage = 0;
    teams[0].Requirements = {requirement(defs.melee, 2, 6)};
    op.editTargetStrength() = 0;
    reset();
    Control::Manager control;
    Simulation::NpcUnit first{.record = high}, offered{.controller = 17, .record = low}, dead{.record = dying};
    low->SetAiController(17);
    control.units = {&dead, &first, &offered};
    player.ai_control = &control;
    player.player_signals = std::make_unique<GameCore::Player::Signals>();
    int requests = 0;
    auto handle = player.GetSignals().request_units.Subscribe([&](auto priority, int value, bool locks, unsigned id) {
        ++requests;
        check(int(priority) == 3 && value == 45 && locks && id == 9);
        check(first.controller == 9 && high->GetAiController() == 9 && op.teams()[0].size() == 1);
        return GameCore::IdList{71};
    });
    control.RecruitUnits(player, world.grants, Control::ControlPriority{3}, 9, &initial, 45, true);
    check(requests == 1 && offered.controller == 9 && low->GetAiController() == 9 && dead.controller == UINT32_MAX);
    check(op.teams()[0].GetNewUnits() == GameCore::IdList{73, 71} && op.teams()[0].MeetsMinimumRequirements());
    player.GetSignals().request_units.Unsubscribe(handle);
    RecruitNode(world, player, op.editOpDefinition());
    check(world.gameplay.GetSeed() == seed && world.gameplay.GetCallCount() == calls);
    player.ai_control = nullptr;
    roster.unit_manager = nullptr;
}

void FormationMatching(Simulation::Test::ConstructionFixture& world, GameCore::Player::Instance& player,
                       const Definitions& defs) {
    namespace BT = GameCore::AI::BehaviorTree;
    using enum BT::ACTION_STATE;
    using enum BT::DataTypes;
    static_assert(sizeof(BT::MakeFormationData) == 0x50);
    auto& grants = world.grants;
    auto& roster = *player.EditUnits();
    auto& movement = roster.movement;
    grants.types.resize(3);
    grants.types[0].formation_class = 0x9ad485f8;
    grants.types[0].base_moves = 2;
    grants.types[1].formation_class = 0xf1c32241;
    grants.types[2].formation_class = 0xc2510aa7;
    auto add = [&](unsigned id, int type, int x) -> GameCore::Unit::Instance& {
        auto& unit = roster.units.try_emplace(id, 0, type, id).first->second;
        unit.operations.location = {x, 5};
        auto& actor = movement.units[id];
        actor.type = type;
        actor.owner = 0;
        actor.domain = 2;
        actor.base_moves = 2;
        actor.formation = id;
        movement.formations[id].members = {id};
        return unit;
    };
    auto& first = add(51, 0, 5);
    auto& second = add(52, 0, 6);
    auto& support = add(53, 1, 7);
    auto& civilian = add(54, 2, 8);
    add(55, 1, 7).operations.delayed_death = true;

    auto& op = player.GetMilitaryAI().install(0x10017, player);
    op.editTeams().assign(2, {});
    auto& team = op.editTeams()[0];
    auto& next = op.editTeams()[1];
    team.m_player = next.m_player = &player;
    team.m_teamMembers = {999, 55, 51, 52, 53, 54};
    next.m_formationPairs.push_back({3, 4, {1, 2}});
    check(op.MatchUnitsForFormation(9, defs.melee, defs.ranged, UINT32_MAX, UINT32_MAX));
    check(op.MatchUnitsForFormation(0, defs.melee, defs.ranged, UINT32_MAX, UINT32_MAX));
    check(team.m_formationPairs.empty() && next.m_formationPairs.size() == 1);
    unsigned partner = 88;
    GameCore::PlotCoord point{2, 1};
    check(!op.DoesUnitNeedFormation(51, partner, point) && partner == 88 && point == GameCore::PlotCoord{2, 1});
    check(op.DoesUnitNeedFormation(4, partner, point) && partner == 3 && point == GameCore::PlotCoord{1, 2});

    std::vector<Simulation::Movement::Plot> plots(world.map.GetPlotCount());
    GameCore::Rules::Players::Shared::Instance rulesA{world.map, movement.formations.at(51), movement.units, 0, 0};
    GameCore::Rules::Players::Shared::Instance rulesB{world.map, movement.formations.at(52), movement.units, 0, 0};
    Planning::Instance a, b;
    auto plan = [&](auto& planner, auto& unit, auto& rules, int raw) {
        rules.players[0].player = &movement;
        rules.players[0].alive = true;
        rules.definitions[0].formation_class_hash = grants.types[0].formation_class;
        planner.bindPlacement(unit, grants, rules, plots);
        planner.Initialize(&unit, player.GetTargets(), 4);
        unit.SetAiPlanner(&planner);
        planner.AddReachablePosition(support.GetLocation(), unit.GetLocation(), 2, Q8::FromRaw(raw), false);
        planner.AddReachablePosition(civilian.GetLocation(), unit.GetLocation(), 1, Q8::FromRaw(raw), false);
    };
    plan(a, first, rulesA, 129);
    plan(b, second, rulesB, 128);
    player.player_signals = std::make_unique<GameCore::Player::Signals>();
    Control::Manager control;
    player.ai_control = &control;
    BT::Manager manager;
    manager.Initialize(&player);
    BT::BehaviorTree tree;
    tree.Initialize(1, manager, false);
    auto& node = tree.editDefinitions().front();
    node = {BT::NODE_SHAPE::NS_LEAF, BT::NODE_TYPE::NT_MAKE_FORMATION, {BT::MakeFormationData{}}};
    auto& data = node.Data.get<BT::MakeFormationData>();
    auto update = [&] { return BT::MakeFormationNode::Update(node.Data, player, tree); };
    check(update() == BT_ERROR);
    tree.AssignOperation(&op);
    auto* tags = manager.EditBlackboard().GetList<String::Basic>(STRING_DATA);
    data.CombatUnitTag.Initialize(tags, int(STRING_DATA), tags->emplace("UNITAI_COMBAT"));
    data.SupportUnitTag.Initialize(tags, int(STRING_DATA), tags->emplace("UNITAI_RANGED"));
    data.NavalUnitTag.Initialize(tags, int(STRING_DATA), tags->emplace("UNITAI_SIEGE"));
    check(tree.UpdateNode(0, player, node, tree.editDecisions()[0]) == BT_RUNNING);
    check(next.m_formationPairs.empty() && team.m_formationPairs.size() == 2);
    check(team.DoesUnitNeedFormation(53, partner, point) && partner == 52 && point == support.GetLocation());
    check(team.DoesUnitNeedFormation(54, partner, point) && partner == 52 && point == civilian.GetLocation());
    check(op.DoesUnitNeedFormation(52, partner, point) && partner == 53 && point == support.GetLocation());
    tags->at(data.SupportUnitTag.Index()) = "MISSING";
    check(update() == BT_SUCCESS && team.m_formationPairs.empty());
    data.CivilianUnitTag.Initialize(tags, int(STRING_DATA), tags->emplace("UNITAI_SIEGE"));
    check(update() == BT_SUCCESS && team.m_formationPairs.size() == 1);
    auto* flags = manager.EditBlackboard().GetList<bool>(BOOL_DATA);
    data.DestroyFormation.Initialize(flags, int(BOOL_DATA), flags->emplace(true));
    movement.formations.at(54).members.push_back(51);
    check(update() == BT_SUCCESS && team.m_formationPairs.size() == 1);
    check(team.MatchUnitsForFormation(GameCore::UnitAITypes{0}, GameCore::UnitAITypes{2},
                                      GameCore::UnitAITypes{-1}, GameCore::UnitAITypes{-1}));
    check(team.m_formationPairs.empty());
    first.SetAiPlanner(nullptr);
    second.SetAiPlanner(nullptr);
    tree.Uninitialize();
    player.ai_control = nullptr;
}

void StoredLists() {
    OperationTeam team;
    const auto& read = team;
    check(!team.HasUnitList(0) && !team.HasUnitListLocation(0));
    check(team.begin() == team.end() && read.begin() == read.end());
    check(team.AddUnitList() == 1);
    for (unsigned i : {0u, 1u}) {
        check(team.HasUnitList(i) && team.HasUnitListLocation(i));
        check(read.GetUnitList(i).empty() && read.GetUnitListLocation(i) == GameCore::PlotCoord::Default());
    }
    check(!team.HasUnitList(2) && !team.HasUnitListLocation(UINT32_MAX));
    team.GetUnitList(2).push_back(99);
    team.GetUnitListLocation(UINT32_MAX) = {1, 2};
    team.GetUnitList(1) = {5, 0x10003, 7};
    team.GetUnitListLocation(1) = {4, 3};
    check(team.AddUnitList() == 2);
    check(read.GetUnitList(2).empty() && !read.GetUnitListLocation(2).IsValid());
    check(&read.GetUnitList(UINT32_MAX) == &team.GetUnitList(0) && read.GetUnitList(0) == GameCore::IdList{99});
    check(&read.GetUnitListLocation(3) == &team.GetUnitListLocation(0));
    check(read.GetUnitListLocation(0) == GameCore::PlotCoord{1, 2});

    team.m_teamMembers = {5, 0x10003, 0x20003, 7, 0x10003};
    team.m_newTeamMembers = team.m_endangeredMembers = {0x10003};
    check(team.end() - team.begin() == 5 && *team.begin() == 5);
    team.RemoveUnit(3);
    check(team.size() == 5);
    team.RemoveUnit(0x10003);
    check(GameCore::IdList(read.begin(), read.end()) == GameCore::IdList{5, 0x20003, 7});
    check(team.GetNewUnits() == GameCore::IdList{0x10003} && team.m_endangeredMembers == team.GetNewUnits());
    check(read.GetUnitList(1) == GameCore::IdList{5, 0x10003, 7});
    check(read.GetUnitListLocation(1) == GameCore::PlotCoord{4, 3});
    OperationTeam copy(team);
    team.GetUnitList(1).clear();
    team.GetUnitListLocation(1).SetInvalid();
    check(copy.GetUnitList(1).size() == 3 && copy.GetUnitListLocation(1).IsValid());
}

void Tick(Simulation::Test::ConstructionFixture& world, GameCore::Player::Instance& player,
          const Definitions& defs) {
    auto list = std::make_unique<TargetList>();
    AiTarget observed;
    list->push_back(observed);
    check(list->size() == 1 && !player.GetTargets().GetTargetList().size());
    list.reset();
    OperationTeam team;
    check(team.UpdateUnits(7, {}, nullptr, true, true) == 0);
    check(team.FindBattleLinesAgainst(noEnemy, "") == 0);
    team.UpdateMovePoints();

    TeamDefinition def;
    auto& req = def.Requirements.emplace_back();
    req.UnitTagHash = int(defs.ranged);
    req.MinUnits = req.MaxUnits = 1;
    team.Initialize(&player, def);
    team.SetTargetPoint({7, 4});
    team.UpdateMovePoints();
    check(team.m_opPositions[0] == Simulation::PlotCoord{7, 4});
    check(team.UpdateUnits(7, {}, nullptr, true, true) == 0 && !team.MeetsMinimumRequirements());
    check(team.GetNeededUnit() == UnitTypes{1});
    auto& roster = *player.EditUnits();
    auto& unit = roster.units.try_emplace(0x10003, 0, 1, 0x10003).first->second;
    unit.health.combat = 15;
    unit.health.damage = 29;
    unit.operations.location = {5, 4};
    unit.controller = 7;
    world.grants.types.resize(3);
    world.grants.types[1].ranged = 30;
    auto& other = roster.units.try_emplace(4, 0, 0, 4).first->second;
    other.controller = 8;
    auto& dying = roster.units.try_emplace(5, 0, 0, 5).first->second;
    dying.operations.delayed_death = true;
    dying.controller = 7;
    // XP2 slot lookup resolves a different generation. It retains both IDs.
    team.m_teamMembers = {0x20003, 4, 5};
    team.AssignToTeam(&unit);
    check(team.UpdateUnits(7, {}, nullptr, true, true) == 56);
    check(team.m_teamMembers == GameCore::IdList{0x20003, unit.id});
    team.m_teamMembers = {9, 4, 5};
    team.AssignToTeam(&unit);
    check(team.UpdateUnits(7, {}, nullptr, true, false) == 28);
    check(team.m_teamMembers == GameCore::IdList{unit.id} && team.GetNewUnits() == team.m_teamMembers);
    check(team.m_perRequirement == std::vector{1} && team.MeetsMinimumRequirements());
    check(team.IsFullStrengfth(nullptr, true) && team.GetNeededUnit() == UnitTypes{-1});
    req.MinUnits = -1;
    req.MinPercentage = .5f;
    req.UnitTagHash = int(defs.melee);
    req.MaxUnits = -1;
    check(team.UpdateUnits(UINT32_MAX, {}, nullptr, true, true) == 28);
    check(team.GetNewUnits().size() == 1 && team.MeetsMinimumRequirements() && team.GetNeededUnit() == UnitTypes{0});
    req.UnitRequirementHash = int(defs.priority);
    req.MinUnits = 2;
    team.UpdateUnits(7, {}, nullptr, true, true);
    check(team.MeetsMinimumRequirements() && team.GetNewUnits().empty() && team.GetNeededUnit() == UnitTypes{-1});
    req.UnitRequirementHash = -1;
    req.UnitTagHash = int(defs.ranged);
    req.MinUnits = 1;
    def.StrengthAdvantage = .5f;
    def.OngoingStrengthAdvantage = 1;
    roster.max_melee = 20;
    FixedPointT<8> strength;
    strength = 18;
    team.UpdateUnits(7, strength, nullptr, true, false);
    check(team.IsReady(&player, false) && !team.IsFullStrengfth(nullptr, false));
    FixedPointT<8> advantage;
    advantage = -5;
    strength.SetRaw(3456);
    check(player.GetMilitaryAI().GetOperationAdvantage(advantage, nullptr, strength).raw == -3456);
    team.SetRallyPoint({2, 4});
    def.SafeRallyPoint = true;
    team.UpdateMovePoints();
    check(team.m_opPositions[0] == Simulation::PlotCoord{2, 4});
    auto& candidate = world.yields.plots.at(world.map.GetPlotIndex(unit.GetLocation()));
    candidate.owner = 0;
    team.UpdateMovePoints();
    check(team.m_opPositions[0] == unit.GetLocation());
    world.grants.types[1].domain = 0;
    world.yields.plots.at(world.map.GetPlotIndex({8, 4})).terrain = 15;
    team.UpdateMovePoints();
    check(team.m_opPositions[0] == Simulation::PlotCoord{8, 4});
    team.m_endangeredMembers = {4};
    team.m_teamTargets.emplace_back();
    team.m_hasEnemiesNear = true;
    check(team.FindBattleLinesAgainst(noEnemy, "Raid") == 0 && !team.HasEnemiesInArea());
    check(team.m_endangeredMembers.empty() && team.m_teamTargets.empty() && !team.GetStrengthAdvantage());
    check(team.m_opPositions[3] == unit.GetLocation() && team.m_opPositions[5] == team.m_opPositions[1]);

    GameCore::AI::Control::Manager control;
    player.ai_control = &control;
    Simulation::NpcUnit view;
    view.controller = unit.controller;
    view.record = &unit;
    control.units.push_back(&view);
    GameCore::AI::Operation::Operation operation;
    operation.m_player = &player;
    operation.editTreeControlId() = unit.controller;
    operation.editOpDefinition().Teams.push_back(def);
    operation.InitializeTeamDefs();
    operation.SetTargetAndRallyPoints({7, 4}, {2, 4});
    operation.UpdateUnits(true, true);
    check(operation.GetCombatStrength() == 28 && !operation.currentCombatStrength());
    check(operation.teams()[0].GetNewUnits() == GameCore::IdList{unit.id});
    operation.UpdateUnits(true, true);
    check(operation.teams()[0].GetNewUnits().empty());

    // A member of a later team stays there. New assignments preserve every team's new list.
    operation.editOpDefinition().Teams.emplace_back();
    operation.editOpDefinition().UpdateTeamPoints = false;
    operation.InitializeTeamDefs();
    auto& first = operation.editTeams()[0];
    auto& second = operation.editTeams()[1];
    second.AssignToTeam(&unit);
    first.m_teamMembers = {999, dying.id};
    other.operations.location = {4, 4};
    other.health.combat = 16;
    other.SetAiController(7);
    Simulation::NpcUnit otherView{.controller = 7, .record = &other};
    Simulation::NpcUnit dyingView{.controller = 7, .record = &dying};
    GameCore::Unit::Instance missing{0, 0, 17};
    Simulation::NpcUnit staleView{.controller = 7, .record = &missing};
    control.units = {&view, &otherView, &dyingView, &staleView};
    operation.editCurrentCombatStrength() = 45;
    operation.UpdateUnits(true, true);
    check(first.m_teamMembers == GameCore::IdList{other.id} && first.GetNewUnits() == first.m_teamMembers);
    check(second.m_teamMembers == GameCore::IdList{unit.id} && second.GetNewUnits() == second.m_teamMembers);
    check(operation.GetCombatStrength() == 44 && !operation.currentCombatStrength());
    auto& dirty = operation.GetAutoArchive().variables[2].dirty;
    dirty = false;
    operation.RemoveUnit(&other);
    check(dirty && other.GetAiController() == UINT32_MAX && otherView.controller == UINT32_MAX);
    check(first.HasUnit(&other) && first.GetNewUnits() == GameCore::IdList{other.id});
    check(second.HasUnit(&unit) && view.controller == 7 && operation.GetCombatStrength() == 44);
    operation.UpdateUnits(true, false);
    check(!first.size() && first.GetNewUnits() == GameCore::IdList{other.id});
    check(operation.GetCombatStrength() == 28 && second.HasUnit(&unit));
    operation.UpdateUnits(true, true);
    check(first.GetNewUnits().empty() && second.GetNewUnits().empty());
    operation.RemoveUnit(&missing);
    check(missing.GetAiController() == UINT32_MAX && staleView.controller == UINT32_MAX);
    control.units = {&view};

    roster.movement.units[unit.id].formation = 23;
    roster.movement.formations[23].members = {unit.id};
    req.ReconsiderUntilReady = true;
    check(team.UpdateUnits(7, {}, nullptr, false, false) == 28);
    check(unit.controller == UINT32_MAX && view.controller == UINT32_MAX && !team.MeetsMinimumRequirements());
    check(!team.UpdateUnits(7, {}, nullptr, false, false) && team.size() == 0);
    check(!team.FindBattleLinesAgainst(noEnemy, "Raid"));
    player.ai_control = nullptr;
}

void BattleLines(Simulation::Test::ConstructionFixture& world, GameCore::Player::Instance& player,
                 GameCore::Unit::Instance& unit) {
    using GameCore::PlotCoord;
    GameCore::Definition::TargetTypeCollection types;
    for (auto* name : {"TARGET_SCRIPT_SUPPLIED", "TARGET_CIVILIAN_UNIT", "TARGET_LOW_PRIORITY_UNIT",
                       "TARGET_HIGH_PRIORITY_UNIT", "TARGET_ENEMY_COMBAT_DISTRICT", "TARGET_ENEMY_PASSIVE_DISTRICT"}) {
        auto row = std::make_unique<GameCore::Definition::TargetType>();
        row->SetTargetType(name);
        row->SetCollectionIndex(types.size());
        types.push_back(std::move(row));
    }
    Targets targets;
    auto* previous = std::exchange(player.external_targets, &targets);
    targets.targetTypes = &types;
    Simulation::Movement::Relations relations{2, {-1}, {-1}, {false}};
    targets.relations = &relations;
    InfluenceMap influence;
    auto& cells = influence.bindMap(world.map);
    cells.resize(world.map.GetPlotCount());
    player.influence_map = &influence;
    auto& grants = world.grants;
    auto& enemies = grants.State(1);
    world.processor.players[1].valid = world.processor.players[1].alive = true;
    auto& enemy = enemies.units.try_emplace(0x1000a, 1, 0, 0x1000a).first->second;
    auto& moving = enemies.movement.units[enemy.GetID()];
    moving.base_moves = 1;
    enemy.health.combat = 15;
    enemy.operations.location = {7, 4};
    auto& actor = player.EditUnits()->movement.units.at(unit.GetID());
    const auto moves = std::exchange(actor.base_moves, 2);
    const int range = std::exchange(unit.range, 1);
    const int damage = std::exchange(unit.health.damage, 70);
    const auto origin = unit.GetLocation();
    auto& list = const_cast<TargetList&>(targets.GetTargetList());
    auto observe = [&](int type, PlotCoord p, unsigned id, int component = 1) {
        AiTarget target;
        target.TargetType = AiTargetType(type);
        target.TargetId.Set(PlayerTypes(1), id, ComponentID::Type(component));
        target.Location = p;
        list.push_back(target);
    };
    TeamDefinition def;
    OperationTeam team;
    team.Initialize(&player, def);
    team.m_teamMembers = {999, unit.GetID(), 5};
    team.SetTargetPoint({9, 4});
    team.SetRallyPoint({4, 4});
    auto scan = [&](PlayerTypes enemyId = noEnemy) { return team.FindBattleLinesAgainst(enemyId, "Raid"); };
    const auto& danger = team.GetEndangeredMembers();
    team.AddEndangeredUnit(42);
    team.AddEndangeredUnit(42);
    check(danger == GameCore::IdList{42, 42});
    observe(0, origin, 8);
    observe(3, {10, 4}, 9);
    check(scan() == 0 && !team.HasEnemiesInArea() && danger.empty());
    observe(2, {6, 4}, 0x2000a);
    check(scan() == 15 && team.HasEnemiesInArea() && team.GetStrengthAdvantage() == 15);
    check(team.GetOpPosition(OPERATION_POINTS{3}) == origin && team.GetOpPosition(OPERATION_POINTS{4}) == origin);
    check(team.m_teamTargets.size() == 1 && team.m_teamTargets[0].TargetId.GetID() == 0x2000a);
    // Recorded location is reachable, but damage uses the enemy's current location and max moves.
    unit.health.damage = 71;
    moving.modifiers.extra_moves = 1;
    check(scan() == 15 && danger.empty());
    cells.at(world.map.GetPlotIndex(origin)) = 1;
    check(scan() == 15 && danger == GameCore::IdList{unit.GetID()});
    unit.health.damage = 70;
    check(scan() == 15 && danger.empty());
    observe(3, {8, 4}, 0x2000a);
    check(scan() == 15 && danger.size() == 1 && team.m_teamTargets.size() == 1);
    check(team.m_teamTargets[0].Location == PlotCoord{6, 4} && team.m_localTeamStrength == 30);
    // An adjacent same-owner occupant protects the member only on its own layer.
    auto& grid = grants.occupants;
    grid.AddUnit({PlayerTypes(0), 5, ComponentID::UNIT}, {4, 4}, 4, world.map);
    check(scan() == 15 && danger.size() == 1);
    check(grid.RemoveUnit({PlayerTypes(0), 4, ComponentID::UNIT}, {7, 4}, 3) == 3);
    grid.AddUnit({PlayerTypes(0), 4, ComponentID::UNIT}, {4, 4}, 3, world.map);
    check(scan() == 15 && danger.empty());
    check(grid.RemoveUnit({PlayerTypes(0), 4, ComponentID::UNIT}, {4, 4}, 3) == 3);
    check(grid.RemoveUnit({PlayerTypes(0), 5, ComponentID::UNIT}, {4, 4}, 4) == 4);
    grid.AddUnit({PlayerTypes(0), 4, ComponentID::UNIT}, {7, 4}, 3, world.map);
    cells.at(world.map.GetPlotIndex(origin)) = -1;
    moving.modifiers.extra_moves = 0;
    enemy.range = 2;
    unit.health.damage = 71;
    check(scan() == 15 && danger.size() == 1);
    observe(1, {8, 4}, 19);
    check(scan() == 15 && team.m_teamTargets.size() == 2 && team.m_teamTargets.back().TargetId.GetID() == 19);
    check(team.GetOpPosition(OPERATION_POINTS{4}) == PlotCoord{6, 4});
    actor.base_moves = 0;
    check(!scan() && !team.HasEnemiesInArea() && team.GetOpPosition(OPERATION_POINTS{4}) == PlotCoord{6, 4});
    list.clear();
    // Both recorded coordinates have negative axial x. XP2 divides 0xfffffffd by 2 unsigned.
    observe(1, {0, 4}, 18);
    observe(1, {1, 4}, 19);
    actor.base_moves = 3;
    check(!scan() && team.HasEnemiesInArea());
    check(team.GetOpPosition(OPERATION_POINTS{4}) == PlotCoord{-1073741821, 4});
    actor.base_moves = 2;
    list.clear();
    observe(3, {6, 4}, 0x2000a);

    auto& support = player.EditUnits()->units.at(4);
    support.health.combat = 0;
    auto& movement = player.EditUnits()->movement;
    movement.units.at(4).base_moves = 3;
    movement.units.at(4).formation = 24;
    movement.formations[24].members = {4};
    enemy.range = 3;
    team.m_teamMembers.push_back(4);
    auto& count = grants.layer_zero_counts[world.map.GetPlotIndex(support.GetLocation())];
    count = 1;
    check(scan() == 15 && danger == GameCore::IdList{unit.GetID(), 4});
    count = 2;
    check(scan() == 15 && danger == GameCore::IdList{unit.GetID()});
    count = 1;
    movement.formations.at(24).members.push_back(5);
    check(scan() == 15 && danger == GameCore::IdList{unit.GetID()});
    grants.layer_zero_counts.erase(world.map.GetPlotIndex(support.GetLocation()));
    movement.formations.Destroy(movement.formations.Find(24));
    movement.units.at(4).formation.reset();
    support.health.combat = 16;
    team.m_teamMembers.pop_back();

    list.clear();
    auto& rows = const_cast<GameCore::Definition::District_XP2Collection&>(
        GameCore::Definitions::GetDistrict_XP2Definitions());
    auto districtRow = std::make_unique<GameCore::Definition::District_XP2>();
    districtRow->SetDistrictType("DISTRICT_ENCAMPMENT");
    districtRow->SetAttackRange(2);
    std::array<Simulation::ZoningDefinition, 1> defs{};
    defs[0].hash = districtRow->GetDistrictTypeHash();
    rows.push_back(std::move(districtRow));
    Simulation::DistrictConstruction::World sites{world.world, defs};
    GameCore::Player::Districts roster{};
    roster.sites = &sites;
    sites.players[1] = &roster;
    world.game.players[1].districts = &roster;
    auto& city = world.cities.players[1].cities.try_emplace(77, Simulation::WorkerCityID{1, 77},
                                                          enemies.religion).first->second;
    Simulation::PlotYield::DistrictState state{0, true};
    Simulation::DistrictWork district{state, world.map.GetPlotIndex(7, 4)};
    district.SetCity(city);
    world.yields.plots.at(district.plot).owner = 1;
    GameCore::District::Combat defenses;
    defenses.hit_points = 100;
    district.defenses = &defenses;
    roster.districts.emplace(10, &district);
    Simulation::CityDefenses cityDefense{.urban_defenses = 50, .max_ranged_strength_trained = 15};
    sites.city_defenses = [&](const auto& record) { check(&record == &city); return cityDefense; };
    observe(4, {8, 4}, 10, 3);
    check(scan() == 15 && danger.size() == 1);
    city.turn.combat.attack_range_modifier = -1;
    check(scan() == 15 && danger.empty());
    defenses.outer_damage = 50;
    observe(5, {7, 4}, 11, 3);
    check(!scan() && danger.empty() && team.HasEnemiesInArea() && team.m_teamTargets.size() == 2);
    world.game.players[1].districts = nullptr;

    list.clear();
    auto& diplomacy = player.roster->player.world.diplomacy;
    diplomacy[1].enforce_borders = true;
    for (int i = 7; i <= 9; ++i) world.yields.plots.at(world.map.GetPlotIndex(i, 4)).owner = 1;
    auto projection = [&] {
        check(!scan(PlayerTypes{1}));
        return team.GetOpPosition(OPERATION_POINTS{5});
    };
    check(projection() == PlotCoord{6, 4});
    relations.war_types[0] = 0;
    check(projection() == PlotCoord{9, 4});
    relations.war_types[0] = -1;
    relations.alliance_types[0] = 0;
    check(projection() == PlotCoord{9, 4});
    relations.alliance_types[0] = -1;
    GameCore::Player::Diplomacy local;
    diplomacy[0].relations = &local;
    local.open_borders_from[1] = 1;
    check(projection() == PlotCoord{9, 4});
    local.open_borders_from[1] = 0;
    diplomacy[1].enforce_borders = false;
    check(projection() == PlotCoord{9, 4});
    diplomacy[1].enforce_borders = true;
    team.SetTargetPoint({8, 6});
    team.SetRallyPoint({5, 4});
    world.yields.plots.at(world.map.GetPlotIndex(8, 6)).owner = 1;
    check(projection() == PlotCoord{7, 6});
    team.SetRallyPoint({8, 6});
    check(projection() == PlotCoord{8, 6});
    diplomacy[0].relations = nullptr;
    diplomacy[1].enforce_borders = false;
    actor.base_moves = moves;
    unit.range = range;
    unit.health.damage = damage;
    player.influence_map = nullptr;
    player.external_targets = previous;
}

void Reachability(Planning::Instance& planner, Simulation::Test::ConstructionFixture& world,
                  GameCore::Unit::Instance& unit, std::vector<Simulation::Movement::Plot>& plots) {
    Targets targets;
    auto& actor = world.grants.players.at(unit.GetOwner()).movement.units.at(unit.GetID());
    actor.base_moves = 2;
    unit.range = 0;
    planner.Initialize(&unit, targets, 2);
    check(planner.IsUnit(unit.GetID()) && !planner.IsUnit(unit.GetID() ^ 0x10000u));
    planner.Reinitialize(targets, 1);
    check(!planner.size() && planner.begin() == planner.end());
    auto& blocked = plots.at(world.map.GetPlotIndex({6, 4}));
    blocked.impassable = true;
    planner.Execute();
    check(!planner.CanReach({6, 4}, 2, false, 0, nullptr));
    check(planner.CanReach({8, 4}, 2, false, 0, nullptr));
    check(!planner.CanReach({8, 4}, 1, false, 0, nullptr));
    unsigned turns = 77;
    auto left = Q8::FromRaw(91);
    check(!planner.TurnsTo({6, 4}, turns, left) && turns == 77 && left.raw == 91);
    blocked.impassable = false;
    blocked.terrain_cost = 2;
    planner.Reinitialize(targets, 0);
    planner.Execute();
    check(planner.TurnsTo({6, 4}, turns, left) && turns == 1 && !left.raw);
    blocked.terrain_cost = 1;
    planner.Reinitialize(targets, 0);
    planner.Execute();
    check(planner.TurnsTo({6, 4}, turns, left) && turns == 1 && left.raw == 256);
    check(planner.begin()->ReachablePosition == unit.GetLocation() && planner.end() - planner.begin() == 61);

    planner.Reinitialize(targets, 1);
    unit.operations.delayed_death = true;
    planner.Execute();
    unit.operations.delayed_death = false;
    actor.domain = 1;
    planner.Execute();
    actor.domain = 2;
    const auto link = std::exchange(actor.formation, std::nullopt);
    planner.Execute();
    actor.formation = link;
    check(!planner.size());
    planner.AddReachablePosition({6, 4}, unit.GetLocation(), 1, Q8{1}, true);
    planner.AddReachablePosition(Simulation::PlotCoord::Default(), unit.GetLocation(), 1, Q8{1}, false);
    check(!planner.size());
    auto add = [&](Simulation::PlotCoord p, unsigned turn, int raw) {
        planner.AddReachablePosition(p, unit.GetLocation(), turn, Q8::FromRaw(raw), false);
    };
    add({7, 4}, 2, 100);
    add({7, 4}, 1, 1);
    add({7, 4}, 2, 300);
    add({7, 4}, 1, -1);
    check(planner.size() == 1 && planner.TurnsTo({7, 4}, turns, left) && turns == 1 && left.raw == 1);
    add({7, 4}, 1, 7);
    check(planner.TurnsTo({7, 4}, turns, left) && turns == 1 && left.raw == 7);
    auto source = *planner.begin();
    Planning::Instance::MoveInformation moved(std::move(source));
    check(moved.ReachablePosition == Simulation::PlotCoord{7, 4} && moved.NumTurns == turns &&
          moved.MovesRemaining.raw == left.raw && source.ReachablePosition == moved.ReachablePosition);
    add({8, 4}, 1, 1);
    add({5, 4}, 1, 0);
    auto output = Simulation::PlotCoord::Default();
    check(!planner.CanReach({5, 4}, 1, true, 0, &output) && !output.IsValid());
    check(!planner.CanReach({6, 4}, 1, true, 1, &output) && !output.IsValid());
    check(planner.CanReach({6, 4}, 1, false, 1, &output) && output == unit.GetLocation());
    check(planner.CanReach({6, 4}, 1, true, 2, &output) && output == Simulation::PlotCoord{8, 4});
    check(planner.CanReach({7, 4}, 1, true, 0, &output) && output == Simulation::PlotCoord{7, 4});
    auto& grid = world.grants.occupants;
    check(grid.RemoveUnit({PlayerTypes(actor.owner), 4, ComponentID::UNIT}, {7, 4}, 3) == 3);
    grid.AddUnit({PlayerTypes(actor.owner), 4, ComponentID::UNIT}, {7, 4}, 4, world.map);
    check(planner.CanReach({6, 4}, 1, true, 1, &output) && output == Simulation::PlotCoord{7, 4});

    planner.Reinitialize(targets, 1);
    for (unsigned i = 0; i < 61; ++i) add(world.map.GetPlotXY(i), 2, 7);
    add(world.map.GetPlotXY(0), 1, 256);
    add(world.map.GetPlotXY(61), 1, 256);
    check(planner.size() == 61 && planner.TurnsTo(world.map.GetPlotXY(0), turns, left) && turns == 2);
    check(!planner.TurnsTo(world.map.GetPlotXY(61), turns, left));

    AiTarget near;
    near.Location = {9, 4};
    near.TargetType = AiTargetType{0};
    auto far = near;
    far.Location = {10, 4};
    auto& list = const_cast<TargetList&>(targets.GetTargetList());
    list.push_back(far);
    list.push_back(near);
    check(targets.begin()->Location == far.Location && targets.end() - targets.begin() == 2);
    planner.Reinitialize(targets, 1);
    check(planner.GetPotentialTargets().size() == 1 && !planner.size());
    unit.range = 1;
    planner.Reinitialize(targets, 1);
    check(planner.GetPotentialTargets().size() == 2);
}

void AttackPositions(Planning::Instance& planner, Simulation::Test::ConstructionFixture& world,
                     GameCore::Unit::Instance& unit, std::vector<Simulation::Movement::Plot>& plots) {
    using Simulation::PlotCoord;
    const auto origin = unit.GetLocation();
    const PlotCoord near{6, 4}, far{7, 4};
    auto& actor = world.grants.players.at(unit.GetOwner()).movement.units.at(unit.GetID());
    actor.combat = 12;
    auto& enemy = world.grants.State(1);
    world.game.processor.players[1].valid = true;
    auto& defender = enemy.units.try_emplace(8, 1, 0, 8).first->second;
    defender.operations.location = far;
    enemy.movement.units[8].owner = 1;
    GameCore::Game::DiplomaticRelations diplomacy(2);
    Simulation::DistrictConstruction::World districts{world.world, {}};
    GameCore::Player::Districts roster{};
    districts.players[1] = &roster;
    Simulation::PlotYield::DistrictState state{0};
    Simulation::DistrictWork district{state, int(world.map.GetPlotIndex(far))};
    planner.bindCombat(diplomacy, districts);

    GameCore::Definition::TargetTypeCollection types;
    Targets targets, empty;
    targets.targetTypes = &types;
    auto& list = const_cast<TargetList&>(targets.GetTargetList());
    auto add = [&](const char* name, unsigned id) {
        auto row = std::make_unique<GameCore::Definition::TargetType>();
        row->SetTargetType(name);
        row->SetCollectionIndex(types.size());
        AiTarget target;
        target.Location = far;
        target.TargetId.Set(GameCore::PlayerTypes(1), id);
        target.TargetType = AiTargetType(types.size());
        types.push_back(std::move(row));
        list.push_back(target);
    };
    add("TARGET_SCRIPT_SUPPLIED", 8);
    add("TARGET_CIVILIAN_UNIT", 8);
    add("TARGET_RELIGIOUS_CIVILIAN", 8);
    add("TARGET_TRADER", 8);
    add("TARGET_HIGH_PRIORITY_UNIT", 8);
    add("TARGET_ENEMY_COMBAT_DISTRICT", 9);
    auto prepare = [&](int range) {
        unit.range = range;
        planner.Initialize(&unit, empty, 2);
        planner.Execute();
        planner.Reinitialize(targets, 2);
        check(planner.GetPotentialTargets().size() == 6 && !planner.size());
    };
    auto candidate = [&](PlotCoord pos, PlotCoord parent, unsigned turn, int raw) {
        planner.AddReachablePosition(pos, parent, turn, Q8::FromRaw(raw), true);
        check(!planner.size());
    };
    const auto& results = planner.GetPotentialTargets();
    unit.range = 0;
    planner.Initialize(&unit, targets, 2);
    planner.Execute();
    check(planner.size() && results.size() == 6 && results[4].NumAttackPositions > 0);
    planner.Reinitialize(targets, 2);
    candidate(near, origin, 1, 1);
    check(!results[4].NumAttackPositions);
    world.grants.occupants.AddUnit({PlayerTypes(1), 8, ComponentID::UNIT}, far, 3, world.map);
    candidate(near, origin, 1, 0);
    check(!results[4].NumAttackPositions);
    check(world.grants.occupants.RemoveUnit({PlayerTypes(1), 8, ComponentID::UNIT}, far, 3) == 3);
    candidate(near, origin, 1, 0);
    check(results[4].NumAttackPositions == 1 && results[4].AttackPositions[0] == near && results[4].AttackTurn[0] == 2);
    candidate(far, near, 1, 0);
    check(results[4].NumAttackPositions == 1 && results[4].AttackTurn[0] == 2);
    check(!results[0].NumAttackPositions && !results[2].NumAttackPositions && !results[5].NumAttackPositions);

    diplomacy.war_types.at(diplomacy.index(0, 1)) = 0;
    roster.districts.emplace(9, &district);
    defender.operations.delayed_death = true;
    candidate(far, {7, 3}, 2, 0);
    check(results[4].NumAttackPositions == 1 && results[5].NumAttackPositions == 1);
    defender.operations.delayed_death = false;
    candidate(far, {7, 3}, 2, 0);
    check(results[2].NumAttackPositions == 1 && results[2].AttackTurn[0] == 2);
    check(results[2].AttackPositions[0] == PlotCoord{7, 3});
    diplomacy.war_types.at(diplomacy.index(0, 1)) = -1;
    actor.combat = 0;
    actor.religious_strength = 20;
    prepare(0);
    candidate(far, near, 1, 0);
    check(results[2].NumAttackPositions == 1 && !results[4].NumAttackPositions && !results[5].NumAttackPositions);

    actor.combat = 12;
    actor.religious_strength = 0;
    prepare(2);
    GameCore::Map::Player::Visibility::Manager visibility(world.game);
    GameCore::Unit::Sight::Manager sight{world.grants, world.yields, visibility};
    world.grants.unit_sight = &sight;
    unit.sight = 2;
    candidate(origin, origin, 1, 256);
    check(!results[4].NumAttackPositions);
    unit.vision.plots.emplace_back(world.map.GetPlotIndex(far), 2);
    candidate(origin, origin, 1, 256);
    check(results[4].NumAttackPositions == 1 && results[4].AttackTurn[0] == 1);
    check(!results[1].NumAttackPositions && !results[2].NumAttackPositions && !results[3].NumAttackPositions);
    candidate(near, origin, 1, 256);
    check(results[4].AttackTurn[1] == 2);
    candidate(far, near, 1, 0);
    check(results[1].AttackPositions[0] == near && results[1].AttackTurn[0] == 1);
    check(results[4].AttackPositions[2] == far && results[4].AttackTurn[2] == 2);
    check(!results[4].ExpectedDamage[2] && !results[4].ExpectedSelfDamage[2] &&
          !results[4].ExpectedReturnDamage[2] && !results[4].ExpectedTargetReturnDamage[2] && !results[4].IsKillAttack[2]);
    for (int i = 0; i < 6; ++i) candidate(world.map.GetAdjacentPlot(far, i)->location, far, 1, 256);
    check(results[4].NumAttackPositions == 6 && results[5].NumAttackPositions == 6);
    auto attack = results[4];
    attack.ExpectedDamage[0] = 74;
    attack.ExpectedSelfDamage[1] = 11;
    attack.ExpectedReturnDamage[2] = 3;
    attack.ExpectedTargetReturnDamage[4] = 1;
    attack.IsKillAttack[5] = true;
    Planning::Instance::TargetInformation moved(std::move(attack));
    check(moved.TargetId == results[4].TargetId && moved.TargetType == results[4].TargetType &&
          moved.TargetLocation == far && moved.NumAttackPositions == 6 &&
          std::ranges::equal(moved.AttackPositions, results[4].AttackPositions) &&
          std::ranges::equal(moved.AttackTurn, results[4].AttackTurn) && moved.ExpectedDamage[0] == 74 &&
          moved.ExpectedSelfDamage[1] == 11 && moved.ExpectedReturnDamage[2] == 3 &&
          moved.ExpectedTargetReturnDamage[4] == 1 && moved.IsKillAttack[5] && attack.IsKillAttack[5]);
    unit.attack_after_moving = true;
    prepare(2);
    candidate(near, origin, 1, -1);
    check(results[4].NumAttackPositions == 1 && results[4].AttackTurn[0] == 1);
    auto& water = plots.at(world.map.GetPlotIndex(far));
    water.water = water.has_city_attributes = true;
    water.city_domains = Simulation::Movement::Plot::GetDomainMask(actor.domain);
    candidate(far, near, 1, 0);
    check(!results[1].NumAttackPositions && results[4].NumAttackPositions == 1);
    world.grants.unit_sight = nullptr;
}

void OperationNodes(Simulation::Test::ConstructionFixture& world, GameCore::Player::Instance& player) {
    namespace BT = GameCore::AI::BehaviorTree;
    using enum BT::ACTION_STATE;
    using enum BT::DataTypes;
    using enum BT::NODE_TYPE;
    using enum BT::NODE_SHAPE;
    static_assert(sizeof(BT::OperationChangeTargetData) == 0x58);
    static_assert(sizeof(Planning::Instance::MoveInformation) == 0x10);
    GameCore::Definition::TargetTypeCollection types;
    auto row = std::make_unique<GameCore::Definition::TargetType>();
    row->SetTargetType("TARGET_SCRIPT_SUPPLIED");
    row->SetCollectionIndex(0);
    types.push_back(std::move(row));
    player.external_targets->targetTypes = &types;
    player.player_signals = std::make_unique<GameCore::Player::Signals>();
    Control::Manager control;
    player.ai_control = &control;
    BT::Manager manager;
    manager.Initialize(&player);
    player.behavior_trees = &manager;
    BT::BehaviorTree::InitializeUpdateFunctions();
    BT::BehaviorTree tree;
    tree.Initialize(1, manager, false);
    tree.MakeTemporary();
    world.gameplay.Initialize(321);
    auto& def = tree.editDefinitions().front();
    def = {NS_DECISION, NT_OPERATION_IS_READY, {}};
    auto ready = [&] { return BT::OperationIsReadyNode::Update(def.Data, BT_DEFERRED, true, player, tree); };
    check(ready() == BT_ERROR);
    BT::OperationIsReadyNode::Execute(def.Data, tree, manager, player);
    auto& op = player.GetMilitaryAI().install(0x10009, player);
    tree.AssignOperation(&op);
    check(op.MeetsMinimumRequirements() && ready() == BT_SUCCESS);
    op.editTeams().assign(2, {});
    op.editTeams()[0].m_isReady = true;
    check(ready() == BT_FAILURE);
    op.ForceReadiness();
    check(tree.Update(tree.GetRequestPriority()) && tree.GetActionState() == BT_SUCCESS && tree.actionsTaken());
    BT::OperationIsReadyNode::Execute(def.Data, tree, manager, player);
    check(op.forceReady() && !op.teams()[1].m_isReady);
    tree.Reset(tree.GetRequestPriority(), true);

    def = {NS_LEAF, NT_OPERATION_CHANGE_TARGET, {BT::OperationChangeTargetData{}}};
    auto& state = def.Data.get<BT::OperationChangeTargetData>();
    auto bind = [&]<class T>(BT::SharedData<T>& handle, BT::DataTypes kind, BT::StoredValue<T> value) {
        auto* list = manager.EditBlackboard().GetList<T>(kind);
        handle.Initialize(list, int(kind), list->emplace(value));
    };
    auto update = [&] { return BT::OperationChangeTarget::Update(def.Data, player, tree); };
    state.Fighting = state.SwapTarget = true;
    check(!op.HasBackupTarget() && update() == BT_FAILURE && !state.Fighting && !state.SwapTarget);
    op.editBackupTarget().Location = {7, 4};
    op.editBackupTarget().TargetType = AiTargetType{0};
    check(!op.HasBackupTarget() && update() == BT_FAILURE);
    op.editBackupTarget().TargetType = AiTargetType{-1};
    check(op.HasBackupTarget() && update() == BT_SUCCESS && state.SwapTarget);
    check(op.GetTargetPoint() == Simulation::PlotCoord{7, 4});
    op.editTarget().TargetType = op.editBackupTarget().TargetType = AiTargetType{0};
    op.editBackupTarget().Location = {6, 3};
    bind(state.FailOnInvalid, BOOL_DATA, true);
    check(!op.MeetsMinimumRequirements() && update() == BT_FAILURE && !state.SwapTarget);
    bind(state.AlwaysSwap, BOOL_DATA, true);
    check(tree.Update(tree.GetRequestPriority()) && tree.GetActionState() == BT_SUCCESS && state.SwapTarget);
    check(op.GetTargetPoint() == Simulation::PlotCoord{6, 3});
    op.editBackupTarget().Location = {8, 5};
    BT::OperationChangeTarget::Execute(def.Data, tree, manager, player);
    check(op.GetTargetPoint() == Simulation::PlotCoord{6, 3} && state.SwapTarget);
    op.editBackupTarget().Location.SetInvalid();
    op.editTeams()[0].m_isAtMinimums = true;
    check(!op.MeetsMinimumRequirements());
    op.editTeams()[1].m_isAtMinimums = true;
    check(op.MeetsMinimumRequirements() && update() == BT_SUCCESS && !state.SwapTarget);
    player.EditUnits()->max_melee = 20;
    op.editTargetStrength() = 50;
    op.editOpStrength() = 29;
    check(update() == BT_FAILURE);
    op.editOpStrength() = 30;
    check(update() == BT_SUCCESS);
    bind(state.StrengthForFailure, FIXED_POINT_DATA, Q8::FromRaw(-1));
    op.editOpStrength() = 48;
    check(update() == BT_FAILURE);
    op.editOpStrength() = 49;
    check(update() == BT_SUCCESS);
    bind(state.StrengthWithBackup, FIXED_POINT_DATA, Q8::FromRaw(128));
    op.editBackupTarget().Location = {8, 5};
    op.editOpStrength() = 60;
    manager.EditBlackboard().GetList<bool>(BOOL_DATA)->at(state.AlwaysSwap.Index()) = false;
    check(update() == BT_SUCCESS && !state.SwapTarget);
    op.editOpStrength() = 59;
    check(update() == BT_SUCCESS && state.SwapTarget && op.GetTargetPoint() == Simulation::PlotCoord{8, 5});

    auto& teams = op.GetAutoArchive().variables[2];
    teams.dirty = false;
    op.editTargetStrength() = 0;
    check(update() == BT_SUCCESS && !teams.dirty);
    op.editTargetStrength() = 50;
    bind(state.RequiredAiTag, STRING_DATA, "UNITAI_UNKNOWN");
    op.editTeams()[0].m_teamMembers = {9999, 4};
    check(update() == BT_FAILURE && !state.SwapTarget && teams.dirty);
    manager.EditBlackboard().GetList<String::Basic>(STRING_DATA)->at(state.RequiredAiTag.Index()) = "UNITAI_RANGED";
    check(update() == BT_FAILURE);
    auto& unit = player.EditUnits()->units.at(0x10003);
    check(!unit.GetAiPlanner());
    check(&std::as_const(player).GetGrandStrategicAI().GetUnitProduction() ==
          &player.GetGrandStrategicAI().GetUnitProduction());
    op.editTeams()[1].m_teamMembers = {unit.id};
    op.editBackupTarget().Location.SetInvalid();
    check(update() == BT_SUCCESS);
    op.editOpStrength() = 0;
    check(update() == BT_FAILURE);
    {
        Planning::Instance planner;
        planner.Execute();
        check(!planner.GetUnit() && !planner.HasPotentialKill() && planner.GetsCombatInfo() && !planner.size());
        Planning::Instance::MoveInformation move;
        check(!move.ReachablePosition.IsValid() && !move.MovesRemaining.raw);
        unit.SetAiPlanner(&planner);
        check(unit.GetAiPlanner() == &planner && update() == BT_FAILURE);
        auto& roster = world.grants.players.at(unit.GetOwner());
        auto& movement = roster.movement;
        auto& actor = movement.units.at(unit.GetID());
        actor.owner = unit.GetOwner();
        actor.type = unit.GetType();
        actor.layer = 3;
        actor.domain = 2;
        actor.base_moves = world.map.GetPlotDistance(unit.GetLocation(), op.GetTargetPoint());
        auto& group = movement.formations.at(*actor.formation);
        group.owner = actor.owner;
        group.domain = actor.domain;
        group.location = unit.GetLocation();
        auto& blocker = movement.units[4];
        blocker.owner = actor.owner;
        blocker.type = roster.units.at(4).GetType();
        auto& grid = world.grants.occupants;
        grid.AddUnit({PlayerTypes(actor.owner), unit.GetID(), ComponentID::UNIT}, unit.GetLocation(), 3, world.map);
        grid.AddUnit({PlayerTypes(blocker.owner), 4, ComponentID::UNIT}, {7, 4}, 3, world.map);
        GameCore::Rules::Players::Shared::Instance rules{world.map, group, movement.units, actor.owner, 3};
        rules.players[actor.owner].player = &movement;
        rules.players[actor.owner].alive = true;
        rules.players[actor.owner].valid = true;
        rules.definitions[actor.type].formation_class_hash = 7;
        rules.definitions[blocker.type].formation_class_hash = 7;
        GameCore::Formation::Movement pool{{false, true}};
        pool.Initialize(world.map);
        GameCore::Map::Player::Visibility::Instance visibility;
        visibility.Initialize(nullptr, actor.owner, world.map.GetGridWidth(), world.map.GetGridHeight(), true, false);
        std::vector<Simulation::Movement::Plot> plots(world.map.GetPlotCount());
        for (unsigned i = 0; i < plots.size(); ++i) {
            plots[i].location = world.map.GetPlotXY(i);
            plots[i].terrain_cost = 1;
            visibility.SetGroupRevealed(Simulation::Visibility::combined, i, true);
            visibility.SetGroupVisibilityCount(Simulation::Visibility::combined, i, 1);
        }
        planner.bindPlacement(unit, world.grants, rules, plots);
        planner.bindSearch(pool, visibility, {1, 2, 1, 2});
        planner.Initialize(&unit, player.GetTargets(), 1);
        check(planner.GetUnit() == &unit && unit.GetLocation() == Simulation::PlotCoord{5, 4});
        planner.Execute();
        auto output = Simulation::PlotCoord::Default();
        check(!planner.CanReach(op.GetTargetPoint(), 1, true, 0, &output) && !output.IsValid());
        check(planner.CanReach(op.GetTargetPoint(), 1, false, 0, &output) && output == op.GetTargetPoint());
        check(update() == BT_FAILURE);
        actor.modifiers.extra_moves = 1;
        planner.Initialize(&unit, player.GetTargets(), 1);
        planner.Reinitialize(player.GetTargets(), 3);
        planner.Execute();
        check(update() == BT_SUCCESS && !state.SwapTarget && !state.Fighting);
        auto& finder = *pool.finders.front();
        check(!finder.GetScratchPointer1() && finder.GetInfo() == 0x915 && finder.max_turns == 1);
        actor.modifiers.extra_moves = 0;
        BattleLines(world, player, unit);
        Planning::Instance twoTurns;
        twoTurns.bindPlacement(unit, world.grants, rules, plots);
        twoTurns.bindSearch(pool, visibility, {1, 2, 1, 2});
        Reachability(twoTurns, world, unit, plots);
        AttackPositions(twoTurns, world, unit, plots);
        unit.SetAiPlanner(nullptr);
    }
    tree.Uninitialize();
    check(world.gameplay.GetCallCount() == 0 && world.gameplay.GetSeed() == 321);
    player.behavior_trees = nullptr;
    player.ai_control = nullptr;
    player.external_targets->targetTypes = nullptr;
}
} // namespace

int main() {
    struct RestoreGame {
        GameCore::Game::Instance* saved = GameCore::Context::Globals::GetGame();
        ~RestoreGame() { GameCore::Context::Globals::ms_pkCurrentGame = saved; }
    } restore;
    Definitions defs;
    GameCore::Game::Instance game;
    RoleCache(defs, game);
    Simulation::Test::ConstructionFixture world;
    world.game.grants = &world.grants;
    world.cities.BindPlotYields(world.yields);
    Simulation::CityTransfer::World transfers{world.cities};
    Simulation::CityTransfer::Player owner{transfers, 0};
    Simulation::CityTransfer::Roster roster{owner};
    auto& player = world.game.players[0];
    player.game = &world.game;
    player.id = 0;
    GameCore::Player::Congress voter;
    auto stats = GameCore::Player::Stats::Construct(roster.grants, voter);
    roster.grants.statistics = &stats;
    Military military;
    player.military_ai = &military;
    military.bind(player);
    Targets targets;
    player.external_targets = &targets;
    GrandStrategic strategic;
    player.grand_strategic_ai = &strategic;
    auto& production = player.GetGrandStrategicAI().GetUnitProduction();
    production.Initialize(&player);
    Selection(production, defs);
    StoredLists();
    Tick(world, player, defs);
    OperationNodes(world, player);
    FormationMatching(world, player, defs);
    Recruitment(world, player, defs);
    production.Uninitialize();
}
