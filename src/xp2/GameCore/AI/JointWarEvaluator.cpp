#include "xp2/GameCore/AI/JointWarEvaluator.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x2088990
GameCore::FixedPoint JointWarEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic *) {
    /* XP2 assembly
    0x2088990: push   rbx
    0x2088991: mov    rbx,rdi
    0x2088994: xor    esi,esi
    0x2088996: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208899b: mov    rax,rbx
    0x208899e: pop    rbx
    0x208899f: ret
    */
    xp2::unimplemented(0x2088990);
}

// XP2 pending 0x20889a0
GameCore::FixedPoint JointWarEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x20889a0: push   rbp
    0x20889a1: push   r15
    0x20889a3: push   r14
    0x20889a5: push   r13
    0x20889a7: push   r12
    0x20889a9: push   rbx
    0x20889aa: sub    rsp,0x28
    0x20889ae: mov    r13,rcx
    0x20889b1: mov    QWORD PTR [rsp+0x18],rdx
    0x20889b6: mov    QWORD PTR [rsp+0x8],rdi
    0x20889bb: mov    QWORD PTR [rsp+0x10],rsi
    0x20889c0: mov    rdi,rsi
    0x20889c3: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20889c8: mov    rbp,rax
    0x20889cb: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20889d0: mov    rdi,rax
    0x20889d3: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x20889d8: add    eax,0xfffffffb
    0x20889db: mov    DWORD PTR [rsp+0x4],eax
    0x20889df: mov    r12d,0x1
    0x20889e5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20889f0: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20889f5: mov    rdi,rax
    0x20889f8: call   1fb9790 <GameCore::Player::Manager::GetAliveMajorsCount() const@plt>
    0x20889fd: cmp    r12d,eax
    0x2088a00: jg     2088b60
    0x2088a06: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2088a0b: mov    rdi,rax
    0x2088a0e: call   1f67580 <GameCore::Player::Manager::GetAliveMajorIDs() const@plt>
    0x2088a13: mov    rbx,rax
    0x2088a16: mov    rdi,rbx
    0x2088a19: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2088a1e: mov    r14,rax
    0x2088a21: mov    rdi,rbx
    0x2088a24: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2088a29: mov    r15,rax
    0x2088a2c: mov    ebx,0xffffffff
    0x2088a31: cmp    r14,r15
    0x2088a34: je     2088a83
    0x2088a36: cs nop WORD PTR [rax+rax*1+0x0]
    0x2088a40: mov    esi,DWORD PTR [r14]
    0x2088a43: mov    rdi,r13
    0x2088a46: call   1f1b670 <GameCore::AI::Diplomatic::GetThreatRanking(GameCore::PlayerTypes) const@plt>
    0x2088a4b: cmp    eax,r12d
    0x2088a4e: jne    2088a70
    0x2088a50: mov    esi,DWORD PTR [r14]
    0x2088a53: mov    rdi,rbp
    0x2088a56: call   1e083b0 <GameCore::Player::Diplomacy::HasBeenDenouncedBy(GameCore::PlayerTypes) const@plt>
    0x2088a5b: test   al,al
    0x2088a5d: jne    2088a80
    0x2088a5f: mov    esi,DWORD PTR [r14]
    0x2088a62: mov    rdi,rbp
    0x2088a65: call   1faee20 <GameCore::Player::Diplomacy::GetDenouncedTurn(GameCore::PlayerTypes) const@plt>
    0x2088a6a: cmp    eax,DWORD PTR [rsp+0x4]
    0x2088a6e: jl     2088a80
    0x2088a70: add    r14,0x4
    0x2088a74: cmp    r15,r14
    0x2088a77: jne    2088a40
    0x2088a79: jmp    2088a83
    0x2088a7b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2088a80: mov    ebx,DWORD PTR [r14]
    0x2088a83: add    r12d,0x1
    0x2088a87: cmp    ebx,0xffffffff
    0x2088a8a: je     20889f0
    0x2088a90: call   1f58e90 <GameCore::Game::DiplomaticRelations::Get()@plt>
    0x2088a95: mov    rdi,QWORD PTR [rsp+0x18]
    0x2088a9a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2088a9f: cmp    ebx,eax
    0x2088aa1: je     2088b65
    0x2088aa7: mov    rdi,r13
    0x2088aaa: call   1e08e50 <GameCore::AI::Diplomatic::GetDiploActionEvaluators() const@plt>
    0x2088aaf: mov    rdi,rax
    0x2088ab2: mov    esi,ebx
    0x2088ab4: call   1e00e80 <GameCore::AI::ActionEvalVector::operator[](int) const@plt>
    0x2088ab9: mov    r12,QWORD PTR [rsp+0x8]
    0x2088abe: mov    rdi,r12
    0x2088ac1: mov    rsi,rax
    0x2088ac4: call   1f47f70 <GameCore::AI::DiplomaticActionHandler::GetWarValue() const@plt>
    0x2088ac9: mov    rdi,r13
    0x2088acc: call   1e08e50 <GameCore::AI::Diplomatic::GetDiploActionEvaluators() const@plt>
    0x2088ad1: mov    rdi,rax
    0x2088ad4: mov    esi,ebx
    0x2088ad6: call   1e00e80 <GameCore::AI::ActionEvalVector::operator[](int) const@plt>
    0x2088adb: mov    r14,rsp
    0x2088ade: mov    rdi,r14
    0x2088ae1: mov    rsi,rax
    0x2088ae4: call   1e45410 <GameCore::AI::DiplomaticActionHandler::GetWarCost() const@plt>
    0x2088ae9: mov    rdi,r12
    0x2088aec: mov    rsi,r14
    0x2088aef: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2088af4: mov    rbp,QWORD PTR [rsp+0x10]
    0x2088af9: mov    rdi,rbp
    0x2088afc: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x2088b01: lea    r15,[rsp+0x20]
    0x2088b06: mov    rdi,r15
    0x2088b09: mov    rsi,rax
    0x2088b0c: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x2088b11: mov    r14,rsp
    0x2088b14: mov    esi,0x1d3fe969
    0x2088b19: xor    ecx,ecx
    0x2088b1b: mov    rdi,r14
    0x2088b1e: mov    rdx,r15
    0x2088b21: mov    r8,rbp
    0x2088b24: mov    r9d,ebx
    0x2088b27: call   1f221d0 <GameCore::AI::ValueManager::WarmongerCost(GameCore::WarTypes, FixedPointT<8u>, int, GameCore::Player::Instance const&, GameCore::PlayerTypes)@plt>
    0x2088b2c: mov    rdi,r12
    0x2088b2f: mov    rsi,r14
    0x2088b32: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2088b37: mov    rbx,rsp
    0x2088b3a: xor    esi,esi
    0x2088b3c: mov    rdi,rbx
    0x2088b3f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2088b44: mov    rdi,r12
    0x2088b47: mov    rsi,rbx
    0x2088b4a: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2088b4f: mov    rbx,rsp
    0x2088b52: test   al,al
    0x2088b54: je     2088b79
    0x2088b56: movss  xmm0,DWORD PTR [rip+0xd737f6]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x2088b5e: jmp    2088b81
    0x2088b60: call   1f58e90 <GameCore::Game::DiplomaticRelations::Get()@plt>
    0x2088b65: xor    esi,esi
    0x2088b67: mov    rbx,QWORD PTR [rsp+0x8]
    0x2088b6c: mov    rdi,rbx
    0x2088b6f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2088b74: mov    rax,rbx
    0x2088b77: jmp    2088b97
    0x2088b79: movss  xmm0,DWORD PTR [rip+0xd737c7]        # 2dfc348 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x98>
    0x2088b81: mov    rdi,rbx
    0x2088b84: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x2088b89: mov    rdi,r12
    0x2088b8c: mov    rsi,rbx
    0x2088b8f: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x2088b94: mov    rax,r12
    0x2088b97: add    rsp,0x28
    0x2088b9b: pop    rbx
    0x2088b9c: pop    r12
    0x2088b9e: pop    r13
    0x2088ba0: pop    r14
    0x2088ba2: pop    r15
    0x2088ba4: pop    rbp
    0x2088ba5: ret
    */
    xp2::unimplemented(0x20889a0);
}

// XP2 pending 0x2088bb0
bool JointWarEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    /* XP2 assembly
    0x2088bb0: xor    eax,eax
    0x2088bb2: ret
    */
    xp2::unimplemented(0x2088bb0);
}

// XP2 pending 0x2088bc0
void JointWarEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x2088bc0: ret
    */
    xp2::unimplemented(0x2088bc0);
}

// XP2 pending 0x2088bd0
GameCore::FixedPoint JointWarEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, unsigned int & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x2088bd0: push   rbp
    0x2088bd1: push   r15
    0x2088bd3: push   r14
    0x2088bd5: push   r13
    0x2088bd7: push   r12
    0x2088bd9: push   rbx
    0x2088bda: sub    rsp,0x78
    0x2088bde: mov    r14d,r9d
    0x2088be1: mov    r12,r8
    0x2088be4: mov    r15,rsi
    0x2088be7: mov    rbp,rdi
    0x2088bea: mov    ebx,DWORD PTR [rcx]
    0x2088bec: cmp    ebx,0xffffffff
    0x2088bef: je     2088cbe
    0x2088bf5: mov    rdi,r15
    0x2088bf8: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2088bfd: mov    rdi,rax
    0x2088c00: mov    r13d,ebx
    0x2088c03: mov    esi,ebx
    0x2088c05: call   1fb9448 <GameCore::Player::Diplomacy::HasMet(GameCore::PlayerTypes) const@plt>
    0x2088c0a: test   al,al
    0x2088c0c: je     2088cc4
    0x2088c12: mov    QWORD PTR [rsp+0x10],rbp
    0x2088c17: mov    DWORD PTR [rsp+0x1c],r14d
    0x2088c1c: mov    QWORD PTR [rsp+0x20],r15
    0x2088c21: mov    rdi,r15
    0x2088c24: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2088c29: mov    rdi,rax
    0x2088c2c: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x2088c31: mov    rdi,rax
    0x2088c34: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x2088c39: mov    rbp,rax
    0x2088c3c: mov    rdi,rbp
    0x2088c3f: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2088c44: mov    rbx,rax
    0x2088c47: mov    rdi,rbp
    0x2088c4a: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2088c4f: mov    r14,rax
    0x2088c52: cmp    rbx,r14
    0x2088c55: je     2088c8d
    0x2088c57: add    r14,0xffffffffffffff20
    0x2088c5e: xor    ebp,ebp
    0x2088c60: mov    rdi,rbx
    0x2088c63: call   1ecc860 <GameCore::AI::CityKnowledge::GetOwner() const@plt>
    0x2088c68: lea    rdx,[rbx+0xe0]
    0x2088c6f: mov    cl,0x1
    0x2088c71: cmp    eax,r13d
    0x2088c74: je     2088c78
    0x2088c76: mov    ecx,ebp
    0x2088c78: je     2088c84
    0x2088c7a: cmp    r14,rbx
    0x2088c7d: mov    rbx,rdx
    0x2088c80: mov    ebp,ecx
    0x2088c82: jne    2088c60
    0x2088c84: test   cl,0x1
    0x2088c87: jne    2088e59
    0x2088c8d: cmp    DWORD PTR [rsp+0x1c],0x1
    0x2088c92: jne    2088e3d
    0x2088c98: lea    rbx,[rsp+0x38]
    0x2088c9d: mov    esi,0xffffffff
    0x2088ca2: mov    rdi,rbx
    0x2088ca5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2088caa: mov    rsi,QWORD PTR [rip+0x1a836d7]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x2088cb1: mov    rbp,QWORD PTR [rsp+0x10]
    0x2088cb6: mov    rdi,rbp
    0x2088cb9: jmp    2088f7a
    0x2088cbe: cmp    r14d,0x1
    0x2088cc2: jne    2088cd8
    0x2088cc4: mov    rsi,QWORD PTR [rip+0x1a836bd]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x2088ccb: mov    rdi,rbp
    0x2088cce: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2088cd3: jmp    2088f82
    0x2088cd8: mov    QWORD PTR [rsp+0x28],rdx
    0x2088cdd: mov    QWORD PTR [rsp+0x50],rcx
    0x2088ce2: mov    DWORD PTR [rsp+0x1c],r14d
    0x2088ce7: mov    QWORD PTR [rsp+0x58],r12
    0x2088cec: mov    QWORD PTR [rsp+0x10],rbp
    0x2088cf1: mov    rdi,r15
    0x2088cf4: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2088cf9: mov    r14,rax
    0x2088cfc: mov    QWORD PTR [rsp+0x20],r15
    0x2088d01: mov    rdi,r15
    0x2088d04: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x2088d09: mov    r15,rax
    0x2088d0c: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2088d11: mov    rdi,rax
    0x2088d14: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2088d19: mov    r12d,eax
    0x2088d1c: add    r12d,0xfffffffb
    0x2088d20: mov    ebp,0x1
    0x2088d25: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2088d30: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2088d35: mov    rdi,rax
    0x2088d38: call   1fb9790 <GameCore::Player::Manager::GetAliveMajorsCount() const@plt>
    0x2088d3d: cmp    ebp,eax
    0x2088d3f: jg     2088e3d
    0x2088d45: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2088d4a: mov    rdi,rax
    0x2088d4d: call   1f67580 <GameCore::Player::Manager::GetAliveMajorIDs() const@plt>
    0x2088d52: mov    rbx,rax
    0x2088d55: mov    rdi,rbx
    0x2088d58: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2088d5d: mov    r13,rax
    0x2088d60: mov    rdi,rbx
    0x2088d63: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2088d68: mov    rbx,rax
    0x2088d6b: mov    eax,0xffffffff
    0x2088d70: cmp    r13,rbx
    0x2088d73: je     2088de4
    0x2088d75: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2088d80: mov    esi,DWORD PTR [r13+0x0]
    0x2088d84: mov    rdi,r15
    0x2088d87: call   1f1b670 <GameCore::AI::Diplomatic::GetThreatRanking(GameCore::PlayerTypes) const@plt>
    0x2088d8c: cmp    eax,ebp
    0x2088d8e: jne    2088dc1
    0x2088d90: mov    esi,DWORD PTR [r13+0x0]
    0x2088d94: mov    rdi,r14
    0x2088d97: call   1e083b0 <GameCore::Player::Diplomacy::HasBeenDenouncedBy(GameCore::PlayerTypes) const@plt>
    0x2088d9c: test   al,al
    0x2088d9e: jne    2088de0
    0x2088da0: mov    esi,DWORD PTR [r13+0x0]
    0x2088da4: mov    rdi,r14
    0x2088da7: call   1ec31a0 <GameCore::Player::Diplomacy::HasDenounced(GameCore::PlayerTypes) const@plt>
    0x2088dac: test   al,al
    0x2088dae: je     2088dc1
    0x2088db0: mov    esi,DWORD PTR [r13+0x0]
    0x2088db4: mov    rdi,r14
    0x2088db7: call   1faee20 <GameCore::Player::Diplomacy::GetDenouncedTurn(GameCore::PlayerTypes) const@plt>
    0x2088dbc: cmp    eax,r12d
    0x2088dbf: jl     2088de0
    0x2088dc1: add    r13,0x4
    0x2088dc5: cmp    rbx,r13
    0x2088dc8: jne    2088d80
    0x2088dca: mov    eax,0xffffffff
    0x2088dcf: jmp    2088de4
    0x2088dd1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2088de0: mov    eax,DWORD PTR [r13+0x0]
    0x2088de4: add    ebp,0x1
    0x2088de7: cmp    eax,0xffffffff
    0x2088dea: je     2088d30
    0x2088df0: mov    r14d,eax
    0x2088df3: call   1f58e90 <GameCore::Game::DiplomaticRelations::Get()@plt>
    0x2088df8: mov    rbx,rax
    0x2088dfb: mov    rdi,QWORD PTR [rsp+0x20]
    0x2088e00: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2088e05: mov    rdi,rbx
    0x2088e08: mov    esi,r14d
    0x2088e0b: mov    edx,eax
    0x2088e0d: call   1e886d0 <GameCore::Game::DiplomaticRelations::IsAtWar(GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x2088e12: test   al,al
    0x2088e14: jne    2088e3d
    0x2088e16: call   1f58e90 <GameCore::Game::DiplomaticRelations::Get()@plt>
    0x2088e1b: mov    rbx,rax
    0x2088e1e: mov    rdi,QWORD PTR [rsp+0x28]
    0x2088e23: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2088e28: mov    rdi,rbx
    0x2088e2b: mov    esi,r14d
    0x2088e2e: mov    edx,eax
    0x2088e30: call   1e886d0 <GameCore::Game::DiplomaticRelations::IsAtWar(GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x2088e35: test   al,al
    0x2088e37: je     2088f94
    0x2088e3d: mov    rsi,QWORD PTR [rip+0x1a83544]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x2088e44: mov    rbx,QWORD PTR [rsp+0x10]
    0x2088e49: mov    rdi,rbx
    0x2088e4c: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2088e51: mov    rax,rbx
    0x2088e54: jmp    2088f85
    0x2088e59: cmp    DWORD PTR [rsp+0x1c],0x0
    0x2088e5e: je     2088ee6
    0x2088e64: cmp    DWORD PTR [r12],0xffffffff
    0x2088e69: mov    rbp,QWORD PTR [rsp+0x20]
    0x2088e6e: je     20890cd
    0x2088e74: mov    rdi,rbp
    0x2088e77: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x2088e7c: lea    r14,[rsp+0x60]
    0x2088e81: mov    rdi,r14
    0x2088e84: mov    rsi,rax
    0x2088e87: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x2088e8c: mov    DWORD PTR [rsp],0x0
    0x2088e93: lea    rbx,[rsp+0x38]
    0x2088e98: mov    esi,0x1d3fe969
    0x2088e9d: mov    ecx,0x5
    0x2088ea2: mov    rdi,rbx
    0x2088ea5: mov    rdx,r14
    0x2088ea8: mov    r8,rbp
    0x2088eab: mov    r9d,r13d
    0x2088eae: call   1ef0190 <GameCore::AI::ValueManager::Value(GameCore::WarTypes, FixedPointT<8u>, int, GameCore::Player::Instance const&, GameCore::PlayerTypes, bool)@plt>
    0x2088eb3: lea    rbp,[rsp+0x30]
    0x2088eb8: mov    esi,0x64
    0x2088ebd: mov    rdi,rbp
    0x2088ec0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2088ec5: mov    rdi,rbp
    0x2088ec8: mov    rsi,rbx
    0x2088ecb: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2088ed0: test   al,al
    0x2088ed2: cmovne rbx,rbp
    0x2088ed6: mov    rbp,QWORD PTR [rsp+0x10]
    0x2088edb: mov    rdi,rbp
    0x2088ede: mov    rsi,rbx
    0x2088ee1: jmp    2088cce
    0x2088ee6: mov    rbx,QWORD PTR [rsp+0x20]
    0x2088eeb: mov    rdi,rbx
    0x2088eee: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x2088ef3: lea    r14,[rsp+0x70]
    0x2088ef8: mov    rdi,r14
    0x2088efb: mov    rsi,rax
    0x2088efe: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x2088f03: mov    DWORD PTR [rsp],0x0
    0x2088f0a: lea    rbp,[rsp+0x30]
    0x2088f0f: mov    esi,0x1d3fe969
    0x2088f14: mov    ecx,0x5
    0x2088f19: mov    rdi,rbp
    0x2088f1c: mov    rdx,r14
    0x2088f1f: mov    r8,rbx
    0x2088f22: mov    r9d,r13d
    0x2088f25: call   1ef0190 <GameCore::AI::ValueManager::Value(GameCore::WarTypes, FixedPointT<8u>, int, GameCore::Player::Instance const&, GameCore::PlayerTypes, bool)@plt>
    0x2088f2a: lea    rbx,[rsp+0x68]
    0x2088f2f: mov    esi,0x64
    0x2088f34: mov    rdi,rbx
    0x2088f37: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2088f3c: mov    rdi,rbx
    0x2088f3f: mov    rsi,rbp
    0x2088f42: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2088f47: test   al,al
    0x2088f49: cmovne rbp,rbx
    0x2088f4d: lea    r14,[rsp+0x38]
    0x2088f52: mov    rdi,r14
    0x2088f55: mov    rsi,rbp
    0x2088f58: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2088f5d: lea    rbx,[rsp+0x30]
    0x2088f62: mov    esi,0xffffffff
    0x2088f67: mov    rdi,rbx
    0x2088f6a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2088f6f: mov    rbp,QWORD PTR [rsp+0x10]
    0x2088f74: mov    rdi,rbp
    0x2088f77: mov    rsi,r14
    0x2088f7a: mov    rdx,rbx
    0x2088f7d: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x2088f82: mov    rax,rbp
    0x2088f85: add    rsp,0x78
    0x2088f89: pop    rbx
    0x2088f8a: pop    r12
    0x2088f8c: pop    r13
    0x2088f8e: pop    r14
    0x2088f90: pop    r15
    0x2088f92: pop    rbp
    0x2088f93: ret
    0x2088f94: mov    r15,QWORD PTR [rsp+0x20]
    0x2088f99: mov    rdi,r15
    0x2088f9c: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2088fa1: mov    QWORD PTR [rsp],0x0
    0x2088fa9: mov    edx,0x1d3fe969
    0x2088fae: mov    ecx,0x1
    0x2088fb3: xor    r8d,r8d
    0x2088fb6: mov    r9d,0xffffffff
    0x2088fbc: mov    rdi,rax
    0x2088fbf: mov    esi,r14d
    0x2088fc2: call   1eabcc0 <GameCore::Player::Diplomacy::CanDeclareWarOn(GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, int, Data::TypedVariantMap*) const@plt>
    0x2088fc7: test   al,al
    0x2088fc9: je     2088fff
    0x2088fcb: mov    rdi,QWORD PTR [rsp+0x28]
    0x2088fd0: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2088fd5: mov    QWORD PTR [rsp],0x0
    0x2088fdd: mov    edx,0x1d3fe969
    0x2088fe2: mov    ecx,0x1
    0x2088fe7: xor    r8d,r8d
    0x2088fea: mov    r9d,0xffffffff
    0x2088ff0: mov    rdi,rax
    0x2088ff3: mov    esi,r14d
    0x2088ff6: call   1eabcc0 <GameCore::Player::Diplomacy::CanDeclareWarOn(GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, int, Data::TypedVariantMap*) const@plt>
    0x2088ffb: test   al,al
    0x2088ffd: jne    2089063
    0x2088fff: mov    rdi,r15
    0x2089002: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2089007: mov    QWORD PTR [rsp],0x0
    0x208900f: mov    edx,0x1d3fe969
    0x2089014: xor    ecx,ecx
    0x2089016: xor    r8d,r8d
    0x2089019: mov    r9d,0xffffffff
    0x208901f: mov    rdi,rax
    0x2089022: mov    esi,r14d
    0x2089025: call   1eabcc0 <GameCore::Player::Diplomacy::CanDeclareWarOn(GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, int, Data::TypedVariantMap*) const@plt>
    0x208902a: test   al,al
    0x208902c: jne    2089063
    0x208902e: mov    rdi,QWORD PTR [rsp+0x28]
    0x2089033: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2089038: mov    QWORD PTR [rsp],0x0
    0x2089040: mov    edx,0x1d3fe969
    0x2089045: xor    ecx,ecx
    0x2089047: xor    r8d,r8d
    0x208904a: mov    r9d,0xffffffff
    0x2089050: mov    rdi,rax
    0x2089053: mov    esi,r14d
    0x2089056: call   1eabcc0 <GameCore::Player::Diplomacy::CanDeclareWarOn(GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, int, Data::TypedVariantMap*) const@plt>
    0x208905b: test   al,al
    0x208905d: je     2088e3d
    0x2089063: call   1f58e90 <GameCore::Game::DiplomaticRelations::Get()@plt>
    0x2089068: mov    rbx,rax
    0x208906b: mov    rdi,QWORD PTR [rsp+0x28]
    0x2089070: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2089075: mov    rdi,rbx
    0x2089078: mov    esi,r14d
    0x208907b: mov    edx,eax
    0x208907d: call   1f495d0 <GameCore::Game::DiplomaticRelations::IsAllied(GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x2089082: test   al,al
    0x2089084: mov    rbp,QWORD PTR [rsp+0x10]
    0x2089089: jne    2088cc4
    0x208908f: mov    rdi,r15
    0x2089092: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2089097: cmp    r14d,eax
    0x208909a: je     2088cc4
    0x20890a0: mov    rdi,QWORD PTR [rsp+0x28]
    0x20890a5: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20890aa: cmp    r14d,eax
    0x20890ad: je     2088cc4
    0x20890b3: mov    rax,QWORD PTR [rsp+0x50]
    0x20890b8: mov    DWORD PTR [rax],r14d
    0x20890bb: mov    r12,QWORD PTR [rsp+0x58]
    0x20890c0: mov    ebx,r14d
    0x20890c3: mov    r14d,DWORD PTR [rsp+0x1c]
    0x20890c8: jmp    2088bf5
    0x20890cd: mov    rbp,QWORD PTR [rsp+0x10]
    0x20890d2: lea    rbx,[rsp+0x38]
    0x20890d7: mov    rdi,rbx
    0x20890da: call   1e146e0 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20890df: mov    esi,0x14
    0x20890e4: mov    rdi,rbx
    0x20890e7: call   1e44ee0 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x20890ec: mov    rsi,QWORD PTR [rip+0x1a8b165]        # 3b14258 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_FORMAL_WAR-0xec77c>
    0x20890f3: lea    rdi,[rsp+0x38]
    0x20890f8: call   1ea9240 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::DiplomaticActions const&)@plt>
    0x20890fd: mov    rsi,QWORD PTR [rip+0x1a869ec]        # 3b0faf0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_HOLY_WAR-0xf0ee8>
    0x2089104: lea    rdi,[rsp+0x38]
    0x2089109: call   1ea9240 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::DiplomaticActions const&)@plt>
    0x208910e: mov    rsi,QWORD PTR [rip+0x1a98d5b]        # 3b21e70 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR-0xdeb6c>
    0x2089115: lea    rdi,[rsp+0x38]
    0x208911a: call   1ea9240 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::DiplomaticActions const&)@plt>
    0x208911f: mov    rsi,QWORD PTR [rip+0x1a81c92]        # 3b0adb8 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR-0xf5c2c>
    0x2089126: lea    rdi,[rsp+0x38]
    0x208912b: call   1ea9240 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::DiplomaticActions const&)@plt>
    0x2089130: mov    rsi,QWORD PTR [rip+0x1a90299]        # 3b193d0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR-0xe7610>
    0x2089137: lea    rdi,[rsp+0x38]
    0x208913c: call   1ea9240 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::DiplomaticActions const&)@plt>
    0x2089141: mov    rsi,QWORD PTR [rip+0x1a8a6c8]        # 3b13810 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR-0xed1c0>
    0x2089148: lea    rdi,[rsp+0x38]
    0x208914d: call   1ea9240 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::DiplomaticActions const&)@plt>
    0x2089152: mov    rsi,QWORD PTR [rip+0x1a87a9f]        # 3b10bf8 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR-0xefdf0>
    0x2089159: lea    rdi,[rsp+0x38]
    0x208915e: call   1ea9240 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::DiplomaticActions const&)@plt>
    0x2089163: mov    r14,QWORD PTR [rip+0x1a7db36]        # 3b06ca0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR-0xf9d4c>
    0x208916a: lea    rdi,[rsp+0x38]
    0x208916f: mov    rsi,r14
    0x2089172: call   1ea9240 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::DiplomaticActions const&)@plt>
    0x2089177: mov    rbx,QWORD PTR [rip+0x1a98022]        # 3b211a0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION-0xdf850>
    0x208917e: lea    rdi,[rsp+0x38]
    0x2089183: mov    rsi,rbx
    0x2089186: call   1ea9240 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::DiplomaticActions const&)@plt>
    0x208918b: mov    r15,QWORD PTR [rip+0x1a933ce]        # 3b1c560 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR-0xe4494>
    0x2089192: lea    rdi,[rsp+0x38]
    0x2089197: mov    rsi,r15
    0x208919a: call   1ea9240 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::DiplomaticActions const&)@plt>
    0x208919f: xor    esi,esi
    0x20891a1: mov    rdi,rbp
    0x20891a4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20891a9: mov    rdi,QWORD PTR [rsp+0x20]
    0x20891ae: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x20891b3: lea    rsi,[rsp+0x38]
    0x20891b8: mov    ecx,0x1
    0x20891bd: xor    r8d,r8d
    0x20891c0: mov    rdi,rax
    0x20891c3: mov    edx,r13d
    0x20891c6: mov    r9,rbp
    0x20891c9: call   1f60510 <GameCore::AI::Diplomatic::GetBestAction(Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::PlayerTypes, bool, bool, FixedPointT<8u>*) const@plt>
    0x20891ce: mov    rdx,QWORD PTR [rip+0x1a8310b]        # 3b0c2e0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR-0xf46ec>
    0x20891d5: mov    ecx,0x4396d725
    0x20891da: cmp    eax,DWORD PTR [rdx]
    0x20891dc: je     208926f
    0x20891e2: mov    ecx,0x73b8c966
    0x20891e7: mov    rdx,QWORD PTR [rip+0x1a8b06a]        # 3b14258 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_FORMAL_WAR-0xec77c>
    0x20891ee: cmp    eax,DWORD PTR [rdx]
    0x20891f0: je     208926f
    0x20891f2: mov    ecx,0x9e5f2ae
    0x20891f7: mov    rdx,QWORD PTR [rip+0x1a868f2]        # 3b0faf0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_HOLY_WAR-0xf0ee8>
    0x20891fe: cmp    eax,DWORD PTR [rdx]
    0x2089200: je     208926f
    0x2089202: mov    ecx,0xfff75c0e
    0x2089207: mov    rdx,QWORD PTR [rip+0x1a98c62]        # 3b21e70 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR-0xdeb6c>
    0x208920e: cmp    eax,DWORD PTR [rdx]
    0x2089210: je     208926f
    0x2089212: mov    ecx,0x75729ccc
    0x2089217: mov    rdx,QWORD PTR [rip+0x1a81b9a]        # 3b0adb8 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR-0xf5c2c>
    0x208921e: cmp    eax,DWORD PTR [rdx]
    0x2089220: je     208926f
    0x2089222: mov    ecx,0x114b1c94
    0x2089227: mov    rdx,QWORD PTR [rip+0x1a901a2]        # 3b193d0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR-0xe7610>
    0x208922e: cmp    eax,DWORD PTR [rdx]
    0x2089230: je     208926f
    0x2089232: mov    ecx,0x21d37fe8
    0x2089237: mov    rdx,QWORD PTR [rip+0x1a8a5d2]        # 3b13810 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR-0xed1c0>
    0x208923e: cmp    eax,DWORD PTR [rdx]
    0x2089240: je     208926f
    0x2089242: mov    ecx,0x4599ae3f
    0x2089247: mov    rdx,QWORD PTR [rip+0x1a879aa]        # 3b10bf8 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR-0xefdf0>
    0x208924e: cmp    eax,DWORD PTR [rdx]
    0x2089250: je     208926f
    0x2089252: mov    ecx,0xd75800ed
    0x2089257: cmp    eax,DWORD PTR [r14]
    0x208925a: je     208926f
    0x208925c: mov    ecx,0x38eb3cec
    0x2089261: cmp    eax,DWORD PTR [rbx]
    0x2089263: je     208926f
    0x2089265: mov    ecx,0xab59e8ec
    0x208926a: cmp    eax,DWORD PTR [r15]
    0x208926d: jne    2089273
    0x208926f: mov    DWORD PTR [r12],ecx
    0x2089273: lea    rdi,[rsp+0x38]
    0x2089278: call   1f82b10 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x208927d: jmp    2088f82
    0x2089282: jmp    2089284
    0x2089284: mov    rbx,rax
    0x2089287: lea    rdi,[rsp+0x38]
    0x208928c: call   1f82b10 <Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2089291: mov    rdi,rbx
    0x2089294: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2088bd0);
}

// XP2 pending 0x20922f0
void JointWarEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x20922f0: ret
    */
    xp2::unimplemented(0x20922f0);
}

} // namespace xp2::GameCore::AI
