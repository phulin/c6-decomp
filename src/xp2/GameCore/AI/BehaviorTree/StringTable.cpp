#include "xp2/GameCore/AI/BehaviorTree/StringTable.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26c3840
void StringTable::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x26c3840: push   r14
    0x26c3842: push   rbx
    0x26c3843: push   rax
    0x26c3844: mov    rbx,rsi
    0x26c3847: mov    r14,rdi
    0x26c384a: mov    DWORD PTR [rsp+0x4],0x1
    0x26c3852: lea    rsi,[rsp+0x4]
    0x26c3857: mov    rdi,rbx
    0x26c385a: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26c385f: mov    rdi,rbx
    0x26c3862: mov    rsi,r14
    0x26c3865: call   1e65c80 <Serialization::OStream& Serialization::operator<< <GameCore::AI::BehaviorTree::DataEntry, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::BehaviorTree::DataEntry, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26c386a: add    rsp,0x8
    0x26c386e: pop    rbx
    0x26c386f: pop    r14
    0x26c3871: ret
    */
    xp2::unimplemented(0x26c3840);
}

// XP2 pending 0x26c38a0
void StringTable::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x26c38a0: push   r14
    0x26c38a2: push   rbx
    0x26c38a3: push   rax
    0x26c38a4: mov    rbx,rsi
    0x26c38a7: mov    r14,rdi
    0x26c38aa: lea    rsi,[rsp+0x4]
    0x26c38af: mov    rdi,rbx
    0x26c38b2: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x26c38b7: mov    rdi,rbx
    0x26c38ba: mov    rsi,r14
    0x26c38bd: call   1e0a060 <Serialization::IStream& Serialization::operator>><GameCore::AI::BehaviorTree::DataEntry, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::BehaviorTree::DataEntry, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x26c38c2: add    rsp,0x8
    0x26c38c6: pop    rbx
    0x26c38c7: pop    r14
    0x26c38c9: ret
    */
    xp2::unimplemented(0x26c38a0);
}

// XP2 pending 0x26c42b0
StringTable::StringTable() {
    /* XP2 assembly
    0x26c42b0: jmp    1e98b60 <Types::Vector<GameCore::AI::BehaviorTree::DataEntry, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x26c42b0);
}

// XP2 pending 0x26c42c0
bool StringTable::GetIndex(unsigned int stringHash, GameCore::AI::BehaviorTree::DataTypes dataType, unsigned int & index) {
    /* XP2 assembly
    0x26c42c0: push   rbp
    0x26c42c1: push   r15
    0x26c42c3: push   r14
    0x26c42c5: push   rbx
    0x26c42c6: sub    rsp,0x48
    0x26c42ca: mov    r14,rcx
    0x26c42cd: mov    r15d,edx
    0x26c42d0: mov    rbx,rdi
    0x26c42d3: mov    DWORD PTR [rsp+0xc],esi
    0x26c42d7: call   1eca580 <Types::Vector<GameCore::AI::BehaviorTree::DataEntry, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26c42dc: mov    rbp,rax
    0x26c42df: mov    rdi,rbx
    0x26c42e2: call   1f29920 <Types::Vector<GameCore::AI::BehaviorTree::DataEntry, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26c42e7: lea    rdx,[rsp+0xc]
    0x26c42ec: mov    rdi,rbp
    0x26c42ef: mov    rsi,rax
    0x26c42f2: call   26c4350 <GameCore::AI::BehaviorTree::DataEntry* eastl::find_if<GameCore::AI::BehaviorTree::DataEntry*, GameCore::AI::BehaviorTree::StringTable::GetIndex(unsigned int, GameCore::AI::BehaviorTree::DataTypes, unsigned int&)::$_0>(GameCore::AI::BehaviorTree::DataEntry*, GameCore::AI::BehaviorTree::DataEntry*, GameCore::AI::BehaviorTree::StringTable::GetIndex(unsigned int, GameCore::AI::BehaviorTree::DataTypes, unsigned int&)::$_0)>
    0x26c42f7: mov    rbp,rax
    0x26c42fa: mov    rdi,rbx
    0x26c42fd: call   1f29920 <Types::Vector<GameCore::AI::BehaviorTree::DataEntry, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26c4302: cmp    rbp,rax
    0x26c4305: je     26c431a
    0x26c4307: movsxd rax,r15d
    0x26c430a: mov    eax,DWORD PTR [rbp+rax*4+0x4]
    0x26c430e: cmp    eax,0xffffffff
    0x26c4311: je     26c4336
    0x26c4313: mov    DWORD PTR [r14],eax
    0x26c4316: mov    al,0x1
    0x26c4318: jmp    26c4338
    0x26c431a: mov    esi,DWORD PTR [rsp+0xc]
    0x26c431e: lea    rbp,[rsp+0x10]
    0x26c4323: mov    rdi,rbp
    0x26c4326: call   1ec2a60 <GameCore::AI::BehaviorTree::DataEntry::DataEntry(unsigned int)@plt>
    0x26c432b: mov    rdi,rbx
    0x26c432e: mov    rsi,rbp
    0x26c4331: call   1f86760 <Types::Vector<GameCore::AI::BehaviorTree::DataEntry, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::DataEntry&&)@plt>
    0x26c4336: xor    eax,eax
    0x26c4338: add    rsp,0x48
    0x26c433c: pop    rbx
    0x26c433d: pop    r14
    0x26c433f: pop    r15
    0x26c4341: pop    rbp
    0x26c4342: ret
    */
    xp2::unimplemented(0x26c42c0);
}

// XP2 pending 0x26c43a0
void StringTable::Clear() {
    /* XP2 assembly
    0x26c43a0: jmp    1e2f180 <Types::Vector<GameCore::AI::BehaviorTree::DataEntry, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    */
    xp2::unimplemented(0x26c43a0);
}

// XP2 pending 0x26c43b0
void StringTable::SetIndex(unsigned int stringHash, GameCore::AI::BehaviorTree::DataTypes dataType, unsigned int index) {
    /* XP2 assembly
    0x26c43b0: push   rbp
    0x26c43b1: push   r15
    0x26c43b3: push   r14
    0x26c43b5: push   rbx
    0x26c43b6: push   rax
    0x26c43b7: mov    r14d,ecx
    0x26c43ba: mov    r15d,edx
    0x26c43bd: mov    rbp,rdi
    0x26c43c0: mov    DWORD PTR [rsp+0x4],esi
    0x26c43c4: call   1eca580 <Types::Vector<GameCore::AI::BehaviorTree::DataEntry, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26c43c9: mov    rbx,rax
    0x26c43cc: mov    rdi,rbp
    0x26c43cf: call   1f29920 <Types::Vector<GameCore::AI::BehaviorTree::DataEntry, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26c43d4: lea    rdx,[rsp+0x4]
    0x26c43d9: mov    rdi,rbx
    0x26c43dc: mov    rsi,rax
    0x26c43df: call   26c4410 <GameCore::AI::BehaviorTree::DataEntry* eastl::find_if<GameCore::AI::BehaviorTree::DataEntry*, GameCore::AI::BehaviorTree::StringTable::SetIndex(unsigned int, GameCore::AI::BehaviorTree::DataTypes, unsigned int)::$_1>(GameCore::AI::BehaviorTree::DataEntry*, GameCore::AI::BehaviorTree::DataEntry*, GameCore::AI::BehaviorTree::StringTable::SetIndex(unsigned int, GameCore::AI::BehaviorTree::DataTypes, unsigned int)::$_1)>
    0x26c43e4: mov    rbx,rax
    0x26c43e7: mov    rdi,rbp
    0x26c43ea: call   1f29920 <Types::Vector<GameCore::AI::BehaviorTree::DataEntry, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26c43ef: cmp    rbx,rax
    0x26c43f2: je     26c4403
    0x26c43f4: movsxd rax,r15d
    0x26c43f7: cmp    DWORD PTR [rbx+rax*4+0x4],0xffffffff
    0x26c43fc: jne    26c4403
    0x26c43fe: mov    DWORD PTR [rbx+rax*4+0x4],r14d
    0x26c4403: add    rsp,0x8
    0x26c4407: pop    rbx
    0x26c4408: pop    r14
    0x26c440a: pop    r15
    0x26c440c: pop    rbp
    0x26c440d: ret
    */
    xp2::unimplemented(0x26c43b0);
}

// XP2 pending 0x26c4e50
StringTable::~StringTable() {
    /* XP2 assembly
    0x26c4e50: jmp    1e59e90 <Types::Vector<GameCore::AI::BehaviorTree::DataEntry, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x26c4e50);
}

// XP2 pending 0x26e75f0
GameCore::AI::BehaviorTree::StringTable & StringTable::operator=(const GameCore::AI::BehaviorTree::StringTable &) {
    /* XP2 assembly
    0x26e75f0: push   rbx
    0x26e75f1: mov    rbx,rdi
    0x26e75f4: call   1eed340 <Types::Vector<GameCore::AI::BehaviorTree::DataEntry, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::BehaviorTree::DataEntry, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26e75f9: mov    rax,rbx
    0x26e75fc: pop    rbx
    0x26e75fd: ret
    */
    xp2::unimplemented(0x26e75f0);
}

} // namespace xp2::GameCore::AI::BehaviorTree
