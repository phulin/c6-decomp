#include "GameCore/City/Transfer.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/AI/GrantInfluenceEvaluator.hpp"

#include "GameCore/AI/WarEvaluation.hpp"
#include "GameCore/Player/Religion.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x208bbc0
GameCore::FixedPoint GrantInfluenceEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    namespace eval = Simulation::WarEvaluation;
    const int recipient = other.GetID();
    if (!other.game->GetConfiguration(recipient).IsMinor() || !other.game->turn_state(recipient).IsAlive()) return 0;
    const auto* influence = owner.GetInfluence();
    if (!influence) {
        if (const auto* orders = eval::Envoys(owner)) influence = &orders->players.at(owner.GetID()).influence;
    }
    int tokens = influence ? influence->GetTokensToGive() : 0;
    if (influence) tokens = static_cast<int>(static_cast<unsigned>(tokens) + influence->GetTokensPerThreshold());
    auto current = eval::InfluenceWorth(owner, other, 0, 0);
    const auto* envoys = eval::Envoys(other);
    const auto suzerain = envoys ? envoys->GetSuzerain(recipient) : -1;
    if (suzerain == -1) {
        current += -50;
    } else if (suzerain != owner.GetID() &&
               static_cast<int>(static_cast<unsigned>(envoys->GetMostTokensReceived(recipient)) -
                                envoys->GetTokensReceived(recipient, owner.GetID())) < tokens) {
        current += -75;
    }
    // The contest for suzerainty uses the token count before religious duplication.
    if (influence && influence->GetDuplicateTokensWhenSameReligion() > 0) {
        const auto* roster = other.roster ? other.roster : owner.roster;
        const auto* faith = owner.GetReligion();
        if (!faith && envoys && envoys->players.contains(owner.GetID())) faith = envoys->players.at(owner.GetID()).faith;
        if (roster && faith) {
            const auto& cities = roster->player.world.cities;
            // The current capital bound for envoy pressure can be a replacement.
            if (faith->GetReligionTypeCreated(cities.religions) != -1) {
                const auto* capital = cities.GetOriginalCapitalCity(recipient);
                if (capital && capital->GetReligion().GetMajorityReligion() == faith->GetReligionTypeCreated(cities.religions))
                    tokens = static_cast<int>(tokens * (1u + influence->GetDuplicateTokensWhenSameReligion()));
            }
        }
    }
    return eval::Difference(eval::InfluenceWorth(owner, other, tokens, 0), current);
}

// XP2 pending 0x208be20
bool GrantInfluenceEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    /* XP2 assembly
    0x208be20: push   r14
    0x208be22: push   rbx
    0x208be23: push   rax
    0x208be24: mov    r14,rsi
    0x208be27: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x208be2c: mov    rbx,rax
    0x208be2f: mov    rdi,rbx
    0x208be32: call   1fb93d8 <GameCore::Player::Influence::CanGiveInfluence() const@plt>
    0x208be37: test   al,al
    0x208be39: je     208be60
    0x208be3b: mov    rdi,rbx
    0x208be3e: call   1fb9628 <GameCore::Player::Influence::GetTokensToGive() const@plt>
    0x208be43: test   eax,eax
    0x208be45: jle    208be60
    0x208be47: mov    rdi,r14
    0x208be4a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208be4f: mov    rdi,rbx
    0x208be52: mov    esi,eax
    0x208be54: add    rsp,0x8
    0x208be58: pop    rbx
    0x208be59: pop    r14
    0x208be5b: jmp    1e52220 <GameCore::Player::Influence::CanGiveTokensToPlayer(GameCore::PlayerTypes) const@plt>
    0x208be60: xor    eax,eax
    0x208be62: add    rsp,0x8
    0x208be66: pop    rbx
    0x208be67: pop    r14
    0x208be69: ret
    */
    xp2::unimplemented(0x208be20);
}

// XP2 pending 0x208be70
void GrantInfluenceEvaluator::PrepareAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x208be70: ret
    */
    xp2::unimplemented(0x208be70);
}

// XP2 pending 0x208be80
void GrantInfluenceEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x208be80: push   rbp
    0x208be81: push   r15
    0x208be83: push   r14
    0x208be85: push   r12
    0x208be87: push   rbx
    0x208be88: mov    r14,rsi
    0x208be8b: call   1fb6a90 <GameCore::Player::Instance::EditInfluence()@plt>
    0x208be90: mov    r12,rax
    0x208be93: mov    rdi,r12
    0x208be96: call   1fb9628 <GameCore::Player::Influence::GetTokensToGive() const@plt>
    0x208be9b: mov    r15d,eax
    0x208be9e: mov    rdi,r14
    0x208bea1: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x208bea6: mov    rdi,rax
    0x208bea9: call   1fb95b0 <GameCore::Player::Influence::GetMostTokensReceived() const@plt>
    0x208beae: mov    ebp,eax
    0x208beb0: add    ebp,0x1
    0x208beb3: cmp    ebp,r15d
    0x208beb6: cmovg  ebp,r15d
    0x208beba: test   ebp,ebp
    0x208bebc: jle    208bed9
    0x208bebe: xor    ebx,ebx
    0x208bec0: mov    rdi,r14
    0x208bec3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208bec8: mov    rdi,r12
    0x208becb: mov    esi,eax
    0x208becd: call   1efccd0 <GameCore::Player::Influence::GiveTokenToPlayer(GameCore::PlayerTypes)@plt>
    0x208bed2: add    ebx,0x1
    0x208bed5: cmp    ebx,ebp
    0x208bed7: jl     208bec0
    0x208bed9: pop    rbx
    0x208beda: pop    r12
    0x208bedc: pop    r14
    0x208bede: pop    r15
    0x208bee0: pop    rbp
    0x208bee1: ret
    */
    xp2::unimplemented(0x208be80);
}

// Linux XP2 RVA 0x20935c0
GameCore::FixedPoint GrantInfluenceEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return 0;
}

// XP2 pending 0x20935d0
GameCore::FixedPoint GrantInfluenceEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, unsigned int & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x20935d0: push   rbx
    0x20935d1: mov    rbx,rdi
    0x20935d4: xor    esi,esi
    0x20935d6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20935db: mov    rax,rbx
    0x20935de: pop    rbx
    0x20935df: ret
    */
    xp2::unimplemented(0x20935d0);
}

} // namespace GameCore::AI
