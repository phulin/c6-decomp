#include "RequirementFixture.hpp"
#include "GameEffects/Requirements/Emergency.hpp"

#include "GameCore/Unit/Commands/Dismissal.hpp"
#include "GameCore/Player/Influence/EnvoyOrders.hpp"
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
    Simulation::Combat::ProposedCombat combat;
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
        },
        [this](const Object& o) { return o ? &combat : nullptr; }};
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
    f.e.complete = f.e.expired = true;
    GameEffects::Requirements::PlayerGotFirstPlaceInEmergency best(f.q);
    GameEffects::Requirements::PlayerGotHighTierScoreInEmergency high(f.q);
    GameEffects::Requirements::PlayerGotLowTierScoreInEmergency low(f.q);
    check(best.Initialize(f.p) && best.IsMet() && high.Initialize(f.p) && high.IsMet() &&
          low.Initialize(f.p) && !low.IsMet(), "explicit historical start and overlapping ranks");
    f.p.subject = std::make_shared<ModifierObject>(2);
    check(low.OnInitialize(f.p) && low.IsMet() && high.OnInitialize(f.p) && !high.IsMet() &&
          best.OnInitialize(f.p) && !best.IsMet(), "low bracket");
    f.e.scores[2] = 0;
    check(low.IsMet(), "constant leaves retain their result");
    GameEffects::Requirements::PlayerIsEmergencyMemberWithScore member(f.q);
    check(member.Initialize(f.p) && !member.IsMet(), "zero score");
    f.p.subject = std::make_shared<ModifierObject>(4);
    f.e.scores[4] = -1;
    check(member.OnInitialize(f.p) && member.IsMet(), "player leaf includes target and negative score");
    Simulation::Combat::MeleeUnit a;
    a.owner = 4;
    f.combat = {&a, 0, nullptr, 2};
    GameEffects::Requirements::CombatAttackerIsEmergencyMember attack(f.q);
    GameEffects::Requirements::CombatDefenderIsEmergencyMember defend(f.q);
    GameEffects::Requirements::CombatAttackerIsEmergencyMemberWithScore scored_attack(f.q);
    GameEffects::Requirements::CombatDefenderIsEmergencyMemberWithScore scored_defend(f.q);
    check(attack.Initialize(f.p) && !attack.IsMet() && defend.Initialize(f.p) && defend.IsMet() &&
          scored_attack.Initialize(f.p) && !scored_attack.IsMet() && scored_defend.Initialize(f.p) &&
          !scored_defend.IsMet(), "unit wins over district, combat excludes target");
    f.combat.attacker = nullptr;
    f.e.scores[2] = -1;
    check(attack.OnInitialize(f.p) && attack.IsMet() && scored_attack.OnInitialize(f.p) &&
          scored_attack.IsMet() && scored_defend.OnInitialize(f.p) && scored_defend.IsMet(), "district owners");
    f.combat.defending_district_owner.reset();
    check(defend.OnInitialize(f.p) && !defend.IsMet(), "missing defender");
    f.p.context.reset();
    check(attack.OnInitialize(f.p) && !attack.IsMet() && member.OnInitialize(f.p) &&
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

// XP2 test 0x25aee10 CombatAttackerIsEmergencyMember::CombatAttackerIsEmergencyMember

// XP2 test 0x262d4d0 CombatAttackerIsEmergencyMemberWithScore::CombatAttackerIsEmergencyMemberWithScore

// XP2 test 0x25afdd0 CombatDefenderIsEmergencyMember::CombatDefenderIsEmergencyMember

// XP2 test 0x262dcb0 CombatDefenderIsEmergencyMemberWithScore::CombatDefenderIsEmergencyMemberWithScore

// XP2 test 0x262fcc0 PlayerGotFirstPlaceInEmergency::PlayerGotFirstPlaceInEmergency

// XP2 test 0x26304a0 PlayerGotHighTierScoreInEmergency::PlayerGotHighTierScoreInEmergency

// XP2 test 0x2630c80 PlayerGotLowTierScoreInEmergency::PlayerGotLowTierScoreInEmergency

// XP2 test 0x2632cc0 PlayerIsEmergencyMemberWithScore::PlayerIsEmergencyMemberWithScore
