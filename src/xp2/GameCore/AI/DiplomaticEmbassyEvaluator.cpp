#include "xp2/GameCore/AI/DiplomaticEmbassyEvaluator.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20885b0
GameCore::FixedPoint DiplomaticEmbassyEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x20885b0: push   r15
    0x20885b2: push   r14
    0x20885b4: push   r12
    0x20885b6: push   rbx
    0x20885b7: sub    rsp,0x18
    0x20885bb: mov    r14,rcx
    0x20885be: mov    r15,rdx
    0x20885c1: mov    rbx,rdi
    0x20885c4: mov    r12,QWORD PTR [rip+0x1a8162d]        # 3b09bf8 <GameCore::AI::INDEX_DIPLOACTION_RESIDENT_EMBASSY-0xf6dbc>
    0x20885cb: mov    r8d,DWORD PTR [r12]
    0x20885cf: call   1ec45b0 <GameCore::AI::DiploActions::GetActionCost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x20885d4: mov    r8d,DWORD PTR [r12]
    0x20885d8: mov    DWORD PTR [rsp],0x1
    0x20885df: lea    r12,[rsp+0x10]
    0x20885e4: xor    r9d,r9d
    0x20885e7: mov    rdi,r12
    0x20885ea: mov    rdx,r15
    0x20885ed: mov    rcx,r14
    0x20885f0: call   1f46f80 <GameCore::AI::DiploActions::GetThreatValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x20885f5: mov    rdi,rbx
    0x20885f8: mov    rsi,r12
    0x20885fb: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x2088600: mov    rax,rbx
    0x2088603: add    rsp,0x18
    0x2088607: pop    rbx
    0x2088608: pop    r12
    0x208860a: pop    r14
    0x208860c: pop    r15
    0x208860e: ret
    */
    xp2::unimplemented(0x20885b0);
}

// XP2 pending 0x2088610
GameCore::FixedPoint DiplomaticEmbassyEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x2088610: push   rbp
    0x2088611: push   r15
    0x2088613: push   r14
    0x2088615: push   r13
    0x2088617: push   r12
    0x2088619: push   rbx
    0x208861a: sub    rsp,0x38
    0x208861e: mov    r12,rcx
    0x2088621: mov    rbx,rdx
    0x2088624: mov    r13,rsi
    0x2088627: mov    QWORD PTR [rsp+0x18],rdi
    0x208862c: mov    rbp,QWORD PTR [rip+0x1a815c5]        # 3b09bf8 <GameCore::AI::INDEX_DIPLOACTION_RESIDENT_EMBASSY-0xf6dbc>
    0x2088633: mov    r8d,DWORD PTR [rbp+0x0]
    0x2088637: lea    r14,[rsp+0x10]
    0x208863c: mov    rdi,r14
    0x208863f: call   1f69890 <GameCore::AI::DiploActions::GetActionWorth(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x2088644: mov    r8d,DWORD PTR [rbp+0x0]
    0x2088648: mov    DWORD PTR [rsp],0x1
    0x208864f: lea    r15,[rsp+0x30]
    0x2088654: xor    r9d,r9d
    0x2088657: mov    rdi,r15
    0x208865a: mov    rdx,rbx
    0x208865d: mov    rcx,r12
    0x2088660: call   1f46f80 <GameCore::AI::DiploActions::GetThreatValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x2088665: mov    rdi,r14
    0x2088668: mov    rsi,r15
    0x208866b: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2088670: mov    rax,QWORD PTR [rip+0x1a91f91]        # 3b1a608 <GameCore::AI::ms_bForceDelegationWithHuman-0xe6369>
    0x2088677: cmp    BYTE PTR [rax],0x0
    0x208867a: je     2088694
    0x208867c: mov    rdi,r13
    0x208867f: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2088684: test   al,al
    0x2088686: jne    2088694
    0x2088688: mov    rdi,rbx
    0x208868b: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2088690: test   al,al
    0x2088692: jne    2088705
    0x2088694: mov    rax,QWORD PTR [rip+0x1a86c1d]        # 3b0f2b8 <GameCore::AI::ms_bForceDelegationWithAI-0xf16ba>
    0x208869b: cmp    BYTE PTR [rax],0x0
    0x208869e: je     20886b8
    0x20886a0: mov    rdi,r13
    0x20886a3: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x20886a8: test   al,al
    0x20886aa: jne    20886b8
    0x20886ac: mov    rdi,rbx
    0x20886af: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x20886b4: test   al,al
    0x20886b6: je     2088705
    0x20886b8: mov    rax,QWORD PTR [r12]
    0x20886bc: mov    rbp,QWORD PTR [rax+0x38]
    0x20886c0: mov    rdi,rbx
    0x20886c3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20886c8: mov    rdi,r12
    0x20886cb: mov    esi,eax
    0x20886cd: call   rbp
    0x20886cf: xor    ecx,ecx
    0x20886d1: test   al,al
    0x20886d3: mov    esi,0x14
    0x20886d8: cmove  esi,ecx
    0x20886db: lea    rbx,[rsp+0x30]
    0x20886e0: mov    rdi,rbx
    0x20886e3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20886e8: lea    rbp,[rsp+0x10]
    0x20886ed: mov    rdi,rbp
    0x20886f0: mov    rsi,rbx
    0x20886f3: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20886f8: mov    rbx,QWORD PTR [rsp+0x18]
    0x20886fd: mov    rdi,rbx
    0x2088700: mov    rsi,rbp
    0x2088703: jmp    2088755
    0x2088705: mov    esi,0x14
    0x208870a: mov    rdi,r15
    0x208870d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2088712: lea    rbx,[rsp+0x20]
    0x2088717: mov    esi,0x14
    0x208871c: mov    rdi,rbx
    0x208871f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2088724: lea    rbp,[rsp+0x28]
    0x2088729: lea    rsi,[rsp+0x10]
    0x208872e: mov    rdi,rbp
    0x2088731: mov    rdx,rbx
    0x2088734: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2088739: mov    rdi,r15
    0x208873c: mov    rsi,rbp
    0x208873f: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2088744: test   al,al
    0x2088746: cmovne r15,rbp
    0x208874a: mov    rbx,QWORD PTR [rsp+0x18]
    0x208874f: mov    rdi,rbx
    0x2088752: mov    rsi,r15
    0x2088755: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x208875a: mov    rax,rbx
    0x208875d: add    rsp,0x38
    0x2088761: pop    rbx
    0x2088762: pop    r12
    0x2088764: pop    r13
    0x2088766: pop    r14
    0x2088768: pop    r15
    0x208876a: pop    rbp
    0x208876b: ret
    */
    xp2::unimplemented(0x2088610);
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

} // namespace xp2::GameCore::AI
