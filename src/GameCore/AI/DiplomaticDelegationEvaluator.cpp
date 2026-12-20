#include "GameCore/AI/DiplomaticDelegationEvaluator.hpp"
#include "GameCore/Game/Initialization.hpp"

#include "GameCore/AI/DiploActions/Functions.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/GlobalAi.hpp"

#include <algorithm>

namespace GameCore::AI {

bool ms_bForceDelegationWithHuman = false;
bool ms_bForceDelegationWithAI = false;

// Linux XP2 RVA 0x20881d0
GameCore::FixedPoint DiplomaticDelegationEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    const auto action = GlobalAi::Get().indices.diplomacy.DIPLOACTION_DIPLOMATIC_DELEGATION;
    auto value = DiploActions::GetActionCost(owner, other, diplo, action);
    value -= DiploActions::GetThreatValue(owner, other, diplo, action, DiploActions::ActionScaling::MINOR, true);
    return value;
}

// Linux XP2 RVA 0x2088230
GameCore::FixedPoint DiplomaticDelegationEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    const auto action = GlobalAi::Get().indices.diplomacy.DIPLOACTION_DIPLOMATIC_DELEGATION;
    auto value = DiploActions::GetActionWorth(owner, other, diplo, action);
    value += DiploActions::GetThreatValue(owner, other, diplo, action, DiploActions::ActionScaling::MINOR, true);
    if ((ms_bForceDelegationWithHuman && !owner.game->IsHuman(owner.GetID()) && other.game->IsHuman(other.GetID())) ||
        (ms_bForceDelegationWithAI && !owner.game->IsHuman(owner.GetID()) && !other.game->IsHuman(other.GetID()))) {
        value += 20;
        return std::max(FixedPoint{20}, value);
    }
    if (diplo->WantsToBefriend(PlayerTypes{other.GetID()})) value += 20;
    return value;
}

// XP2 pending 0x2088390
bool DiplomaticDelegationEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    /* XP2 assembly
    0x2088390: push   rbp
    0x2088391: push   r15
    0x2088393: push   r14
    0x2088395: push   r13
    0x2088397: push   r12
    0x2088399: push   rbx
    0x208839a: sub    rsp,0x18
    0x208839e: mov    r14,rsi
    0x20883a1: mov    r15,rdi
    0x20883a4: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x20883a9: mov    rbp,QWORD PTR [rip+0x1a8b860]        # 3b13c10 <GameCore::AI::INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION-0xecd78>
    0x20883b0: mov    esi,DWORD PTR [rbp+0x0]
    0x20883b3: mov    rdi,rax
    0x20883b6: call   1e088e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::At(unsigned int) const@plt>
    0x20883bb: mov    r12,rax
    0x20883be: mov    rdi,r15
    0x20883c1: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20883c6: mov    rbx,rax
    0x20883c9: mov    rdi,r14
    0x20883cc: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20883d1: mov    rdi,rbx
    0x20883d4: mov    esi,eax
    0x20883d6: call   1fb8800 <GameCore::Player::Diplomacy::HasDelegationAt(GameCore::PlayerTypes) const@plt>
    0x20883db: test   al,al
    0x20883dd: jne    20884cc
    0x20883e3: mov    rdi,r15
    0x20883e6: call   1ee1290 <GameCore::Player::Instance::GetEconomicAI() const@plt>
    0x20883eb: mov    r13,rax
    0x20883ee: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x20883f3: mov    rbx,rax
    0x20883f6: mov    rdi,r12
    0x20883f9: call   1f57d50 <GameCore::Definition::DiplomaticAction::GetDiplomaticActionTypeHash() const@plt>
    0x20883fe: mov    rdi,rbx
    0x2088401: mov    esi,eax
    0x2088403: call   1f25ba0 <GameCore::Rules::Economic::Instance::GetDiplomaticActionCost(unsigned int)@plt>
    0x2088408: lea    r12,[rsp+0x10]
    0x208840d: mov    rdi,r12
    0x2088410: mov    esi,eax
    0x2088412: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2088417: lea    rbx,[rsp+0x8]
    0x208841c: movss  xmm0,DWORD PTR [rip+0xd73f30]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x2088424: mov    rdi,rbx
    0x2088427: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x208842c: mov    edx,0x2
    0x2088431: mov    rdi,r13
    0x2088434: mov    rsi,r12
    0x2088437: mov    rcx,rbx
    0x208843a: call   1fa7f40 <GameCore::AI::Economic::CanAfford(FixedPointT<8u>, GameCore::AI::Economic::SAVINGS_TYPE, FixedPointT<8u>) const@plt>
    0x208843f: test   al,al
    0x2088441: je     20884cc
    0x2088447: mov    rdi,r15
    0x208844a: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x208844f: mov    r12,rax
    0x2088452: mov    ebp,DWORD PTR [rbp+0x0]
    0x2088455: mov    rdi,r14
    0x2088458: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208845d: xor    ebx,ebx
    0x208845f: mov    ecx,0x0
    0x2088464: mov    r8d,0x0
    0x208846a: mov    r9d,0x0
    0x2088470: mov    rdi,r12
    0x2088473: mov    esi,ebp
    0x2088475: mov    edx,eax
    0x2088477: push   0x1
    0x2088479: push   0x0
    0x208847b: call   1f32520 <GameCore::Player::Diplomacy::IsDiplomaticActionValid(GameCore::AI::DiplomaticActions, GameCore::PlayerTypes, bool, bool, bool, Data::TypedVariantMap*, bool) const@plt>
    0x2088480: add    rsp,0x10
    0x2088484: test   al,al
    0x2088486: je     20884ce
    0x2088488: mov    rdi,r15
    0x208848b: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2088490: mov    rbx,rax
    0x2088493: mov    rdi,r14
    0x2088496: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208849b: mov    rdi,rbx
    0x208849e: mov    esi,eax
    0x20884a0: call   1f6f310 <GameCore::Player::Diplomacy::GetLastTurnOfferedDeal(GameCore::PlayerTypes) const@plt>
    0x20884a5: mov    ebx,eax
    0x20884a7: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x20884ac: mov    rdi,rax
    0x20884af: call   1f56200 <GameCore::Game::GlobalParameters::AI_TURNS_BETWEEN_PEACE_OFFERS() const@plt>
    0x20884b4: mov    ebp,eax
    0x20884b6: add    ebp,ebx
    0x20884b8: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20884bd: mov    rdi,rax
    0x20884c0: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x20884c5: cmp    ebp,eax
    0x20884c7: setl   bl
    0x20884ca: jmp    20884ce
    0x20884cc: xor    ebx,ebx
    0x20884ce: mov    eax,ebx
    0x20884d0: add    rsp,0x18
    0x20884d4: pop    rbx
    0x20884d5: pop    r12
    0x20884d7: pop    r13
    0x20884d9: pop    r14
    0x20884db: pop    r15
    0x20884dd: pop    rbp
    0x20884de: ret
    */
    xp2::unimplemented(0x2088390);
}

// XP2 pending 0x20884e0
void DiplomaticDelegationEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x20884e0: push   rbp
    0x20884e1: push   r14
    0x20884e3: push   rbx
    0x20884e4: sub    rsp,0x10
    0x20884e8: mov    rbx,rsi
    0x20884eb: mov    r14,rdi
    0x20884ee: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20884f3: mov    ebp,eax
    0x20884f5: mov    rdi,rbx
    0x20884f8: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20884fd: mov    edx,0x1
    0x2088502: mov    edi,ebp
    0x2088504: mov    esi,eax
    0x2088506: call   1f7e2b0 <GameCore::Diplomacy::Action::SetDelegation::Create(GameCore::PlayerTypes, GameCore::PlayerTypes, bool)@plt>
    0x208850b: mov    rdi,rax
    0x208850e: call   1f3a160 <GameCore::Diplomacy::Manager::SendAction(GameCore::Diplomacy::Action::Instance*)@plt>
    0x2088513: mov    rdi,r14
    0x2088516: call   1e9d610 <GameCore::Player::Instance::EditDiplomacy()@plt>
    0x208851b: mov    rbp,rax
    0x208851e: mov    rdi,rbx
    0x2088521: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2088526: mov    ebx,eax
    0x2088528: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x208852d: mov    rdi,rax
    0x2088530: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2088535: mov    rdi,rbp
    0x2088538: mov    esi,ebx
    0x208853a: mov    edx,eax
    0x208853c: call   1f53ae0 <GameCore::Player::Diplomacy::SetLastTurnOfferedDeal(GameCore::PlayerTypes, int)@plt>
    0x2088541: mov    rdi,r14
    0x2088544: call   1f3b350 <GameCore::Player::Instance::GetEconomicAI()@plt>
    0x2088549: mov    rbx,rax
    0x208854c: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x2088551: mov    rbp,rax
    0x2088554: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x2088559: mov    rcx,QWORD PTR [rip+0x1a8b6b0]        # 3b13c10 <GameCore::AI::INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION-0xecd78>
    0x2088560: mov    esi,DWORD PTR [rcx]
    0x2088562: mov    rdi,rax
    0x2088565: call   1e088e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::At(unsigned int) const@plt>
    0x208856a: mov    rdi,rax
    0x208856d: call   1f57d50 <GameCore::Definition::DiplomaticAction::GetDiplomaticActionTypeHash() const@plt>
    0x2088572: mov    rdi,rbp
    0x2088575: mov    esi,eax
    0x2088577: call   1f25ba0 <GameCore::Rules::Economic::Instance::GetDiplomaticActionCost(unsigned int)@plt>
    0x208857c: lea    rbp,[rsp+0x8]
    0x2088581: mov    rdi,rbp
    0x2088584: mov    esi,eax
    0x2088586: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208858b: mov    edx,0x1
    0x2088590: mov    rdi,rbx
    0x2088593: mov    rsi,rbp
    0x2088596: call   1ec2450 <GameCore::AI::Economic::Spend(FixedPointT<8u>, GameCore::AI::Economic::SAVINGS_TYPE)@plt>
    0x208859b: add    rsp,0x10
    0x208859f: pop    rbx
    0x20885a0: pop    r14
    0x20885a2: pop    rbp
    0x20885a3: ret
    */
    xp2::unimplemented(0x20884e0);
}

// XP2 pending 0x2092ef0
void DiplomaticDelegationEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x2092ef0: ret
    */
    xp2::unimplemented(0x2092ef0);
}

// XP2 pending 0x2092f00
GameCore::FixedPoint DiplomaticDelegationEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, unsigned int & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x2092f00: push   rbx
    0x2092f01: mov    rbx,rdi
    0x2092f04: xor    esi,esi
    0x2092f06: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2092f0b: mov    rax,rbx
    0x2092f0e: pop    rbx
    0x2092f0f: ret
    */
    xp2::unimplemented(0x2092f00);
}

} // namespace GameCore::AI
