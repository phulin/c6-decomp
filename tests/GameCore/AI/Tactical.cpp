#include "GameCore/AI/Tactical.hpp"

// XP2 test 0x2195480 Tactical::Write
// XP2 test 0x2195510 Tactical::Read
// XP2 test 0x2196310 Tactical::AddPlayerAgenda
// XP2 test 0x2196920 Tactical::PlotBarbarianCampMoves
// XP2 test 0x2196b40 Tactical::PlotCivilianAttackMoves
// XP2 test 0x2196d80 Tactical::PlotAttackUnitMoves
// XP2 test 0x2197260 Tactical::PlotChaseTargetMoves
// XP2 test 0x2197290 Tactical::PlotCoastalRaids
// XP2 test 0x21975e0 Tactical::PlotCampDefenseMoves
// XP2 test 0x21977f0 Tactical::PlotGoodyHutMoves
// XP2 test 0x2197a00 Tactical::PlotHealMoves
// XP2 test 0x2197c00 Tactical::PlotMakeFormationMoves
// XP2 test 0x2197f40 Tactical::PlotPillageMoves
// XP2 test 0x2198100 Tactical::PlotPlunderTrader
// XP2 test 0x21987b0 Tactical::PlotWanderMoves
// XP2 test 0x2198bd0 Tactical::PlotWanderNearCampMoves
// XP2 test 0x21991a0 Tactical::PlotWanderNearCityMoves
// XP2 test 0x21998f0 Tactical::PlotAttackDistrictMoves
// XP2 test 0x2199cf0 Tactical::PlotAirAssaultMoves
// XP2 test 0x219a1e0 Tactical::PlotAirDeployMoves
// XP2 test 0x219a540 Tactical::PlotAirRebaseMoves
// XP2 test 0x219aba0 Tactical::PlotLeaderFormationMoves
// XP2 test 0x219b040 Tactical::PlotSupportFormationMoves
// XP2 test 0x219b860 Tactical::PlotBarbarianRampageMoves
// XP2 test 0x219bdc0 Tactical::PlotZombieHordeMoves
// XP2 test 0x219c3c0 Tactical::FindUnitsInStrikingDistance
// XP2 test 0x219c720 Tactical::FindClosestUnit
// XP2 test 0x219c9d0 Tactical::ExecuteMoveToPlot
// XP2 test 0x219ca30 Tactical::ExecuteAttack
// XP2 test 0x219d260 Tactical::MoveToEmptySpaceNearTarget
// XP2 test 0x219d470 Tactical::ExecuteCampDefense
// XP2 test 0x219f0f0 Tactical::ExecuteChaseTargetMoves
// XP2 test 0x219f320 Tactical::ExecuteCivilianAttack
// XP2 test 0x219f5d0 Tactical::ExecuteCoastalRaids
// XP2 test 0x219f750 Tactical::ExecuteHealMoves
// XP2 test 0x219fa50 Tactical::ExecuteLeaderFormationMoves
// XP2 test 0x219fcb0 Tactical::ExecuteMakeFormationMoves
// XP2 test 0x219fff0 Tactical::ExecutePillage
// XP2 test 0x21a0300 Tactical::ExecutePlunder
// XP2 test 0x21a0b40 Tactical::FindNearbyTarget
// XP2 test 0x21a1020 Tactical::EstimateDamageToTarget

#include "ConstructionFixture.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/TacticalAiRecruiter.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Player/EventManager.hpp"
#include <algorithm>
#include <source_location>

namespace GameCore::AI {

struct TacticalRecruitmentTest {
    static void check(bool ok, std::source_location at = std::source_location::current()) {
        if (!ok) throw std::runtime_error("tactical recruitment check at " + std::to_string(at.line()));
    }

    static void records() {
        TacticalUnit unit;
        check(unit.GetID() == 0 && unit.GetUnitType() == UnitTypes{-1} && unit.GetMovesToTarget() == -1);
        check(!unit.GetTarget() && !unit.GetAuxIntData() && !unit.GetExpectedSelfDamage() &&
              !unit.GetExpectedTargetDamage());
        unit.SetID(-27);
        unit.SetAuxIntData(41);
        unit.SetUnitType(UnitTypes{7});
        unit.SetMovesToTarget(3);
        TacticalUnit copy(unit);
        unit.SetID(19);
        TacticalUnit moved(std::move(copy));
        check(copy.GetID() == -27 && moved.GetID() == -27 && moved.GetAuxIntData() == 41 &&
              moved.GetUnitType() == UnitTypes{7} && moved.GetMovesToTarget() == 3);
        TacticalUnit near;
        check(near < unit && !(unit < near) && !(unit < moved) && !(moved < unit));
        TacticalUnit order[]{unit, near, moved};
        std::stable_sort(std::begin(order), std::end(order));
        check(order[0].GetID() == 0 && order[1].GetID() == 19 && order[2].GetID() == -27);
    }

    static void run() {
        Simulation::Test::ConstructionFixture world;
        struct RestoreContext {
            Context::Instance* previous = Context::Globals::GetContext();
            ~RestoreContext() { Context::Globals::ms_pkCurrentContext = previous; }
        } restore;
        Simulation::Test::DefinitionContext context(world.game);
        auto& repo = *(context.context.m_pkDefinitions = std::make_unique<Definition::Repository>());
        auto& yields = const_cast<Definition::PseudoYieldCollection&>(repo.GetPseudoYieldDefinitions());
        auto& units = const_cast<Definition::UnitCollection&>(repo.GetUnitDefinitions());
        for (const char* name : {"PSEUDOYIELD_UNIT_COMBAT", "PSEUDOYIELD_UNIT_EXPLORER"}) {
            auto row = std::make_unique<Definition::PseudoYield>();
            row->SetCollectionIndex(yields.size());
            row->SetPseudoYieldType(name);
            yields.push_back(std::move(row));
        }
        for (const char* name : {"UNIT_WARRIOR", "UNIT_SCOUT", "UNIT_SPY", "UNIT_SUPPORT"}) {
            auto row = std::make_unique<Definition::Unit>();
            row->SetUnitType(name);
            row->SetCollectionIndex(units.size());
            row->SetIsSpy(units.size() == 2);
            row->SetPseudoYieldReference(yields.At(units.size()));
            units.push_back(std::move(row));
        }
        Barbarian::Manager barbarians;
        barbarians.tribes.emplace_back();
        world.grants.barbarians = &barbarians;
        world.game.grants = &world.grants;
        world.grants.types.resize(4);
        world.grants.types[2].spy = true;
        world.config.slots[0].status = 1;
        world.config.slots[0].level = Simulation::Initialization::barbarian;
        world.processor.players[0].valid = true;
        world.game.player_to_index[0] = 0;
        Simulation::CityTransfer::World transfers{world.cities};
        Simulation::CityTransfer::Player owner{transfers, 0};
        Simulation::CityTransfer::Roster roster{owner};
        auto& player = world.game.players[0];
        player.game = &world.game;
        player.id = 0;
        player.player_signals = std::make_unique<Player::Signals>();
        CultureAi culture;
        player.culture_ai = &culture;
        Control::Manager control;
        player.ai_control = &control;
        control.players = world.game.player_view.storage;
        control.initialized = true;
        control.player = 0;
        BehaviorTree::Manager trees;
        trees.grants = &world.grants;
        player.behavior_trees = &trees;
        trees.Initialize(&player);
        BehaviorTree::BehaviorTree lower, equal;
        lower.Initialize(1, trees, false);
        equal.Initialize(1, trees, false);
        lower.AddToAiControl(player, Control::ControlPriority{2});
        equal.AddToAiControl(player, Control::ControlPriority{3});
        const auto rival = lower.GetControlId();
        const auto peer = equal.GetControlId();
        Tactical ai;
        check(ai.Initialize(&player) && control.controllers.size() == 3);
        const auto ours = control.controllers.back().GetID();
        ai.bindTurn(player, {99});
        const auto seed = world.gameplay.GetSeed();
        const auto calls = world.gameplay.GetCallCount();
        auto add = [&](unsigned id, int type, int role, unsigned controller = UINT32_MAX) {
            auto& unit = roster.grants.units.try_emplace(id, 0, type, id).first->second;
            auto& movement = roster.grants.movement;
            movement.units[id].owner = 0;
            movement.units[id].formation = id;
            movement.formations[id].members = {id};
            unit.operations.location = {4, 4};
            unit.ai_type = role;
            unit.SetAiController(controller);
            control.trackUpgrade(unit);
            return &unit;
        };
        auto* held = add(9, 3, 1, ours);
        auto* offered = add(0x10002, 3, 4, rival);
        auto* refused = add(3, 0, 3, peer);
        auto* free = add(5, 0, 3);
        auto* builder = add(6, 0, 1);
        auto* spy = add(7, 2, 3, rival);
        auto* processed = add(8, 0, 3);
        processed->processed_turn = true;
        auto* scout = add(10, 1, 2);
        auto* dying = add(11, 0, 3);
        dying->operations.delayed_death = true;
        auto* invalid = add(12, 0, 3);
        invalid->operations.location.SetInvalid();
        auto* charged = add(13, 0, 3);
        charged->SetActionCharges(1);
        auto* great = add(14, 2, 0);
        great->great_person_class = great->great_person_individual = 1;
        great->operations.location.SetInvalid();
        great->SetActionCharges(2);
        auto* park = add(15, 2, 3);
        park->park_charges = 1;
        TacticalAiRecruiter recruiter;
        recruiter.grants = &world.grants;
        using Pool = std::vector<Unit::Instance*>;
        Pool pool{builder, scout, great, spy, free, dying, invalid, charged, park, offered};
        check(recruiter.ChooseUnitsFrom(pool) && pool == Pool{great, free, park, offered});
        park->park_charges = 0;
        great->operations.delayed_death = true;
        control.findUnit(10)->SetBarbarianTribeIndex(0);
        pool = {great, scout, park, builder};
        check(!recruiter.ChooseUnitsFrom(pool) && pool.empty());
        check(!recruiter.ChooseUnitsFrom(pool));
        barbarians.tribes[0].rampage_target = 0;
        control.findUnit(5)->SetAIType(2);
        control.findUnit(0x10002)->SetAIType(2);
        pool = {offered, scout, free};
        check(recruiter.ChooseUnitsFrom(pool) && pool == Pool{offered, scout, free});
        barbarians.tribes[0].rampage_target = -1;

        lower.SetAllowRecruiting(false);
        free->processed_turn = true;
        ai.RecruitUnits();
        check(ai.m_CurrentTurnUnits == IdList{9} && offered->GetAiController() == rival);

        // The lower priority tree offers both units. The equal priority tree keeps its unit.
        lower.SetAllowRecruiting(true);
        free->processed_turn = false;
        check(lower.ReleaseUnits(Control::ControlPriority{3}, 0, false, ours) == IdList{0x10002, 7});
        check(equal.ReleaseUnits(Control::ControlPriority{3}, 0, false, ours).empty());
        int requests = 0;
        auto handle = player.GetSignals().request_units.Subscribe([&](auto priority, int value, bool locks, unsigned id) {
            ++requests;
            check(int(priority) == 3 && value == 0 && !locks && id == ours);
            check(ai.m_CurrentTurnUnits.empty() && free->GetAiController() == ours);
            check(control.findUnit(5)->controller == ours && offered->GetAiController() == rival);
            return IdList{};
        });
        ai.RecruitUnits();
        player.GetSignals().request_units.Unsubscribe(handle);
        check(requests == 1 && ai.m_CurrentTurnUnits == IdList{0x10002, 5, 9});
        check(offered->GetAiController() == ours && control.findUnit(0x10002)->controller == ours);
        check(held->GetAiController() == ours && refused->GetAiController() == peer && spy->GetAiController() == rival);
        for (auto* unit : {builder, processed, scout, dying, invalid, charged, great, park})
            check(unit->GetAiController() == UINT32_MAX && control.findUnit(unit->GetID())->controller == UINT32_MAX);

        free->health.combat = 30;
        free->health.embarked = true;
        free->health.era = Simulation::Combat::Era{1, 12};
        offered->health.combat = 25;
        offered->health.combat_modifier = 4;
        held->processed_turn = true;
        ai.GatherUnitMoveList();
        const auto& moves = ai.m_UnitsForMove;
        check(moves.size() == 2 && moves[0].GetID() == 0x10002 && moves[0].GetUnitType() == UnitTypes{3} &&
              moves[0].GetAuxIntData() == 29 && moves[1].GetID() == 5 && moves[1].GetAuxIntData() == 12);
        ai.bindTurn(player, {5, 99, 9, 2, 5});
        ai.GatherUnitMoveList();
        check(moves.size() == 3 && moves[0].GetID() == 5 && moves[1].GetID() == 0x10002 &&
              moves[2].GetID() == 5 && ai.m_CurrentTurnUnits == IdList{5, 99, 9, 2, 5});
        ai.bindTurn(player, {99, 9});
        ai.GatherUnitMoveList();
        check(moves.empty());
        check(world.gameplay.GetSeed() == seed && world.gameplay.GetCallCount() == calls);
        ai.Uninitialize();
        check(!control.Find(ours) && control.Find(rival) && free->GetAiController() == UINT32_MAX &&
              offered->GetAiController() == UINT32_MAX && refused->GetAiController() == peer);
        lower.Uninitialize();
        equal.Uninitialize();
        trees.Uninitialize();
        player.ai_control = nullptr;
        player.culture_ai = nullptr;
    }
};

} // namespace GameCore::AI

int main() {
    GameCore::AI::TacticalRecruitmentTest::records();
    GameCore::AI::TacticalRecruitmentTest::run();
}
