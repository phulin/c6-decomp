#include "xp2/GameCore/AI/BehaviorTree/ProtectUnitNode.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26d8cd0
GameCore::AI::BehaviorTree::ACTION_STATE ProtectUnitNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26d8cd0: push   rbp
    0x26d8cd1: push   r15
    0x26d8cd3: push   r14
    0x26d8cd5: push   r13
    0x26d8cd7: push   r12
    0x26d8cd9: push   rbx
    0x26d8cda: sub    rsp,0x28
    0x26d8cde: mov    rbx,rdx
    0x26d8ce1: mov    r14,rsi
    0x26d8ce4: mov    r12,rdi
    0x26d8ce7: lea    rdi,[rsp+0x8]
    0x26d8cec: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d8cf1: mov    rdi,r12
    0x26d8cf4: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d8cf9: test   rax,rax
    0x26d8cfc: je     26d8d46
    0x26d8cfe: mov    rdi,r12
    0x26d8d01: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d8d06: mov    rdi,rax
    0x26d8d09: call   1e04080 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26d8d0e: mov    rbx,rax
    0x26d8d11: lea    rbp,[rsp+0x8]
    0x26d8d16: jmp    26d8d24
    0x26d8d18: nop    DWORD PTR [rax+rax*1+0x0]
    0x26d8d20: add    rbx,0xc
    0x26d8d24: mov    rdi,r12
    0x26d8d27: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d8d2c: mov    rdi,rax
    0x26d8d2f: call   1f88cf0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26d8d34: cmp    rbx,rax
    0x26d8d37: je     26d8d68
    0x26d8d39: mov    rdi,rbp
    0x26d8d3c: mov    rsi,rbx
    0x26d8d3f: call   1edbc90 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int const&)@plt>
    0x26d8d44: jmp    26d8d20
    0x26d8d46: mov    rdi,r14
    0x26d8d49: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26d8d4e: mov    rbp,rax
    0x26d8d51: mov    rdi,rbx
    0x26d8d54: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26d8d59: lea    rdx,[rsp+0x8]
    0x26d8d5e: mov    rdi,rbp
    0x26d8d61: mov    esi,eax
    0x26d8d63: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26d8d68: lea    rbx,[r12+0x10]
    0x26d8d6d: mov    rdi,rbx
    0x26d8d70: call   1ed3cf0 <GameCore::AI::BehaviorTree::SharedData<FixedPointT<8u> const>::Get()@plt>
    0x26d8d75: test   rax,rax
    0x26d8d78: je     26d8d8f
    0x26d8d7a: mov    rdi,rbx
    0x26d8d7d: call   1ed3cf0 <GameCore::AI::BehaviorTree::SharedData<FixedPointT<8u> const>::Get()@plt>
    0x26d8d82: mov    rdi,rsp
    0x26d8d85: mov    rsi,rax
    0x26d8d88: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x26d8d8d: jmp    26d8d9a
    0x26d8d8f: mov    rdi,rsp
    0x26d8d92: xorps  xmm0,xmm0
    0x26d8d95: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x26d8d9a: mov    DWORD PTR [r12+0x20],0x0
    0x26d8da3: lea    rdi,[rsp+0x8]
    0x26d8da8: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d8dad: test   eax,eax
    0x26d8daf: je     26d8e9d
    0x26d8db5: mov    rdi,r14
    0x26d8db8: call   1ee6be0 <GameCore::Player::Instance::GetInfluenceMap() const@plt>
    0x26d8dbd: mov    QWORD PTR [rsp+0x20],rax
    0x26d8dc2: lea    rbp,[rsp+0x8]
    0x26d8dc7: mov    rdi,rbp
    0x26d8dca: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d8dcf: mov    rbx,rax
    0x26d8dd2: mov    rdi,rbp
    0x26d8dd5: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d8dda: mov    r13,rax
    0x26d8ddd: cmp    rbx,r13
    0x26d8de0: je     26d8e8d
    0x26d8de6: cs nop WORD PTR [rax+rax*1+0x0]
    0x26d8df0: mov    rdi,r14
    0x26d8df3: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d8df8: mov    esi,DWORD PTR [rbx]
    0x26d8dfa: mov    rdi,rax
    0x26d8dfd: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d8e02: mov    rbp,rax
    0x26d8e05: mov    rdi,rbp
    0x26d8e08: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26d8e0d: test   rax,rax
    0x26d8e10: je     26d8e80
    0x26d8e12: mov    rdi,rbp
    0x26d8e15: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x26d8e1a: mov    r15d,eax
    0x26d8e1d: mov    rdi,rsp
    0x26d8e20: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x26d8e25: movss  DWORD PTR [rsp+0x4],xmm0
    0x26d8e2b: mov    rdi,rbp
    0x26d8e2e: call   1f5a5b0 <GameCore::Unit::Instance::GetMaxDamage() const@plt>
    0x26d8e33: xorps  xmm0,xmm0
    0x26d8e36: cvtsi2ss xmm0,r15d
    0x26d8e3b: xorps  xmm1,xmm1
    0x26d8e3e: cvtsi2ss xmm1,eax
    0x26d8e42: movss  xmm2,DWORD PTR [rsp+0x4]
    0x26d8e48: mulss  xmm2,xmm1
    0x26d8e4c: ucomiss xmm0,xmm2
    0x26d8e4f: jb     26d8e80
    0x26d8e51: mov    rdi,rbp
    0x26d8e54: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26d8e59: mov    rdi,rax
    0x26d8e5c: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x26d8e61: mov    rdi,QWORD PTR [rsp+0x20]
    0x26d8e66: mov    esi,eax
    0x26d8e68: call   1e13e10 <GameCore::AI::InfluenceMap::GetInfluence(int) const@plt>
    0x26d8e6d: test   eax,eax
    0x26d8e6f: jle    26d8e80
    0x26d8e71: add    DWORD PTR [r12+0x20],0x1
    0x26d8e77: nop    WORD PTR [rax+rax*1+0x0]
    0x26d8e80: add    rbx,0x4
    0x26d8e84: cmp    r13,rbx
    0x26d8e87: jne    26d8df0
    0x26d8e8d: xor    ebx,ebx
    0x26d8e8f: cmp    DWORD PTR [r12+0x20],0x0
    0x26d8e95: setg   bl
    0x26d8e98: add    ebx,0x1
    0x26d8e9b: jmp    26d8ea2
    0x26d8e9d: mov    ebx,0x3
    0x26d8ea2: lea    rdi,[rsp+0x8]
    0x26d8ea7: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d8eac: mov    eax,ebx
    0x26d8eae: add    rsp,0x28
    0x26d8eb2: pop    rbx
    0x26d8eb3: pop    r12
    0x26d8eb5: pop    r13
    0x26d8eb7: pop    r14
    0x26d8eb9: pop    r15
    0x26d8ebb: pop    rbp
    0x26d8ebc: ret
    0x26d8ebd: jmp    26d8ec5
    0x26d8ebf: jmp    26d8ec5
    0x26d8ec1: jmp    26d8ec5
    0x26d8ec3: jmp    26d8ec5
    0x26d8ec5: mov    rbx,rax
    0x26d8ec8: lea    rdi,[rsp+0x8]
    0x26d8ecd: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d8ed2: mov    rdi,rbx
    0x26d8ed5: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26d8cd0);
}

// XP2 pending 0x26d8ee0
const char * ProtectUnitNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d8ee0: push   rbp
    0x26d8ee1: push   r14
    0x26d8ee3: push   rbx
    0x26d8ee4: mov    rbx,rcx
    0x26d8ee7: mov    ebp,esi
    0x26d8ee9: mov    r14,rdi
    0x26d8eec: lea    rsi,[rip+0x723e5f]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26d8ef3: mov    rdi,rbx
    0x26d8ef6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d8efb: test   ebp,ebp
    0x26d8efd: je     26d8f19
    0x26d8eff: cmp    ebp,0x3
    0x26d8f02: je     26d8f19
    0x26d8f04: mov    edx,DWORD PTR [r14+0x20]
    0x26d8f08: lea    rsi,[rip+0x82bff3]        # 2f04f02 <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x42>
    0x26d8f0f: xor    eax,eax
    0x26d8f11: mov    rdi,rbx
    0x26d8f14: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26d8f19: mov    rdi,rbx
    0x26d8f1c: pop    rbx
    0x26d8f1d: pop    r14
    0x26d8f1f: pop    rbp
    0x26d8f20: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26d8ee0);
}

// XP2 pending 0x26d8f30
void ProtectUnitNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26d8f30: push   rbp
    0x26d8f31: push   r15
    0x26d8f33: push   r14
    0x26d8f35: push   r13
    0x26d8f37: push   r12
    0x26d8f39: push   rbx
    0x26d8f3a: sub    rsp,0x88
    0x26d8f41: mov    r15,rcx
    0x26d8f44: mov    rbp,rsi
    0x26d8f47: mov    rbx,rdi
    0x26d8f4a: mov    rdi,r15
    0x26d8f4d: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26d8f52: test   al,al
    0x26d8f54: jne    26d9237
    0x26d8f5a: cmp    DWORD PTR [rbx+0x20],0x0
    0x26d8f5e: jle    26d9237
    0x26d8f64: lea    rdi,[rsp+0x48]
    0x26d8f69: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d8f6e: mov    rdi,rbx
    0x26d8f71: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d8f76: test   rax,rax
    0x26d8f79: je     26d8fc6
    0x26d8f7b: mov    rdi,rbx
    0x26d8f7e: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d8f83: mov    rdi,rax
    0x26d8f86: call   1e04080 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26d8f8b: mov    rbp,rax
    0x26d8f8e: lea    r14,[rsp+0x48]
    0x26d8f93: jmp    26d8fa4
    0x26d8f95: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26d8fa0: add    rbp,0xc
    0x26d8fa4: mov    rdi,rbx
    0x26d8fa7: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d8fac: mov    rdi,rax
    0x26d8faf: call   1f88cf0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26d8fb4: cmp    rbp,rax
    0x26d8fb7: je     26d8fe8
    0x26d8fb9: mov    rdi,r14
    0x26d8fbc: mov    rsi,rbp
    0x26d8fbf: call   1edbc90 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int const&)@plt>
    0x26d8fc4: jmp    26d8fa0
    0x26d8fc6: mov    rdi,r15
    0x26d8fc9: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x26d8fce: mov    r14,rax
    0x26d8fd1: mov    rdi,rbp
    0x26d8fd4: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26d8fd9: lea    rdx,[rsp+0x48]
    0x26d8fde: mov    rdi,r14
    0x26d8fe1: mov    esi,eax
    0x26d8fe3: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26d8fe8: add    rbx,0x10
    0x26d8fec: mov    rdi,rbx
    0x26d8fef: call   1ed3cf0 <GameCore::AI::BehaviorTree::SharedData<FixedPointT<8u> const>::Get()@plt>
    0x26d8ff4: test   rax,rax
    0x26d8ff7: je     26d9010
    0x26d8ff9: mov    rdi,rbx
    0x26d8ffc: call   1ed3cf0 <GameCore::AI::BehaviorTree::SharedData<FixedPointT<8u> const>::Get()@plt>
    0x26d9001: lea    rdi,[rsp+0x8]
    0x26d9006: mov    rsi,rax
    0x26d9009: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x26d900e: jmp    26d901d
    0x26d9010: lea    rdi,[rsp+0x8]
    0x26d9015: xorps  xmm0,xmm0
    0x26d9018: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x26d901d: mov    rdi,r15
    0x26d9020: call   1ee6be0 <GameCore::Player::Instance::GetInfluenceMap() const@plt>
    0x26d9025: mov    QWORD PTR [rsp+0x20],rax
    0x26d902a: lea    rbp,[rsp+0x48]
    0x26d902f: mov    rdi,rbp
    0x26d9032: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d9037: mov    rbx,rax
    0x26d903a: mov    rdi,rbp
    0x26d903d: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d9042: mov    r12,rax
    0x26d9045: cmp    rbx,r12
    0x26d9048: je     26d922d
    0x26d904e: xchg   ax,ax
    0x26d9050: mov    rdi,r15
    0x26d9053: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d9058: mov    esi,DWORD PTR [rbx]
    0x26d905a: mov    rdi,rax
    0x26d905d: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d9062: mov    r14,rax
    0x26d9065: mov    rdi,r14
    0x26d9068: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x26d906d: mov    ebp,eax
    0x26d906f: lea    rdi,[rsp+0x8]
    0x26d9074: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x26d9079: movss  DWORD PTR [rsp+0x10],xmm0
    0x26d907f: mov    rdi,r14
    0x26d9082: call   1f5a5b0 <GameCore::Unit::Instance::GetMaxDamage() const@plt>
    0x26d9087: xorps  xmm0,xmm0
    0x26d908a: cvtsi2ss xmm0,ebp
    0x26d908e: xorps  xmm1,xmm1
    0x26d9091: cvtsi2ss xmm1,eax
    0x26d9095: movss  xmm2,DWORD PTR [rsp+0x10]
    0x26d909b: mulss  xmm2,xmm1
    0x26d909f: ucomiss xmm0,xmm2
    0x26d90a2: jb     26d9220
    0x26d90a8: mov    rdi,r14
    0x26d90ab: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26d90b0: mov    rdi,rax
    0x26d90b3: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26d90b8: test   al,al
    0x26d90ba: je     26d9220
    0x26d90c0: mov    rdi,r14
    0x26d90c3: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26d90c8: mov    rdi,rax
    0x26d90cb: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x26d90d0: mov    rdi,QWORD PTR [rsp+0x20]
    0x26d90d5: mov    esi,eax
    0x26d90d7: call   1e13e10 <GameCore::AI::InfluenceMap::GetInfluence(int) const@plt>
    0x26d90dc: test   eax,eax
    0x26d90de: jle    26d9220
    0x26d90e4: mov    rdi,r14
    0x26d90e7: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26d90ec: lea    rdi,[rsp+0x18]
    0x26d90f1: mov    rsi,rax
    0x26d90f4: call   1f0cea0 <GameCore::Formation::Instance::GetMovesRemaining() const@plt>
    0x26d90f9: lea    rbp,[rsp+0x80]
    0x26d9101: mov    rdi,rbp
    0x26d9104: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x26d9109: mov    DWORD PTR [rsp],0x0
    0x26d9110: xor    ecx,ecx
    0x26d9112: xor    r8d,r8d
    0x26d9115: mov    rdi,QWORD PTR [rsp+0x20]
    0x26d911a: mov    rsi,r14
    0x26d911d: lea    rdx,[rsp+0x18]
    0x26d9122: mov    r9,rbp
    0x26d9125: call   1ee6760 <GameCore::AI::InfluenceMap::GetSafestMovePlotFor(GameCore::Unit::Instance*, FixedPointT<8u>, Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> > const*, bool, GameCore::PlotCoord, int) const@plt>
    0x26d912a: mov    r13,rax
    0x26d912d: test   r13,r13
    0x26d9130: je     26d9220
    0x26d9136: lea    rdi,[rsp+0x40]
    0x26d913b: mov    rsi,r13
    0x26d913e: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26d9143: mov    rdi,r14
    0x26d9146: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26d914b: lea    rdi,[rsp+0x40]
    0x26d9150: mov    rsi,rax
    0x26d9153: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26d9158: test   al,al
    0x26d915a: je     26d9220
    0x26d9160: mov    esi,0x1
    0x26d9165: mov    rdi,r14
    0x26d9168: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26d916d: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26d9172: mov    rbp,rax
    0x26d9175: mov    rax,QWORD PTR [rbp+0x0]
    0x26d9179: mov    rax,QWORD PTR [rax+0x68]
    0x26d917d: mov    QWORD PTR [rsp+0x10],rax
    0x26d9182: lea    rdi,[rsp+0x38]
    0x26d9187: mov    rsi,r13
    0x26d918a: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26d918f: mov    QWORD PTR [rsp+0x28],rbp
    0x26d9194: mov    ebp,DWORD PTR [rsp+0x38]
    0x26d9198: lea    rdi,[rsp+0x30]
    0x26d919d: mov    rsi,r13
    0x26d91a0: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26d91a5: lea    r13,[rsp+0x60]
    0x26d91aa: mov    edx,DWORD PTR [rsp+0x34]
    0x26d91ae: xor    ecx,ecx
    0x26d91b0: mov    rdi,r13
    0x26d91b3: mov    esi,ebp
    0x26d91b5: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x26d91ba: xor    ecx,ecx
    0x26d91bc: mov    rdi,QWORD PTR [rsp+0x28]
    0x26d91c1: mov    rsi,r14
    0x26d91c4: mov    rdx,r13
    0x26d91c7: call   QWORD PTR [rsp+0x10]
    0x26d91cb: mov    rdi,r13
    0x26d91ce: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26d91d3: mov    rdi,r14
    0x26d91d6: call   1e4a660 <GameCore::Unit::Instance::IsFortifyable() const@plt>
    0x26d91db: test   al,al
    0x26d91dd: je     26d9217
    0x26d91df: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26d91e4: mov    rbp,rax
    0x26d91e7: mov    rax,QWORD PTR [rbp+0x0]
    0x26d91eb: mov    r13,QWORD PTR [rax+0x68]
    0x26d91ef: lea    rax,[rsp+0x60]
    0x26d91f4: mov    rdi,rax
    0x26d91f7: call   1f2afd0 <GameCore::Unit::Operations::Fortify::MakeRequest()@plt>
    0x26d91fc: xor    ecx,ecx
    0x26d91fe: mov    rdi,rbp
    0x26d9201: mov    rsi,r14
    0x26d9204: lea    rbp,[rsp+0x60]
    0x26d9209: mov    rdx,rbp
    0x26d920c: call   r13
    0x26d920f: mov    rdi,rbp
    0x26d9212: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26d9217: mov    rdi,r14
    0x26d921a: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x26d921f: nop
    0x26d9220: add    rbx,0x4
    0x26d9224: cmp    r12,rbx
    0x26d9227: jne    26d9050
    0x26d922d: lea    rdi,[rsp+0x48]
    0x26d9232: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d9237: add    rsp,0x88
    0x26d923e: pop    rbx
    0x26d923f: pop    r12
    0x26d9241: pop    r13
    0x26d9243: pop    r14
    0x26d9245: pop    r15
    0x26d9247: pop    rbp
    0x26d9248: ret
    0x26d9249: jmp    26d926a
    0x26d924b: jmp    26d926a
    0x26d924d: jmp    26d926a
    0x26d924f: jmp    26d9253
    0x26d9251: jmp    26d926a
    0x26d9253: mov    rbx,rax
    0x26d9256: lea    rdi,[rsp+0x60]
    0x26d925b: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26d9260: jmp    26d926d
    0x26d9262: jmp    26d926a
    0x26d9264: jmp    26d926a
    0x26d9266: jmp    26d926a
    0x26d9268: jmp    26d926a
    0x26d926a: mov    rbx,rax
    0x26d926d: lea    rdi,[rsp+0x48]
    0x26d9272: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d9277: mov    rdi,rbx
    0x26d927a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26d8f30);
}

} // namespace xp2::GameCore::AI::BehaviorTree
