#include "GameCore/AI/MinorCivWarEvaluator.hpp"
#include "GameCore/AI/GlobalAi.hpp"

#include "GameCore/AI/WarEvaluation.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x208b430
GameCore::FixedPoint MinorCivWarEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    namespace eval = Simulation::WarEvaluation;
    const auto preference = eval::Preference(*diplo, other, GlobalAi::Get().indices.diplomacy.DIPLOACTION_DECLARE_WAR_MINOR_CIV);
    if (preference == DiplomaticPreference::DISFAVORED) return eval::invalid;
    const auto level = other.GetLevel(other.game->config);
    if (level == Simulation::Initialization::major || level == Simulation::Initialization::barbarian) return 0;

    const auto* envoys = eval::Envoys(other);
    const int tokens = envoys ? envoys->GetTokensReceived(other.GetID(), owner.GetID()) : 0;
    const bool favored = preference == DiplomaticPreference::FAVORED;
    auto value = ValueManager::Value(WarTypes{Simulation::Diplomacy::War::surprise}, eval::Discount(owner),
                                     5, owner, PlayerTypes{other.GetID()}, favored);
    FixedPoint lost{0};
    const int suzerain = envoys ? envoys->GetSuzerain(other.GetID()) : -1;
    if (!favored) {
        lost = eval::InfluenceWorth(owner, other, tokens, 5);
        if (suzerain != -1) {
            const auto* diplomacy = owner.GetDiplomacy();
            const auto* relations = eval::Relations(owner);
            if (diplomacy && relations && diplomacy->HasAllied(suzerain, *relations)) {
                value = 0;
                lost += 800;
            } else if (diplomacy && relations && diplomacy->HasDeclaredFriendship(suzerain, *relations)) {
                lost += 200;
            }
        }
    }
    if (tokens < 2) return eval::Difference(value, lost);
    const int threshold = static_cast<int>(static_cast<unsigned>(tokens) + (favored ? 0 : 2));
    if (envoys->GetMostTokensReceived(other.GetID()) <= threshold) return 0;
    if (favored) return value;
    for (const int major : owner.game->GetAliveMajors()) {
        if (major != suzerain) continue;
        if (owner.GetDiplomaticAI().GetDiplomaticScore(PlayerTypes{major}) < -5) return value;
        const auto* relations = eval::Relations(owner);
        if (eval::AtWar(owner, major, relations)) return value;
    }
    return 0;
}

// XP2 pending 0x208b740
bool MinorCivWarEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    /* XP2 assembly
    0x208b740: push   r15
    0x208b742: push   r14
    0x208b744: push   rbx
    0x208b745: sub    rsp,0x10
    0x208b749: mov    r14,rsi
    0x208b74c: mov    r15,rdi
    0x208b74f: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x208b754: mov    rbx,rax
    0x208b757: mov    rdi,r14
    0x208b75a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b75f: mov    QWORD PTR [rsp],0x0
    0x208b767: mov    edx,0x4396d725
    0x208b76c: xor    ecx,ecx
    0x208b76e: xor    r8d,r8d
    0x208b771: mov    r9d,0xffffffff
    0x208b777: mov    rdi,rbx
    0x208b77a: mov    esi,eax
    0x208b77c: call   1eabcc0 <GameCore::Player::Diplomacy::CanDeclareWarOn(GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, int, Data::TypedVariantMap*) const@plt>
    0x208b781: test   al,al
    0x208b783: je     208b7bb
    0x208b785: mov    rdi,r15
    0x208b788: call   1e9f9c0 <GameCore::Player::Instance::GetMilitaryAI() const@plt>
    0x208b78d: mov    rbx,rax
    0x208b790: mov    rdi,r14
    0x208b793: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b798: mov    edx,0x1
    0x208b79d: mov    ecx,0x2
    0x208b7a2: mov    r8d,0x5
    0x208b7a8: mov    rdi,rbx
    0x208b7ab: mov    esi,eax
    0x208b7ad: add    rsp,0x10
    0x208b7b1: pop    rbx
    0x208b7b2: pop    r14
    0x208b7b4: pop    r15
    0x208b7b6: jmp    1fb8d90 <GameCore::AI::Military::HasOperationAgainst(GameCore::PlayerTypes, bool, int, GameCore::AI::Operation::OPERATION_POINTS) const@plt>
    0x208b7bb: xor    eax,eax
    0x208b7bd: add    rsp,0x10
    0x208b7c1: pop    rbx
    0x208b7c2: pop    r14
    0x208b7c4: pop    r15
    0x208b7c6: ret
    */
    xp2::unimplemented(0x208b740);
}

// XP2 pending 0x208b7d0
void MinorCivWarEvaluator::PrepareAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x208b7d0: push   r14
    0x208b7d2: push   rbx
    0x208b7d3: push   rax
    0x208b7d4: mov    rbx,rsi
    0x208b7d7: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x208b7dc: mov    r14,rax
    0x208b7df: mov    rdi,rbx
    0x208b7e2: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b7e7: mov    edx,0x1
    0x208b7ec: mov    rdi,r14
    0x208b7ef: mov    esi,eax
    0x208b7f1: add    rsp,0x8
    0x208b7f5: pop    rbx
    0x208b7f6: pop    r14
    0x208b7f8: jmp    1fb9560 <GameCore::AI::Military::PrepareForWarWith(GameCore::PlayerTypes, bool)@plt>
    */
    xp2::unimplemented(0x208b7d0);
}

// XP2 pending 0x208b800
void MinorCivWarEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x208b800: push   rbp
    0x208b801: push   rbx
    0x208b802: push   rax
    0x208b803: mov    rbx,rsi
    0x208b806: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b80b: mov    ebp,eax
    0x208b80d: mov    rdi,rbx
    0x208b810: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b815: mov    edx,0x4396d725
    0x208b81a: xor    ecx,ecx
    0x208b81c: mov    edi,ebp
    0x208b81e: mov    esi,eax
    0x208b820: call   1e5d950 <GameCore::Diplomacy::Action::SetWarState::Create(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::WarTypes, bool)@plt>
    0x208b825: mov    rdi,rax
    0x208b828: add    rsp,0x8
    0x208b82c: pop    rbx
    0x208b82d: pop    rbp
    0x208b82e: jmp    1f3a160 <GameCore::Diplomacy::Manager::SendAction(GameCore::Diplomacy::Action::Instance*)@plt>
    */
    xp2::unimplemented(0x208b800);
}

// Linux XP2 RVA 0x20935e0
GameCore::FixedPoint MinorCivWarEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return 0;
}

// XP2 pending 0x20935f0
GameCore::FixedPoint MinorCivWarEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, unsigned int & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x20935f0: push   rbx
    0x20935f1: mov    rbx,rdi
    0x20935f4: xor    esi,esi
    0x20935f6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20935fb: mov    rax,rbx
    0x20935fe: pop    rbx
    0x20935ff: ret
    */
    xp2::unimplemented(0x20935f0);
}

} // namespace GameCore::AI
