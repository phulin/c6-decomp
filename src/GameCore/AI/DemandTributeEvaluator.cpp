#include "GameCore/AI/DemandTributeEvaluator.hpp"
#include "GameCore/Player/Instance.hpp"

#include "GameCore/AI/DiploActions/Functions.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Player/Stats.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2087ed0
GameCore::FixedPoint DemandTributeEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    const auto action = GlobalAi::Get().indices.diplomacy.DIPLOACTION_DEMAND_TRIBUTE;
    auto value = DiploActions::GetActionCost(owner, other, diplo, action);
    value -= DiploActions::GetThreatValue(owner, other, diplo, action, DiploActions::ActionScaling::MODERATE, true);
    return value;
}

// Linux XP2 RVA 0x2087f40
GameCore::FixedPoint DemandTributeEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    const auto action = GlobalAi::Get().indices.diplomacy.DIPLOACTION_DEMAND_TRIBUTE;
    auto value = DiploActions::GetActionWorth(owner, other, diplo, action);
    if (diplo->WantsToBefriend(PlayerTypes{other.GetID()})) value += -10;

    const auto* ours = owner.GetStats();
    const auto* theirs = other.GetStats();
    bool advantage = false;
    if (ours && theirs) {
        const int strength = ours->GetMilitaryStrength(-1, true);
        const int opposing = theirs->GetMilitaryStrength(-1, true);
        advantage = strength > static_cast<int>(2u * static_cast<unsigned>(opposing));
    }
    if (!advantage && owner.GetEra() != other.GetEra() && Context::Globals::GetContext() &&
        Context::Globals::GetDefinitions()) {
        const auto& eras = Definitions::GetEraDefinitions();
        const auto* from = eras.At(owner.GetEra());
        const auto* to = eras.At(other.GetEra());
        advantage = from && to && from->GetChronologyIndex() > to->GetChronologyIndex();
    }
    if (advantage) {
        FixedPoint bonus{20};
        bonus -= DiploActions::GetThreatValue(owner, other, diplo, action, DiploActions::ActionScaling::MODERATE, true);
        value += bonus;
    }
    return value;
}

// XP2 pending 0x20880b0
bool DemandTributeEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    /* XP2 assembly
    0x20880b0: push   rbp
    0x20880b1: push   r14
    0x20880b3: push   rbx
    0x20880b4: mov    rbx,rsi
    0x20880b7: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20880bc: mov    r14,rax
    0x20880bf: mov    rax,QWORD PTR [rip+0x1a867d2]        # 3b0e898 <GameCore::AI::INDEX_DIPLOACTION_DEMAND_TRIBUTE-0xf20e8>
    0x20880c6: mov    ebp,DWORD PTR [rax]
    0x20880c8: mov    rdi,rbx
    0x20880cb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20880d0: mov    ecx,0x0
    0x20880d5: mov    r8d,0x0
    0x20880db: mov    r9d,0x0
    0x20880e1: mov    rdi,r14
    0x20880e4: mov    esi,ebp
    0x20880e6: mov    edx,eax
    0x20880e8: push   0x1
    0x20880ea: push   0x0
    0x20880ec: call   1f32520 <GameCore::Player::Diplomacy::IsDiplomaticActionValid(GameCore::AI::DiplomaticActions, GameCore::PlayerTypes, bool, bool, bool, Data::TypedVariantMap*, bool) const@plt>
    0x20880f1: add    rsp,0x10
    0x20880f5: pop    rbx
    0x20880f6: pop    r14
    0x20880f8: pop    rbp
    0x20880f9: ret
    */
    xp2::unimplemented(0x20880b0);
}

// XP2 pending 0x2088100
void DemandTributeEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x2088100: ret
    */
    xp2::unimplemented(0x2088100);
}

// XP2 pending 0x2092290
void DemandTributeEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x2092290: ret
    */
    xp2::unimplemented(0x2092290);
}

// XP2 pending 0x20922a0
GameCore::FixedPoint DemandTributeEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, unsigned int & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x20922a0: push   rbx
    0x20922a1: mov    rbx,rdi
    0x20922a4: xor    esi,esi
    0x20922a6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20922ab: mov    rax,rbx
    0x20922ae: pop    rbx
    0x20922af: ret
    */
    xp2::unimplemented(0x20922a0);
}

} // namespace GameCore::AI
