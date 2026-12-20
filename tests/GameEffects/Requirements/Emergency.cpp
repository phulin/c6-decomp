#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "ConstructionFixture.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameCore/Map/Instance.hpp"
#include "RequirementFixture.hpp"
#include "GameEffects/Requirements/Emergency.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

#include "GameCore/Unit/Commands/Dismissal.hpp"
#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation::Requirements;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture {
    GameCore::Congress::Manager session;
    GameCore::Diplomacy::Manager diplomacy;
    Simulation::Emergency::Events events;
    GameCore::Emergency::Manager manager{session, diplomacy};
    Parameters p{std::make_shared<GameEffects::SimpleRequirementDefinition>(), std::make_shared<ModifierObject>(1),
                 std::make_shared<ModifierObject>(0)};
    EmergencyQueries q{manager, events,
        [](const Object& o) -> std::optional<Simulation::Congress::EmergencyStore::Key> {
            if (!o) return {};
            return Simulation::Congress::EmergencyStore::Key{4, 7, 5};
        },
        [](const Object& o) -> std::optional<int> {
            if (!o) return {};
            return o->GetInstanceId();
        }};
    GameCore::Emergency::Instance& e = manager.add(4, 7);
    Fixture() {
        e.start = 5;
        e.end = 19;
        e.members = {0, 1, 2, 3};
        e.scores[0] = 4;
        e.scores[1] = 3;
        e.scores[2] = 2;
        e.scores[3] = 1;
    }
};

void constants() {
    Fixture f;
    Simulation::Test::ConstructionFixture world;
    GameCore::Map::Instance live{world.map, world.world};
    Simulation::Modifiers::Events::Objects objects{world.cities, world.yields, {}};
    GameEffects::Instance effects{objects.pool};
    for (int id : {0, 2, 4}) {
        world.game.player_to_index[id] = world.game.players[id].id = id;
        world.processor.players[id].valid = true;
    }
    auto event = std::make_shared<GameEffects::Objects::Emergency>(objects, f.session.emergencies,
        GameCore::City::CManager{live}, Simulation::Congress::EmergencyStore::Key{4, 7, 5});
    auto def = std::make_shared<GameEffects::SimpleRequirementDefinition>();
    GameEffects::RequirementParameters p{effects, def, event, objects.MakeObject(&world.game.players[0])};
    f.e.complete = f.e.expired = true;
    GameEffects::Requirements::PlayerGotFirstPlaceInEmergency best;
    GameEffects::Requirements::PlayerGotHighTierScoreInEmergency high;
    GameEffects::Requirements::PlayerGotLowTierScoreInEmergency low;
    check(best.Initialize(p) && best.IsMet() && high.Initialize(p) && high.IsMet() &&
          low.Initialize(p) && !low.IsMet(), "explicit historical start and overlapping ranks");
    p.Subject = objects.MakeObject(&world.game.players[2]);
    check(low.OnInitialize(p) && low.IsMet() && high.OnInitialize(p) && !high.IsMet() &&
          best.OnInitialize(p) && !best.IsMet(), "low bracket");
    f.e.scores[2] = 0;
    check(low.IsMet(), "constant leaves retain their result");
    GameEffects::Requirements::PlayerIsEmergencyMemberWithScore member;
    check(member.Initialize(p) && !member.IsMet(), "zero score");
    p.Subject = objects.MakeObject(&world.game.players[4]);
    f.e.scores[4] = -1;
    check(member.OnInitialize(p) && member.IsMet(), "player leaf includes target and negative score");
    Simulation::Combat::MeleeUnit a;
    a.owner = 4;
    auto proposal = std::make_shared<GameEffects::Objects::ProposedCombat>(
        GameEffects::ProposedCombat{a, 2, nullptr, Simulation::Combat::CombatType::ranged}, &objects);
    p.Subject = proposal;
    auto& combat = *proposal->EditCombat();
    combat.attacking_district_owner = 0;
    GameEffects::Requirements::CombatAttackerIsEmergencyMember attack;
    GameEffects::Requirements::CombatDefenderIsEmergencyMember defend;
    GameEffects::Requirements::CombatAttackerIsEmergencyMemberWithScore scored_attack;
    GameEffects::Requirements::CombatDefenderIsEmergencyMemberWithScore scored_defend;
    check(attack.Initialize(p) && !attack.IsMet() && defend.Initialize(p) && defend.IsMet() &&
          scored_attack.Initialize(p) && !scored_attack.IsMet() && scored_defend.Initialize(p) &&
          !scored_defend.IsMet(), "unit wins over district, combat excludes target");
    combat.attacker = nullptr;
    f.e.scores[2] = -1;
    check(attack.OnInitialize(p) && attack.IsMet() && scored_attack.OnInitialize(p) &&
          scored_attack.IsMet() && scored_defend.OnInitialize(p) && scored_defend.IsMet(), "district owners");
    combat.defending_district_owner.reset();
    check(defend.OnInitialize(p) && !defend.IsMet(), "missing defender");
    def->id = "SCORED_EMERGENCY_DEFENDER";
    def->type = GameCore::Utilities::MakeHash(scored_defend.GetTypeName());
    auto& system = effects.GetRequirementSystem();
    system.AddRequirementDefinition(def);
    combat.defending_district_owner = 2;
    auto cached = system.GetRequirement(event, proposal, def->id);
    check(std::dynamic_pointer_cast<GameEffects::Requirements::CombatDefenderIsEmergencyMemberWithScore>(cached)
          && cached->IsMet(), "factory dispatch against the emergency store and combat proposal");
    p.Context.reset();
    check(attack.OnInitialize(p) && !attack.IsMet() && member.OnInitialize(p) &&
          !member.IsMet(), "no emergency interface");
}

void joint() {
    Fixture f;
    {
        GameEffects::Requirements::PlayerInJointEmergency both(f.q), hostile(f.q, true);
        check(both.Initialize(f.p) && hostile.Initialize(f.p) && both.Test() == GameEffects::RequirementState::NotMet,
              "no event during initialization");
        check(both.OnInitialize(f.p), "reinitialize subscriptions");
        f.manager.definitions[7].hostile = false;
        both.OnEmergencyStartOrEnd(4, 7, 99);
        hostile.OnEmergencySignal(4, 7, 99);
        check(both.IsMet() && !hostile.IsMet() && both.Test() == GameEffects::RequirementState::NotMet, "start ignored, event consumed");
        f.manager.definitions[7].hostile.reset();
        f.events.ended.Emit(4, 7, 5);
        check(hostile.IsMet(), "absent extension succeeds");
        f.events.started.Emit(0, 8, 5);
        check(hostile.IsMet(), "target event skipped");
        f.manager.definitions.erase(7);
        f.events.started.Emit(4, 7, 5);
        check(!hostile.IsMet() && both.IsMet(), "missing definition blocks hostile only");
        f.e.members = {0};
        f.events.ended.Emit(4, 7, 5);
        check(!both.IsMet(), "missing other member");

        f.manager.events = &f.events;
        f.manager.definitions[7].hostile = true;
        f.e.members = {0, 1};
        f.manager.ApplyEmergency(&f.e);
        check(both.IsMet() && hostile.IsMet(), "manager start dispatch");
        f.e.members.pop_back();
        f.manager.RemoveEmergency(&f.e, true, 20);
        check(f.e.complete && !both.IsMet() && !hostile.IsMet(), "manager completion dispatch");
    }
    check(f.events.started.Empty() && f.events.ended.Empty(), "joint unsubscription");
}

void turn() {
    Fixture f;
    GameCore::Game::DiplomaticRelations game(6);
    GameCore::Player::Diplomacy diplomacy;
    f.manager.relations[0] = &diplomacy;
    Simulation::Influence::EnvoyOrders orders(game);
    GameCore::Player::Influence influence;
    Simulation::DismissalCommands::Player levy;
    orders.players.emplace(5, Simulation::Influence::EnvoyPlayer{influence, levy, Simulation::Influence::Kind::minor});
    f.q.envoys = &orders;
    GameCore::Player::Religion religion{4};
    GameCore::City::Instance city{{4, 2}, religion};
    city.identity.original_owner = 5;
    f.manager.minors.insert(5);
    f.manager.city_at = [&](unsigned plot) { return plot == 3 ? &city : nullptr; };
    f.e.data_type = 0;
    f.e.data = {2, 3};
    diplomacy.at_war[4] = true;
    {
        GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer war(f.q);
        GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer envoy(f.q);
        check(war.Initialize(f.p) && envoy.Initialize(f.p) && war.Test() == GameEffects::RequirementState::NotMet &&
              envoy.Test() == GameEffects::RequirementState::NotMet, "target excluded, no historical tokens");
        check(war.OnInitialize(f.p) && envoy.OnInitialize(f.p), "replace turn subscriptions");
        diplomacy.at_war[3] = true;
        orders.players.at(5).maximum[0] = 2;
        war.OnPlayerTurnStart(1);
        envoy.OnPlayerTurnStart(1);
        check(!war.IsMet() && !envoy.IsMet(), "unrelated turn ignored");
        war.OnTurnSignal(0);
        envoy.OnTurnSignal(0);
        check(war.IsMet() && envoy.IsMet(), "member war and maximum envoys with original owner");
        diplomacy.at_war[3] = false;
        f.e.data_type = 1;
        f.events.player_turn.Emit(0);
        check(!war.IsMet() && !envoy.IsMet(), "bound turn rechecks both");
    }
    check(f.events.player_turn.Empty(), "turn unsubscription");
}

void test_constructors() {
    Fixture f;
    using Simulation::Test::CheckFreshRequirement;
    CheckFreshRequirement(GameEffects::Requirements::CombatAttackerIsEmergencyMember{});
    CheckFreshRequirement(GameEffects::Requirements::CombatDefenderIsEmergencyMember{});
    CheckFreshRequirement(GameEffects::Requirements::CombatAttackerIsEmergencyMemberWithScore{});
    CheckFreshRequirement(GameEffects::Requirements::CombatDefenderIsEmergencyMemberWithScore{});
    CheckFreshRequirement(GameEffects::Requirements::PlayerGotFirstPlaceInEmergency{});
    CheckFreshRequirement(GameEffects::Requirements::PlayerGotHighTierScoreInEmergency{});
    CheckFreshRequirement(GameEffects::Requirements::PlayerGotLowTierScoreInEmergency{});
    CheckFreshRequirement(GameEffects::Requirements::PlayerIsEmergencyMemberWithScore{});
    CheckFreshRequirement(GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer(f.q));
    CheckFreshRequirement(GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer(f.q));
    CheckFreshRequirement(GameEffects::Requirements::PlayerInJointEmergency(f.q));
}

} // namespace

int main() {
    try {
        test_constructors();
        constants();
        joint();
        turn();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
