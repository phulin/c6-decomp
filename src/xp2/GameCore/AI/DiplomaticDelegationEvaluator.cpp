#include "xp2/GameCore/AI/DiplomaticDelegationEvaluator.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20881d0
GameCore::FixedPoint DiplomaticDelegationEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x20881d0: push   r15
    0x20881d2: push   r14
    0x20881d4: push   r12
    0x20881d6: push   rbx
    0x20881d7: sub    rsp,0x18
    0x20881db: mov    r14,rcx
    0x20881de: mov    r15,rdx
    0x20881e1: mov    rbx,rdi
    0x20881e4: mov    r12,QWORD PTR [rip+0x1a8ba25]        # 3b13c10 <GameCore::AI::INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION-0xecd78>
    0x20881eb: mov    r8d,DWORD PTR [r12]
    0x20881ef: call   1ec45b0 <GameCore::AI::DiploActions::GetActionCost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x20881f4: mov    r8d,DWORD PTR [r12]
    0x20881f8: mov    DWORD PTR [rsp],0x1
    0x20881ff: lea    r12,[rsp+0x10]
    0x2088204: xor    r9d,r9d
    0x2088207: mov    rdi,r12
    0x208820a: mov    rdx,r15
    0x208820d: mov    rcx,r14
    0x2088210: call   1f46f80 <GameCore::AI::DiploActions::GetThreatValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x2088215: mov    rdi,rbx
    0x2088218: mov    rsi,r12
    0x208821b: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x2088220: mov    rax,rbx
    0x2088223: add    rsp,0x18
    0x2088227: pop    rbx
    0x2088228: pop    r12
    0x208822a: pop    r14
    0x208822c: pop    r15
    0x208822e: ret
    */
    xp2::unimplemented(0x20881d0);
}

// XP2 pending 0x2088230
GameCore::FixedPoint DiplomaticDelegationEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x2088230: push   rbp
    0x2088231: push   r15
    0x2088233: push   r14
    0x2088235: push   r13
    0x2088237: push   r12
    0x2088239: push   rbx
    0x208823a: sub    rsp,0x38
    0x208823e: mov    r12,rcx
    0x2088241: mov    rbx,rdx
    0x2088244: mov    r13,rsi
    0x2088247: mov    QWORD PTR [rsp+0x18],rdi
    0x208824c: mov    rbp,QWORD PTR [rip+0x1a8b9bd]        # 3b13c10 <GameCore::AI::INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION-0xecd78>
    0x2088253: mov    r8d,DWORD PTR [rbp+0x0]
    0x2088257: lea    r14,[rsp+0x10]
    0x208825c: mov    rdi,r14
    0x208825f: call   1f69890 <GameCore::AI::DiploActions::GetActionWorth(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x2088264: mov    r8d,DWORD PTR [rbp+0x0]
    0x2088268: mov    DWORD PTR [rsp],0x1
    0x208826f: lea    r15,[rsp+0x30]
    0x2088274: xor    r9d,r9d
    0x2088277: mov    rdi,r15
    0x208827a: mov    rdx,rbx
    0x208827d: mov    rcx,r12
    0x2088280: call   1f46f80 <GameCore::AI::DiploActions::GetThreatValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x2088285: mov    rdi,r14
    0x2088288: mov    rsi,r15
    0x208828b: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2088290: mov    rax,QWORD PTR [rip+0x1a92371]        # 3b1a608 <GameCore::AI::ms_bForceDelegationWithHuman-0xe6369>
    0x2088297: cmp    BYTE PTR [rax],0x0
    0x208829a: je     20882b4
    0x208829c: mov    rdi,r13
    0x208829f: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x20882a4: test   al,al
    0x20882a6: jne    20882b4
    0x20882a8: mov    rdi,rbx
    0x20882ab: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x20882b0: test   al,al
    0x20882b2: jne    2088325
    0x20882b4: mov    rax,QWORD PTR [rip+0x1a86ffd]        # 3b0f2b8 <GameCore::AI::ms_bForceDelegationWithAI-0xf16ba>
    0x20882bb: cmp    BYTE PTR [rax],0x0
    0x20882be: je     20882d8
    0x20882c0: mov    rdi,r13
    0x20882c3: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x20882c8: test   al,al
    0x20882ca: jne    20882d8
    0x20882cc: mov    rdi,rbx
    0x20882cf: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x20882d4: test   al,al
    0x20882d6: je     2088325
    0x20882d8: mov    rax,QWORD PTR [r12]
    0x20882dc: mov    rbp,QWORD PTR [rax+0x38]
    0x20882e0: mov    rdi,rbx
    0x20882e3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20882e8: mov    rdi,r12
    0x20882eb: mov    esi,eax
    0x20882ed: call   rbp
    0x20882ef: xor    ecx,ecx
    0x20882f1: test   al,al
    0x20882f3: mov    esi,0x14
    0x20882f8: cmove  esi,ecx
    0x20882fb: lea    rbx,[rsp+0x30]
    0x2088300: mov    rdi,rbx
    0x2088303: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2088308: lea    rbp,[rsp+0x10]
    0x208830d: mov    rdi,rbp
    0x2088310: mov    rsi,rbx
    0x2088313: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2088318: mov    rbx,QWORD PTR [rsp+0x18]
    0x208831d: mov    rdi,rbx
    0x2088320: mov    rsi,rbp
    0x2088323: jmp    2088375
    0x2088325: mov    esi,0x14
    0x208832a: mov    rdi,r15
    0x208832d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2088332: lea    rbx,[rsp+0x20]
    0x2088337: mov    esi,0x14
    0x208833c: mov    rdi,rbx
    0x208833f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2088344: lea    rbp,[rsp+0x28]
    0x2088349: lea    rsi,[rsp+0x10]
    0x208834e: mov    rdi,rbp
    0x2088351: mov    rdx,rbx
    0x2088354: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2088359: mov    rdi,r15
    0x208835c: mov    rsi,rbp
    0x208835f: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2088364: test   al,al
    0x2088366: cmovne r15,rbp
    0x208836a: mov    rbx,QWORD PTR [rsp+0x18]
    0x208836f: mov    rdi,rbx
    0x2088372: mov    rsi,r15
    0x2088375: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x208837a: mov    rax,rbx
    0x208837d: add    rsp,0x38
    0x2088381: pop    rbx
    0x2088382: pop    r12
    0x2088384: pop    r13
    0x2088386: pop    r14
    0x2088388: pop    r15
    0x208838a: pop    rbp
    0x208838b: ret
    */
    xp2::unimplemented(0x2088230);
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

} // namespace xp2::GameCore::AI
