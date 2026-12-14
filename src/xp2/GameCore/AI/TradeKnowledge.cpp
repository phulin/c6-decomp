#include "xp2/GameCore/AI/TradeKnowledge.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x1fffc90
TradeKnowledge::TradeKnowledge() {
    /* XP2 assembly
    0x1fffc90: push   rbx
    0x1fffc91: mov    rbx,rdi
    0x1fffc94: call   1fb7e90 <GameCore::AI::CityTradeInfo::CityTradeInfo()@plt>
    0x1fffc99: mov    DWORD PTR [rbx+0x60],0xffffffff
    0x1fffca0: pop    rbx
    0x1fffca1: ret
    */
    xp2::unimplemented(0x1fffc90);
}

// XP2 pending 0x1fffcb0
TradeKnowledge::~TradeKnowledge() {
    /* XP2 assembly
    0x1fffcb0: jmp    1ec65e0 <GameCore::AI::CityTradeInfo::~CityTradeInfo()@plt>
    */
    xp2::unimplemented(0x1fffcb0);
}

// XP2 pending 0x1fffcc0
void TradeKnowledge::Initialize(GameCore::PlayerTypes player) {
    /* XP2 assembly
    0x1fffcc0: mov    DWORD PTR [rdi+0x60],esi
    0x1fffcc3: ret
    */
    xp2::unimplemented(0x1fffcc0);
}

// XP2 pending 0x1fffcd0
void TradeKnowledge::Uninitialize() {
    /* XP2 assembly
    0x1fffcd0: mov    DWORD PTR [rdi+0x60],0xffffffff
    0x1fffcd7: ret
    */
    xp2::unimplemented(0x1fffcd0);
}

// XP2 pending 0x1fffce0
void TradeKnowledge::IncrementTurn() {
    /* XP2 assembly
    0x1fffce0: jmp    1f68bd0 <GameCore::AI::TradeKnowledge::CalculateBestTradeRouteValue()@plt>
    */
    xp2::unimplemented(0x1fffce0);
}

// XP2 pending 0x1fffcf0
void TradeKnowledge::CalculateBestTradeRouteValue() {
    /* XP2 assembly
    0x1fffcf0: push   rbp
    0x1fffcf1: mov    rbp,rsp
    0x1fffcf4: push   r15
    0x1fffcf6: push   r14
    0x1fffcf8: push   r13
    0x1fffcfa: push   r12
    0x1fffcfc: push   rbx
    0x1fffcfd: sub    rsp,0x178
    0x1fffd04: mov    r12,rdi
    0x1fffd07: call   1f3d860 <GameCore::AI::CityTradeInfo::Clear()@plt>
    0x1fffd0c: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x1fffd11: mov    esi,DWORD PTR [r12+0x60]
    0x1fffd16: mov    rdi,rax
    0x1fffd19: call   1ed3bb0 <GameCore::Player::Manager::GetValidPlayer(GameCore::PlayerTypes) const@plt>
    0x1fffd1e: mov    r13,rax
    0x1fffd21: test   r13,r13
    0x1fffd24: je     20002da
    0x1fffd2a: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x1fffd2f: mov    rdi,rax
    0x1fffd32: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x1fffd37: mov    r14d,eax
    0x1fffd3a: lea    rax,[r14*4+0xf]
    0x1fffd42: movabs rbx,0x7fffffff0
    0x1fffd4c: and    rbx,rax
    0x1fffd4f: mov    rsi,rsp
    0x1fffd52: sub    rsi,rbx
    0x1fffd55: mov    rsp,rsi
    0x1fffd58: lea    rdi,[rbp-0x110]
    0x1fffd5f: mov    rdx,r14
    0x1fffd62: call   1f6b2c0 <Types::BufferVector<FixedPointT<8u> >::BufferVector(FixedPointT<8u>*, unsigned long)@plt>
    0x1fffd67: mov    rsi,rsp
    0x1fffd6a: sub    rsi,rbx
    0x1fffd6d: mov    rsp,rsi
    0x1fffd70: lea    rdi,[rbp-0x198]
    0x1fffd77: mov    rdx,r14
    0x1fffd7a: call   1f6b2c0 <Types::BufferVector<FixedPointT<8u> >::BufferVector(FixedPointT<8u>*, unsigned long)@plt>
    0x1fffd7f: lea    rdi,[rbp-0x170]
    0x1fffd86: call   1fb7e90 <GameCore::AI::CityTradeInfo::CityTradeInfo()@plt>
    0x1fffd8b: mov    rdi,r13
    0x1fffd8e: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x1fffd93: mov    rdi,rax
    0x1fffd96: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x1fffd9b: mov    rbx,rax
    0x1fffd9e: mov    rdi,rbx
    0x1fffda1: call   1f56590 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::begin() const@plt>
    0x1fffda6: mov    QWORD PTR [rbp-0x60],rax
    0x1fffdaa: mov    rdi,rbx
    0x1fffdad: call   1f3a150 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::end() const@plt>
    0x1fffdb2: mov    QWORD PTR [rbp-0x68],rax
    0x1fffdb6: lea    rdi,[rbp-0x60]
    0x1fffdba: lea    rsi,[rbp-0x68]
    0x1fffdbe: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x1fffdc3: test   al,al
    0x1fffdc5: je     20002b6
    0x1fffdcb: lea    rax,[r12+0x58]
    0x1fffdd0: mov    QWORD PTR [rbp-0x88],rax
    0x1fffdd7: lea    rbx,[rbp-0x60]
    0x1fffddb: lea    r15,[rbp-0xd8]
    0x1fffde2: mov    rdi,rbx
    0x1fffde5: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x1fffdea: mov    QWORD PTR [rbp-0x58],rax
    0x1fffdee: mov    rdi,rax
    0x1fffdf1: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x1fffdf6: mov    rdi,rax
    0x1fffdf9: call   1eb2170 <GameCore::AI::CityBuild::GetTrade() const@plt>
    0x1fffdfe: mov    QWORD PTR [rbp-0x98],rax
    0x1fffe05: mov    rdi,r13
    0x1fffe08: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x1fffe0d: mov    rdi,rax
    0x1fffe10: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x1fffe15: mov    r14,r12
    0x1fffe18: mov    r12,r13
    0x1fffe1b: mov    r13,r15
    0x1fffe1e: mov    rdi,rax
    0x1fffe21: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x1fffe26: mov    rbx,rax
    0x1fffe29: mov    rdi,rbx
    0x1fffe2c: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x1fffe31: mov    r15,rax
    0x1fffe34: mov    rdi,rbx
    0x1fffe37: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x1fffe3c: mov    QWORD PTR [rbp-0x90],rax
    0x1fffe43: cmp    r15,rax
    0x1fffe46: mov    rbx,r15
    0x1fffe49: mov    r15,r13
    0x1fffe4c: mov    r13,r12
    0x1fffe4f: mov    r12,r14
    0x1fffe52: lea    r14,[rbp-0x40]
    0x1fffe56: je     2000296
    0x1fffe5c: mov    QWORD PTR [rbp-0x80],r12
    0x1fffe60: mov    rdi,r14
    0x1fffe63: mov    rsi,rbx
    0x1fffe66: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x1fffe6b: mov    rdi,QWORD PTR [rbp-0x98]
    0x1fffe72: mov    rsi,r14
    0x1fffe75: call   1e7e9a0 <GameCore::AI::Trade::City::HasTradePathTo(GameCore::Player::CityID const&) const@plt>
    0x1fffe7a: test   al,al
    0x1fffe7c: je     2000282
    0x1fffe82: lea    rdi,[rbp-0x170]
    0x1fffe89: call   1f3d860 <GameCore::AI::CityTradeInfo::Clear()@plt>
    0x1fffe8e: xor    esi,esi
    0x1fffe90: mov    rdi,r14
    0x1fffe93: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fffe98: xor    esi,esi
    0x1fffe9a: lea    rdi,[rbp-0x30]
    0x1fffe9e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fffea3: mov    QWORD PTR [rbp-0x38],rbx
    0x1fffea7: xor    esi,esi
    0x1fffea9: lea    rdi,[rbp-0x48]
    0x1fffead: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1fffeb2: mov    rdi,QWORD PTR [rbp-0x38]
    0x1fffeb6: call   1ecc860 <GameCore::AI::CityKnowledge::GetOwner() const@plt>
    0x1fffebb: mov    ebx,eax
    0x1fffebd: mov    rdi,r13
    0x1fffec0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x1fffec5: cmp    ebx,eax
    0x1fffec7: je     1fffee4
    0x1fffec9: mov    rdi,QWORD PTR [rbp-0x38]
    0x1fffecd: call   1ecc860 <GameCore::AI::CityKnowledge::GetOwner() const@plt>
    0x1fffed2: mov    rdi,r13
    0x1fffed5: mov    esi,eax
    0x1fffed7: call   1f09ab0 <GameCore::Player::Instance::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x1fffedc: test   al,al
    0x1fffede: je     2000122
    0x1fffee4: mov    rdi,QWORD PTR [rbp-0x38]
    0x1fffee8: call   1ecc860 <GameCore::AI::CityKnowledge::GetOwner() const@plt>
    0x1fffeed: mov    ebx,eax
    0x1fffeef: mov    rdi,r13
    0x1fffef2: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x1fffef7: cmp    ebx,eax
    0x1fffef9: jne    2000250
    0x1fffeff: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x1ffff04: mov    rbx,rax
    0x1ffff07: lea    rdi,[rbp-0xc8]
    0x1ffff0e: mov    rsi,QWORD PTR [rbp-0x58]
    0x1ffff12: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x1ffff17: lea    rdi,[rbp-0xc0]
    0x1ffff1e: mov    rsi,QWORD PTR [rbp-0x38]
    0x1ffff22: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x1ffff27: mov    r8d,0xffffffff
    0x1ffff2d: mov    r9d,0x1
    0x1ffff33: mov    rdi,rbx
    0x1ffff36: lea    rsi,[rbp-0xc8]
    0x1ffff3d: lea    rdx,[rbp-0xc0]
    0x1ffff44: lea    rcx,[rbp-0x110]
    0x1ffff4b: call   1f19950 <GameCore::Rules::Economic::Instance::CalculateTradeRouteOriginYields(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool)@plt>
    0x1ffff50: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x1ffff55: mov    rbx,rax
    0x1ffff58: lea    rdi,[rbp-0xb8]
    0x1ffff5f: mov    rsi,QWORD PTR [rbp-0x58]
    0x1ffff63: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x1ffff68: lea    rdi,[rbp-0xb0]
    0x1ffff6f: mov    rsi,QWORD PTR [rbp-0x38]
    0x1ffff73: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x1ffff78: mov    r8d,0xffffffff
    0x1ffff7e: mov    r9d,0x1
    0x1ffff84: mov    rdi,rbx
    0x1ffff87: lea    rsi,[rbp-0xb8]
    0x1ffff8e: lea    rdx,[rbp-0xb0]
    0x1ffff95: lea    rcx,[rbp-0x198]
    0x1ffff9c: call   1ecb220 <GameCore::Rules::Economic::Instance::CalculateTradeRouteDestinationYields(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool)@plt>
    0x1ffffa1: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x1ffffa6: mov    r14,rax
    0x1ffffa9: mov    rdi,r14
    0x1ffffac: call   1e778d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::begin() const@plt>
    0x1ffffb1: mov    rbx,rax
    0x1ffffb4: mov    rdi,r14
    0x1ffffb7: call   1f64f30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::end() const@plt>
    0x1ffffbc: mov    QWORD PTR [rbp-0x70],rax
    0x1ffffc0: cmp    rbx,rax
    0x1ffffc3: mov    QWORD PTR [rbp-0x78],r13
    0x1ffffc7: je     2000250
    0x1ffffcd: nop    DWORD PTR [rax]
    0x1ffffd0: mov    QWORD PTR [rbp-0x50],rbx
    0x1ffffd4: mov    rdi,QWORD PTR [rbx]
    0x1ffffd7: call   1f86650 <GameCore::Definition::Yield::GetCollectionIndex() const@plt>
    0x1ffffdc: mov    r14d,eax
    0x1ffffdf: movsxd rbx,r14d
    0x1ffffe2: lea    rdi,[rbp-0x110]
    0x1ffffe9: mov    rsi,rbx
    0x1ffffec: call   1fa8b00 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::operator[](unsigned long)@plt>
    0x1fffff1: mov    r12,r15
    0x1fffff4: mov    r15,r13
    0x1fffff7: lea    r13,[rbp-0xa8]
    0x1fffffe: mov    rdi,r13
    0x2000001: mov    rsi,rax
    0x2000004: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2000009: mov    rdi,r12
    0x200000c: mov    rsi,r13
    0x200000f: mov    edx,r14d
    0x2000012: mov    rcx,r15
    0x2000015: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x200001a: lea    r13,[rbp-0x40]
    0x200001e: mov    rdi,r13
    0x2000021: mov    rsi,r12
    0x2000024: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2000029: lea    rdi,[rbp-0x160]
    0x2000030: mov    esi,r14d
    0x2000033: call   1ef5f30 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator[](unsigned int)@plt>
    0x2000038: mov    rdi,rax
    0x200003b: mov    rsi,r13
    0x200003e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2000043: lea    rdi,[rbp-0x118]
    0x200004a: mov    rsi,r13
    0x200004d: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2000052: mov    rdi,r13
    0x2000055: lea    rsi,[rbp-0x30]
    0x2000059: call   1f46d50 <FixedPointT<8u>::operator>=(FixedPointT<8u> const&) const@plt>
    0x200005e: test   al,al
    0x2000060: mov    r15,r12
    0x2000063: je     2000079
    0x2000065: lea    rdi,[rbp-0x30]
    0x2000069: lea    rsi,[rbp-0x40]
    0x200006d: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2000072: mov    DWORD PTR [rbp-0x120],r14d
    0x2000079: lea    rdi,[rbp-0x198]
    0x2000080: mov    rsi,rbx
    0x2000083: call   1fa8b00 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::operator[](unsigned long)@plt>
    0x2000088: lea    rbx,[rbp-0xa0]
    0x200008f: mov    rdi,rbx
    0x2000092: mov    rsi,rax
    0x2000095: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x200009a: mov    r13,QWORD PTR [rbp-0x78]
    0x200009e: mov    rdi,r15
    0x20000a1: mov    rsi,rbx
    0x20000a4: mov    edx,r14d
    0x20000a7: mov    rcx,r13
    0x20000aa: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20000af: lea    rbx,[rbp-0x40]
    0x20000b3: mov    rdi,rbx
    0x20000b6: mov    rsi,r15
    0x20000b9: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20000be: lea    rdi,[rbp-0x140]
    0x20000c5: mov    esi,r14d
    0x20000c8: call   1ef5f30 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator[](unsigned int)@plt>
    0x20000cd: mov    rdi,rax
    0x20000d0: mov    rsi,rbx
    0x20000d3: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20000d8: lea    rdi,[rbp-0x118]
    0x20000df: mov    rsi,rbx
    0x20000e2: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20000e7: mov    rdi,rbx
    0x20000ea: lea    rsi,[rbp-0x48]
    0x20000ee: call   1f46d50 <FixedPointT<8u>::operator>=(FixedPointT<8u> const&) const@plt>
    0x20000f3: test   al,al
    0x20000f5: je     200010b
    0x20000f7: lea    rdi,[rbp-0x48]
    0x20000fb: lea    rsi,[rbp-0x40]
    0x20000ff: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2000104: mov    DWORD PTR [rbp-0x11c],r14d
    0x200010b: mov    rbx,QWORD PTR [rbp-0x50]
    0x200010f: add    rbx,0x8
    0x2000113: cmp    QWORD PTR [rbp-0x70],rbx
    0x2000117: jne    1ffffd0
    0x200011d: jmp    2000250
    0x2000122: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x2000127: mov    rbx,rax
    0x200012a: lea    rdi,[rbp-0xe8]
    0x2000131: mov    rsi,QWORD PTR [rbp-0x58]
    0x2000135: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x200013a: lea    rdi,[rbp-0xe0]
    0x2000141: mov    rsi,QWORD PTR [rbp-0x38]
    0x2000145: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x200014a: mov    r8d,0xffffffff
    0x2000150: mov    r9d,0x1
    0x2000156: mov    rdi,rbx
    0x2000159: lea    rsi,[rbp-0xe8]
    0x2000160: lea    rdx,[rbp-0xe0]
    0x2000167: lea    rcx,[rbp-0x110]
    0x200016e: call   1f19950 <GameCore::Rules::Economic::Instance::CalculateTradeRouteOriginYields(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool)@plt>
    0x2000173: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2000178: mov    rbx,rax
    0x200017b: mov    rdi,rbx
    0x200017e: call   1e778d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::begin() const@plt>
    0x2000183: mov    r12,rax
    0x2000186: mov    rdi,rbx
    0x2000189: call   1f64f30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::end() const@plt>
    0x200018e: mov    QWORD PTR [rbp-0x50],rax
    0x2000192: cmp    r12,rax
    0x2000195: je     2000250
    0x200019b: nop    DWORD PTR [rax+rax*1+0x0]
    0x20001a0: mov    rdi,QWORD PTR [r12]
    0x20001a4: call   1f86650 <GameCore::Definition::Yield::GetCollectionIndex() const@plt>
    0x20001a9: mov    ebx,eax
    0x20001ab: movsxd rsi,ebx
    0x20001ae: lea    rdi,[rbp-0x110]
    0x20001b5: call   1fa8b00 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::operator[](unsigned long)@plt>
    0x20001ba: lea    r14,[rbp-0xd0]
    0x20001c1: mov    rdi,r14
    0x20001c4: mov    rsi,rax
    0x20001c7: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20001cc: mov    rdi,r15
    0x20001cf: mov    rsi,r14
    0x20001d2: mov    edx,ebx
    0x20001d4: mov    rcx,r13
    0x20001d7: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20001dc: lea    r14,[rbp-0x40]
    0x20001e0: mov    rdi,r14
    0x20001e3: mov    rsi,r15
    0x20001e6: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20001eb: lea    rdi,[rbp-0x160]
    0x20001f2: mov    esi,ebx
    0x20001f4: call   1ef5f30 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator[](unsigned int)@plt>
    0x20001f9: mov    rdi,rax
    0x20001fc: mov    rsi,r14
    0x20001ff: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2000204: lea    rdi,[rbp-0x118]
    0x200020b: mov    rsi,r14
    0x200020e: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2000213: mov    rdi,r14
    0x2000216: lea    rsi,[rbp-0x30]
    0x200021a: call   1f46d50 <FixedPointT<8u>::operator>=(FixedPointT<8u> const&) const@plt>
    0x200021f: test   al,al
    0x2000221: je     2000236
    0x2000223: lea    rdi,[rbp-0x30]
    0x2000227: lea    rsi,[rbp-0x40]
    0x200022b: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2000230: mov    DWORD PTR [rbp-0x120],ebx
    0x2000236: add    r12,0x8
    0x200023a: cmp    QWORD PTR [rbp-0x50],r12
    0x200023e: jne    20001a0
    0x2000244: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2000250: mov    rdi,QWORD PTR [rbp-0x88]
    0x2000257: lea    rsi,[rbp-0x118]
    0x200025e: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2000263: test   al,al
    0x2000265: mov    r12,QWORD PTR [rbp-0x80]
    0x2000269: lea    r14,[rbp-0x40]
    0x200026d: je     200027e
    0x200026f: mov    rdi,r12
    0x2000272: lea    rsi,[rbp-0x170]
    0x2000279: call   1f55bb0 <GameCore::AI::CityTradeInfo::operator=(GameCore::AI::CityTradeInfo&&)@plt>
    0x200027e: mov    rbx,QWORD PTR [rbp-0x38]
    0x2000282: add    rbx,0xe0
    0x2000289: cmp    rbx,QWORD PTR [rbp-0x90]
    0x2000290: jne    1fffe60
    0x2000296: lea    rbx,[rbp-0x60]
    0x200029a: mov    rdi,rbx
    0x200029d: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x20002a2: mov    rdi,rbx
    0x20002a5: lea    rsi,[rbp-0x68]
    0x20002a9: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20002ae: test   al,al
    0x20002b0: jne    1fffde2
    0x20002b6: lea    rdi,[rbp-0x170]
    0x20002bd: call   1ec65e0 <GameCore::AI::CityTradeInfo::~CityTradeInfo()@plt>
    0x20002c2: lea    rdi,[rbp-0x198]
    0x20002c9: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x20002ce: lea    rdi,[rbp-0x110]
    0x20002d5: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x20002da: lea    rsp,[rbp-0x28]
    0x20002de: pop    rbx
    0x20002df: pop    r12
    0x20002e1: pop    r13
    0x20002e3: pop    r14
    0x20002e5: pop    r15
    0x20002e7: pop    rbp
    0x20002e8: ret
    0x20002e9: jmp    200030f
    0x20002eb: jmp    200030f
    0x20002ed: mov    rbx,rax
    0x20002f0: jmp    200031e
    0x20002f2: mov    rbx,rax
    0x20002f5: jmp    200032a
    0x20002f7: jmp    200030f
    0x20002f9: jmp    200030f
    0x20002fb: jmp    200030f
    0x20002fd: jmp    200030f
    0x20002ff: jmp    200030f
    0x2000301: jmp    200030f
    0x2000303: jmp    200030f
    0x2000305: jmp    200030f
    0x2000307: jmp    200030f
    0x2000309: jmp    200030f
    0x200030b: jmp    200030f
    0x200030d: jmp    200030f
    0x200030f: mov    rbx,rax
    0x2000312: lea    rdi,[rbp-0x170]
    0x2000319: call   1ec65e0 <GameCore::AI::CityTradeInfo::~CityTradeInfo()@plt>
    0x200031e: lea    rdi,[rbp-0x198]
    0x2000325: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x200032a: lea    rdi,[rbp-0x110]
    0x2000331: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x2000336: mov    rdi,rbx
    0x2000339: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x1fffcf0);
}

// XP2 pending 0x2000340
void TradeKnowledge::DoTurnActivate() {
    /* XP2 assembly
    0x2000340: jmp    1f68bd0 <GameCore::AI::TradeKnowledge::CalculateBestTradeRouteValue()@plt>
    */
    xp2::unimplemented(0x2000340);
}

// XP2 pending 0x2000350
void TradeKnowledge::Reset() {
    /* XP2 assembly
    0x2000350: jmp    1f3d860 <GameCore::AI::CityTradeInfo::Clear()@plt>
    */
    xp2::unimplemented(0x2000350);
}

// XP2 pending 0x2000360
xp2::Type<"AutoVariableString"> TradeKnowledge::toString() const {
    /* XP2 assembly
    0x2000360: push   rbx
    0x2000361: mov    rbx,rdi
    0x2000364: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2000369: mov    rax,rbx
    0x200036c: pop    rbx
    0x200036d: ret
    */
    xp2::unimplemented(0x2000360);
}

// XP2 pending 0x2004750
const GameCore::AI::CityTradeInfo & TradeKnowledge::GetBestTradeCity() const {
    /* XP2 assembly
    0x2004750: mov    rax,rdi
    0x2004753: ret
    */
    xp2::unimplemented(0x2004750);
}

// XP2 pending 0x21b1070
GameCore::AI::TradeKnowledge & TradeKnowledge::operator=(const GameCore::AI::TradeKnowledge &) {
    /* XP2 assembly
    0x21b1070: push   r14
    0x21b1072: push   rbx
    0x21b1073: push   rax
    0x21b1074: mov    r14,rsi
    0x21b1077: mov    rbx,rdi
    0x21b107a: call   1f4d8a0 <GameCore::AI::CityTradeInfo::operator=(GameCore::AI::CityTradeInfo const&)@plt>
    0x21b107f: mov    eax,DWORD PTR [r14+0x60]
    0x21b1083: mov    DWORD PTR [rbx+0x60],eax
    0x21b1086: mov    rax,rbx
    0x21b1089: add    rsp,0x8
    0x21b108d: pop    rbx
    0x21b108e: pop    r14
    0x21b1090: ret
    */
    xp2::unimplemented(0x21b1070);
}

} // namespace xp2::GameCore::AI
