#include "GameCore/AI/DiplomaticEmbassyEvaluator.hpp"
#include "GameCore/Game/Initialization.hpp"

#include "GameCore/AI/DiploActions/Functions.hpp"
#include "GameCore/AI/DiplomaticDelegationEvaluator.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/GlobalAi.hpp"

#include <algorithm>

namespace GameCore::AI {

// Linux XP2 RVA 0x20885b0
GameCore::FixedPoint DiplomaticEmbassyEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    const auto action = GlobalAi::Get().indices.diplomacy.DIPLOACTION_RESIDENT_EMBASSY;
    auto value = DiploActions::GetActionCost(owner, other, diplo, action);
    value -= DiploActions::GetThreatValue(owner, other, diplo, action, DiploActions::ActionScaling::MINOR, true);
    return value;
}

// Linux XP2 RVA 0x2088610
GameCore::FixedPoint DiplomaticEmbassyEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    const auto action = GlobalAi::Get().indices.diplomacy.DIPLOACTION_RESIDENT_EMBASSY;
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

// XP2 pending 0x2088770
bool DiplomaticEmbassyEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    /* XP2 assembly
    0x2088770: push   rbp
    0x2088771: push   r15
    0x2088773: push   r14
    0x2088775: push   r13
    0x2088777: push   r12
    0x2088779: push   rbx
    0x208877a: sub    rsp,0x18
    0x208877e: mov    r14,rsi
    0x2088781: mov    r15,rdi
    0x2088784: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x2088789: mov    rbp,QWORD PTR [rip+0x1a81468]        # 3b09bf8 <GameCore::AI::INDEX_DIPLOACTION_RESIDENT_EMBASSY-0xf6dbc>
    0x2088790: mov    esi,DWORD PTR [rbp+0x0]
    0x2088793: mov    rdi,rax
    0x2088796: call   1e088e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::At(unsigned int) const@plt>
    0x208879b: mov    r12,rax
    0x208879e: mov    rdi,r15
    0x20887a1: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20887a6: mov    rbx,rax
    0x20887a9: mov    rdi,r14
    0x20887ac: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20887b1: mov    rdi,rbx
    0x20887b4: mov    esi,eax
    0x20887b6: call   1fb9180 <GameCore::Player::Diplomacy::HasEmbassyAt(GameCore::PlayerTypes) const@plt>
    0x20887bb: test   al,al
    0x20887bd: jne    20888ac
    0x20887c3: mov    rdi,r15
    0x20887c6: call   1ee1290 <GameCore::Player::Instance::GetEconomicAI() const@plt>
    0x20887cb: mov    r13,rax
    0x20887ce: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x20887d3: mov    rbx,rax
    0x20887d6: mov    rdi,r12
    0x20887d9: call   1f57d50 <GameCore::Definition::DiplomaticAction::GetDiplomaticActionTypeHash() const@plt>
    0x20887de: mov    rdi,rbx
    0x20887e1: mov    esi,eax
    0x20887e3: call   1f25ba0 <GameCore::Rules::Economic::Instance::GetDiplomaticActionCost(unsigned int)@plt>
    0x20887e8: lea    r12,[rsp+0x10]
    0x20887ed: mov    rdi,r12
    0x20887f0: mov    esi,eax
    0x20887f2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20887f7: lea    rbx,[rsp+0x8]
    0x20887fc: movss  xmm0,DWORD PTR [rip+0xd73b50]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x2088804: mov    rdi,rbx
    0x2088807: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x208880c: mov    edx,0x2
    0x2088811: mov    rdi,r13
    0x2088814: mov    rsi,r12
    0x2088817: mov    rcx,rbx
    0x208881a: call   1fa7f40 <GameCore::AI::Economic::CanAfford(FixedPointT<8u>, GameCore::AI::Economic::SAVINGS_TYPE, FixedPointT<8u>) const@plt>
    0x208881f: test   al,al
    0x2088821: je     20888ac
    0x2088827: mov    rdi,r15
    0x208882a: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x208882f: mov    r12,rax
    0x2088832: mov    ebp,DWORD PTR [rbp+0x0]
    0x2088835: mov    rdi,r14
    0x2088838: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208883d: xor    ebx,ebx
    0x208883f: mov    ecx,0x0
    0x2088844: mov    r8d,0x0
    0x208884a: mov    r9d,0x0
    0x2088850: mov    rdi,r12
    0x2088853: mov    esi,ebp
    0x2088855: mov    edx,eax
    0x2088857: push   0x1
    0x2088859: push   0x0
    0x208885b: call   1f32520 <GameCore::Player::Diplomacy::IsDiplomaticActionValid(GameCore::AI::DiplomaticActions, GameCore::PlayerTypes, bool, bool, bool, Data::TypedVariantMap*, bool) const@plt>
    0x2088860: add    rsp,0x10
    0x2088864: test   al,al
    0x2088866: je     20888ae
    0x2088868: mov    rdi,r15
    0x208886b: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2088870: mov    rbx,rax
    0x2088873: mov    rdi,r14
    0x2088876: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208887b: mov    rdi,rbx
    0x208887e: mov    esi,eax
    0x2088880: call   1f6f310 <GameCore::Player::Diplomacy::GetLastTurnOfferedDeal(GameCore::PlayerTypes) const@plt>
    0x2088885: mov    ebx,eax
    0x2088887: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x208888c: mov    rdi,rax
    0x208888f: call   1f56200 <GameCore::Game::GlobalParameters::AI_TURNS_BETWEEN_PEACE_OFFERS() const@plt>
    0x2088894: mov    ebp,eax
    0x2088896: add    ebp,ebx
    0x2088898: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x208889d: mov    rdi,rax
    0x20888a0: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x20888a5: cmp    ebp,eax
    0x20888a7: setl   bl
    0x20888aa: jmp    20888ae
    0x20888ac: xor    ebx,ebx
    0x20888ae: mov    eax,ebx
    0x20888b0: add    rsp,0x18
    0x20888b4: pop    rbx
    0x20888b5: pop    r12
    0x20888b7: pop    r13
    0x20888b9: pop    r14
    0x20888bb: pop    r15
    0x20888bd: pop    rbp
    0x20888be: ret
    */
    xp2::unimplemented(0x2088770);
}

// XP2 pending 0x20888c0
void DiplomaticEmbassyEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x20888c0: push   rbp
    0x20888c1: push   r14
    0x20888c3: push   rbx
    0x20888c4: sub    rsp,0x10
    0x20888c8: mov    rbx,rsi
    0x20888cb: mov    r14,rdi
    0x20888ce: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20888d3: mov    ebp,eax
    0x20888d5: mov    rdi,rbx
    0x20888d8: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20888dd: mov    edx,0x1
    0x20888e2: mov    edi,ebp
    0x20888e4: mov    esi,eax
    0x20888e6: call   1f13730 <GameCore::Diplomacy::Action::SetEmbassy::Create(GameCore::PlayerTypes, GameCore::PlayerTypes, bool)@plt>
    0x20888eb: mov    rdi,rax
    0x20888ee: call   1f3a160 <GameCore::Diplomacy::Manager::SendAction(GameCore::Diplomacy::Action::Instance*)@plt>
    0x20888f3: mov    rdi,r14
    0x20888f6: call   1e9d610 <GameCore::Player::Instance::EditDiplomacy()@plt>
    0x20888fb: mov    rbp,rax
    0x20888fe: mov    rdi,rbx
    0x2088901: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2088906: mov    ebx,eax
    0x2088908: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x208890d: mov    rdi,rax
    0x2088910: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2088915: mov    rdi,rbp
    0x2088918: mov    esi,ebx
    0x208891a: mov    edx,eax
    0x208891c: call   1f53ae0 <GameCore::Player::Diplomacy::SetLastTurnOfferedDeal(GameCore::PlayerTypes, int)@plt>
    0x2088921: mov    rdi,r14
    0x2088924: call   1f3b350 <GameCore::Player::Instance::GetEconomicAI()@plt>
    0x2088929: mov    rbx,rax
    0x208892c: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x2088931: mov    rbp,rax
    0x2088934: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x2088939: mov    rcx,QWORD PTR [rip+0x1a812b8]        # 3b09bf8 <GameCore::AI::INDEX_DIPLOACTION_RESIDENT_EMBASSY-0xf6dbc>
    0x2088940: mov    esi,DWORD PTR [rcx]
    0x2088942: mov    rdi,rax
    0x2088945: call   1e088e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::At(unsigned int) const@plt>
    0x208894a: mov    rdi,rax
    0x208894d: call   1f57d50 <GameCore::Definition::DiplomaticAction::GetDiplomaticActionTypeHash() const@plt>
    0x2088952: mov    rdi,rbp
    0x2088955: mov    esi,eax
    0x2088957: call   1f25ba0 <GameCore::Rules::Economic::Instance::GetDiplomaticActionCost(unsigned int)@plt>
    0x208895c: lea    rbp,[rsp+0x8]
    0x2088961: mov    rdi,rbp
    0x2088964: mov    esi,eax
    0x2088966: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208896b: mov    edx,0x1
    0x2088970: mov    rdi,rbx
    0x2088973: mov    rsi,rbp
    0x2088976: call   1ec2450 <GameCore::AI::Economic::Spend(FixedPointT<8u>, GameCore::AI::Economic::SAVINGS_TYPE)@plt>
    0x208897b: add    rsp,0x10
    0x208897f: pop    rbx
    0x2088980: pop    r14
    0x2088982: pop    rbp
    0x2088983: ret
    */
    xp2::unimplemented(0x20888c0);
}

// XP2 pending 0x2091d30
void DiplomaticEmbassyEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x2091d30: ret
    */
    xp2::unimplemented(0x2091d30);
}

// XP2 pending 0x2091d80
GameCore::FixedPoint DiplomaticEmbassyEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, unsigned int & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x2091d80: push   rbx
    0x2091d81: mov    rbx,rdi
    0x2091d84: xor    esi,esi
    0x2091d86: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2091d8b: mov    rax,rbx
    0x2091d8e: pop    rbx
    0x2091d8f: ret
    */
    xp2::unimplemented(0x2091d80);
}

} // namespace GameCore::AI
