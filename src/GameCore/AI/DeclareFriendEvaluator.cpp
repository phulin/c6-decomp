#include "GameCore/AI/DeclareFriendEvaluator.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/DiploActions/Functions.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/AI/GlobalAi.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2086450
GameCore::FixedPoint DeclareFriendEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    const auto opponent = PlayerTypes{other.GetID()};
    if (diplo->IsMajorThreat(opponent)) return FixedPoint::FromRaw(-Simulation::AICities::invalid_value);
    const auto action = GlobalAi::Get().indices.diplomacy.DIPLOACTION_DECLARE_FRIENDSHIP;
    auto value = DiploActions::GetActionCost(owner, other, diplo, action);
    value -= DiploActions::GetThreatValue(owner, other, diplo, action, DiploActions::ActionScaling::MODERATE, false);
    value -= DiploActions::GetTrustValue(owner, other, diplo, action, DiploActions::ActionScaling::MODERATE, true);
    if (diplo->WantsToBefriend(opponent)) value -= FixedPoint{20};
    if (owner.military_ai && owner.GetMilitaryAI().HasOperationAgainst(opponent, false, 0, Operation::OPERATION_POINTS{-1}))
        value += FixedPoint{30};
    const auto* world = DiplomaticRelationsFor(owner);
    for (int major : owner.game->GetAliveMajorIDs())
        if (world && world->IsAtWar(owner.GetID(), major)) value -= FixedPoint{5};
    return value;
}

// Linux XP2 RVA 0x2086640
GameCore::FixedPoint DeclareFriendEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    const auto opponent = PlayerTypes{other.GetID()};
    if (diplo->IsMajorThreat(opponent)) return FixedPoint{};
    const auto action = GlobalAi::Get().indices.diplomacy.DIPLOACTION_DECLARE_FRIENDSHIP;
    auto value = DiploActions::GetActionWorth(owner, other, diplo, action);
    value += DiploActions::GetThreatValue(owner, other, diplo, action, DiploActions::ActionScaling::MODERATE, false);
    value += DiploActions::GetTrustValue(owner, other, diplo, action, DiploActions::ActionScaling::MODERATE, true);
    if (diplo->WantsToBefriend(opponent)) value += FixedPoint{20};
    const auto* world = DiplomaticRelationsFor(owner);
    for (int major : owner.game->GetAliveMajorIDs())
        if (world && world->IsAtWar(owner.GetID(), major)) value += FixedPoint{20};
    return value;
}

// XP2 pending 0x20867d0
bool DeclareFriendEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool isPrepped) {
    /* XP2 assembly
    0x20867d0: push   rbp
    0x20867d1: push   r15
    0x20867d3: push   r14
    0x20867d5: push   r12
    0x20867d7: push   rbx
    0x20867d8: mov    r15,rsi
    0x20867db: mov    r14,rdi
    0x20867de: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20867e3: mov    rbx,rax
    0x20867e6: mov    rax,QWORD PTR [rip+0x1a94eab]        # 3b1b698 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_FRIENDSHIP-0xe52e0>
    0x20867ed: mov    ebp,DWORD PTR [rax]
    0x20867ef: mov    rdi,r15
    0x20867f2: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20867f7: xor    r12d,r12d
    0x20867fa: mov    ecx,0x0
    0x20867ff: mov    r8d,0x0
    0x2086805: mov    r9d,0x0
    0x208680b: mov    rdi,rbx
    0x208680e: mov    esi,ebp
    0x2086810: mov    edx,eax
    0x2086812: push   0x1
    0x2086814: push   0x0
    0x2086816: call   1f32520 <GameCore::Player::Diplomacy::IsDiplomaticActionValid(GameCore::AI::DiplomaticActions, GameCore::PlayerTypes, bool, bool, bool, Data::TypedVariantMap*, bool) const@plt>
    0x208681b: add    rsp,0x10
    0x208681f: test   al,al
    0x2086821: je     2086878
    0x2086823: mov    rdi,r15
    0x2086826: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x208682b: test   al,al
    0x208682d: je     2086875
    0x208682f: mov    rdi,r14
    0x2086832: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2086837: mov    rbx,rax
    0x208683a: mov    rdi,r15
    0x208683d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2086842: mov    rdi,rbx
    0x2086845: mov    esi,eax
    0x2086847: call   1f6f310 <GameCore::Player::Diplomacy::GetLastTurnOfferedDeal(GameCore::PlayerTypes) const@plt>
    0x208684c: mov    ebx,eax
    0x208684e: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2086853: mov    rdi,rax
    0x2086856: call   1f4dc70 <GameCore::Game::GlobalParameters::AI_TURNS_BETWEEN_FRIENDSHIP_OFFERS() const@plt>
    0x208685b: mov    ebp,eax
    0x208685d: add    ebp,ebx
    0x208685f: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2086864: mov    rdi,rax
    0x2086867: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x208686c: cmp    ebp,eax
    0x208686e: jle    2086875
    0x2086870: xor    r12d,r12d
    0x2086873: jmp    2086878
    0x2086875: mov    r12b,0x1
    0x2086878: mov    eax,r12d
    0x208687b: pop    rbx
    0x208687c: pop    r12
    0x208687e: pop    r14
    0x2086880: pop    r15
    0x2086882: pop    rbp
    0x2086883: ret
    */
    xp2::unimplemented(0x20867d0);
}

// XP2 pending 0x2086890
void DeclareFriendEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x2086890: push   rbp
    0x2086891: push   r14
    0x2086893: push   rbx
    0x2086894: mov    r14,rsi
    0x2086897: mov    rbx,rdi
    0x208689a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208689f: mov    ebp,eax
    0x20868a1: mov    rdi,r14
    0x20868a4: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20868a9: mov    edx,0x1
    0x20868ae: xor    ecx,ecx
    0x20868b0: mov    edi,ebp
    0x20868b2: mov    esi,eax
    0x20868b4: call   1e50e90 <GameCore::Diplomacy::Action::SetFriend::Create(GameCore::PlayerTypes, GameCore::PlayerTypes, bool, bool)@plt>
    0x20868b9: mov    rdi,rax
    0x20868bc: call   1f3a160 <GameCore::Diplomacy::Manager::SendAction(GameCore::Diplomacy::Action::Instance*)@plt>
    0x20868c1: mov    rdi,rbx
    0x20868c4: call   1e9d610 <GameCore::Player::Instance::EditDiplomacy()@plt>
    0x20868c9: mov    rbx,rax
    0x20868cc: mov    rdi,r14
    0x20868cf: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20868d4: mov    ebp,eax
    0x20868d6: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20868db: mov    rdi,rax
    0x20868de: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x20868e3: mov    rdi,rbx
    0x20868e6: mov    esi,ebp
    0x20868e8: mov    edx,eax
    0x20868ea: pop    rbx
    0x20868eb: pop    r14
    0x20868ed: pop    rbp
    0x20868ee: jmp    1f53ae0 <GameCore::Player::Diplomacy::SetLastTurnOfferedDeal(GameCore::PlayerTypes, int)@plt>
    */
    xp2::unimplemented(0x2086890);
}

// XP2 pending 0x2092f30
void DeclareFriendEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x2092f30: ret
    */
    xp2::unimplemented(0x2092f30);
}

// XP2 pending 0x2092f40
GameCore::FixedPoint DeclareFriendEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, unsigned int & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x2092f40: push   rbx
    0x2092f41: mov    rbx,rdi
    0x2092f44: xor    esi,esi
    0x2092f46: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2092f4b: mov    rax,rbx
    0x2092f4e: pop    rbx
    0x2092f4f: ret
    */
    xp2::unimplemented(0x2092f40);
}

} // namespace GameCore::AI
