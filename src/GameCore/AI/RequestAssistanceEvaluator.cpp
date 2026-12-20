#include "GameCore/AI/RequestAssistanceEvaluator.hpp"
#include "GameCore/AI/DiploActions/Functions.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/AI/GlobalAi.hpp"

#include <algorithm>

namespace GameCore::AI {

// Linux XP2 RVA 0x208b1d0
GameCore::FixedPoint RequestAssistanceEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    const auto action = GlobalAi::Get().indices.diplomacy.DIPLOACTION_REQUEST_ASSISTANCE;
    auto value = DiploActions::GetActionCost(owner, other, diplo, action);
    const auto* world = DiplomaticRelationsFor(owner);
    int multiplier = 1;
    for (int major : owner.game->GetAliveMajorIDs())
        if (world && world->IsAtWar(owner.GetID(), major)) ++multiplier;
    value *= FixedPoint{multiplier};
    const int ownRank = diplo->GetThreatRanking(PlayerTypes{owner.GetID()});
    const int rank = std::min(ownRank, diplo->GetThreatRanking(PlayerTypes{other.GetID()}));
    value -= FixedPoint{10 * (rank - 1)};
    return value;
}

// Linux XP2 RVA 0x208b2e0
GameCore::FixedPoint RequestAssistanceEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    const auto action = GlobalAi::Get().indices.diplomacy.DIPLOACTION_REQUEST_ASSISTANCE;
    auto value = DiploActions::GetActionWorth(owner, other, diplo, action);
    const auto* world = DiplomaticRelationsFor(owner);
    const auto* diplomacy = owner.GetDiplomacy();
    const FixedPoint wars{world && diplomacy ? diplomacy->NumMajorCivWars(*world) : 0};
    const int majors = std::max(1, int(owner.game->GetAliveMajorsCount()));
    // The Q8 quotient is truncated before it multiplies the action worth.
    value *= FixedPoint::FromRaw(wars.raw / majors);
    const int ownRank = diplo->GetThreatRanking(PlayerTypes{owner.GetID()});
    const int rank = std::min(ownRank, diplo->GetThreatRanking(PlayerTypes{other.GetID()}));
    value += FixedPoint{10 * (rank - 1)};
    return value;
}

// XP2 pending 0x208b3d0
bool RequestAssistanceEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    /* XP2 assembly
    0x208b3d0: push   rbp
    0x208b3d1: push   r14
    0x208b3d3: push   rbx
    0x208b3d4: mov    rbx,rsi
    0x208b3d7: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x208b3dc: mov    r14,rax
    0x208b3df: mov    rax,QWORD PTR [rip+0x1a937c2]        # 3b1eba8 <GameCore::AI::INDEX_DIPLOACTION_REQUEST_ASSISTANCE-0xe1e04>
    0x208b3e6: mov    ebp,DWORD PTR [rax]
    0x208b3e8: mov    rdi,rbx
    0x208b3eb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b3f0: mov    ecx,0x0
    0x208b3f5: mov    r8d,0x0
    0x208b3fb: mov    r9d,0x0
    0x208b401: mov    rdi,r14
    0x208b404: mov    esi,ebp
    0x208b406: mov    edx,eax
    0x208b408: push   0x1
    0x208b40a: push   0x0
    0x208b40c: call   1f32520 <GameCore::Player::Diplomacy::IsDiplomaticActionValid(GameCore::AI::DiplomaticActions, GameCore::PlayerTypes, bool, bool, bool, Data::TypedVariantMap*, bool) const@plt>
    0x208b411: add    rsp,0x10
    0x208b415: pop    rbx
    0x208b416: pop    r14
    0x208b418: pop    rbp
    0x208b419: ret
    */
    xp2::unimplemented(0x208b3d0);
}

// XP2 pending 0x208b420
void RequestAssistanceEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x208b420: ret
    */
    xp2::unimplemented(0x208b420);
}

// XP2 pending 0x2092320
void RequestAssistanceEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x2092320: ret
    */
    xp2::unimplemented(0x2092320);
}

// XP2 pending 0x2092330
GameCore::FixedPoint RequestAssistanceEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, unsigned int & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x2092330: push   rbx
    0x2092331: mov    rbx,rdi
    0x2092334: xor    esi,esi
    0x2092336: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x209233b: mov    rax,rbx
    0x209233e: pop    rbx
    0x209233f: ret
    */
    xp2::unimplemented(0x2092330);
}

} // namespace GameCore::AI
