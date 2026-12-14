#include "xp2/GameCore/AI/Operation/OperationConditionFunctions.hpp"

namespace xp2::GameCore::AI::Operation {

// XP2 pending 0x21018b0
OperationConditionFunctions::~OperationConditionFunctions() {
    /* XP2 assembly
    0x21018b0: jmp    1ed5350 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, std::__1::function<bool (GameCore::AI::Operation::Operation const*)> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::AI::Operation::Operation const*)> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::~hashtable()@plt>
    */
    xp2::unimplemented(0x21018b0);
}

// XP2 pending 0x215dfc0
bool OperationConditionFunctions::MeetsCondition(unsigned int conditionHash, const GameCore::AI::Operation::Operation * operation) {
    /* XP2 assembly
    0x215dfc0: push   r15
    0x215dfc2: push   r14
    0x215dfc4: push   r12
    0x215dfc6: push   rbx
    0x215dfc7: sub    rsp,0x28
    0x215dfcb: mov    r14,rdx
    0x215dfce: mov    rbx,rdi
    0x215dfd1: mov    DWORD PTR [rsp+0x4],esi
    0x215dfd5: lea    r15,[rsp+0x18]
    0x215dfda: lea    rdx,[rsp+0x4]
    0x215dfdf: mov    rdi,r15
    0x215dfe2: mov    rsi,rbx
    0x215dfe5: call   1eef1f0 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, std::__1::function<bool (GameCore::AI::Operation::Operation const*)> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::AI::Operation::Operation const*)> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::find(unsigned int const&)@plt>
    0x215dfea: lea    r12,[rsp+0x8]
    0x215dfef: mov    rdi,r12
    0x215dff2: mov    rsi,rbx
    0x215dff5: call   1f65e80 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, std::__1::function<bool (GameCore::AI::Operation::Operation const*)> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::AI::Operation::Operation const*)> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::end()@plt>
    0x215dffa: mov    rdi,r15
    0x215dffd: mov    rsi,r12
    0x215e000: call   1ec9250 <bool eastl::operator!=<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::AI::Operation::Operation const*)> >, false>(eastl::hashtable_iterator_base<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::AI::Operation::Operation const*)> >, false> const&, eastl::hashtable_iterator_base<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::AI::Operation::Operation const*)> >, false> const&)@plt>
    0x215e005: test   al,al
    0x215e007: je     215e023
    0x215e009: lea    rsi,[rsp+0x4]
    0x215e00e: mov    rdi,rbx
    0x215e011: call   1eadb80 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::AI::Operation::Operation const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x215e016: mov    rdi,rax
    0x215e019: mov    rsi,r14
    0x215e01c: call   1fb4d00 <std::__1::function<bool (GameCore::AI::Operation::Operation const*)>::operator()(GameCore::AI::Operation::Operation const*) const@plt>
    0x215e021: jmp    215e025
    0x215e023: xor    eax,eax
    0x215e025: add    rsp,0x28
    0x215e029: pop    rbx
    0x215e02a: pop    r12
    0x215e02c: pop    r14
    0x215e02e: pop    r15
    0x215e030: ret
    */
    xp2::unimplemented(0x215dfc0);
}

// XP2 pending 0x215e070
OperationConditionFunctions::OperationConditionFunctions() {
    /* XP2 assembly
    0x215e070: push   r14
    0x215e072: push   rbx
    0x215e073: push   rax
    0x215e074: mov    rbx,rdi
    0x215e077: lea    rsi,[rip+0xc9cc06]        # 2dfac84 <_fini+0xcb0>
    0x215e07e: mov    r14,rsp
    0x215e081: mov    rdi,r14
    0x215e084: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x215e089: mov    rdi,rbx
    0x215e08c: mov    rsi,r14
    0x215e08f: call   1e712e0 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::AI::Operation::Operation const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::hash_map(eastl::allocator const&)@plt>
    0x215e094: add    rsp,0x8
    0x215e098: pop    rbx
    0x215e099: pop    r14
    0x215e09b: ret
    */
    xp2::unimplemented(0x215e070);
}

// XP2 pending 0x215e0a0
void OperationConditionFunctions::Initialize() {
    /* XP2 assembly
    0x215e0a0: push   rbx
    0x215e0a1: sub    rsp,0x40
    0x215e0a5: mov    rbx,rdi
    0x215e0a8: mov    rdx,QWORD PTR [rip+0x19b9211]        # 3b172c0 <GameCore::AI::Operation::OperationConditionFunctions::IsCoastalTarget(GameCore::AI::Operation::Operation const*)+0x19b91b0>
    0x215e0af: lea    rdi,[rsp+0x10]
    0x215e0b4: xor    ecx,ecx
    0x215e0b6: mov    rsi,rbx
    0x215e0b9: call   1fb1180 <std::__1::function<bool (GameCore::AI::Operation::Operation const*)> GameCore::Message::Slot<GameCore::AI::Operation::OperationConditionFunctions, bool, GameCore::AI::Operation::Operation const*>(GameCore::AI::Operation::OperationConditionFunctions*, bool (GameCore::AI::Operation::OperationConditionFunctions::*)(GameCore::AI::Operation::Operation const*))@plt>
    0x215e0be: lea    rdi,[rip+0xcce594]        # 2e2c659 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x1f9>
    0x215e0c5: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x215e0ca: mov    DWORD PTR [rsp+0xc],eax
    0x215e0ce: lea    rsi,[rsp+0xc]
    0x215e0d3: mov    rdi,rbx
    0x215e0d6: call   1eadb80 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::AI::Operation::Operation const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x215e0db: lea    rbx,[rsp+0x10]
    0x215e0e0: mov    rdi,rax
    0x215e0e3: mov    rsi,rbx
    0x215e0e6: call   1e7f570 <std::__1::function<bool (GameCore::AI::Operation::Operation const*)>::operator=(std::__1::function<bool (GameCore::AI::Operation::Operation const*)>&&)@plt>
    0x215e0eb: mov    rdi,rbx
    0x215e0ee: call   1e30c10 <std::__1::function<bool (GameCore::AI::Operation::Operation const*)>::~function()@plt>
    0x215e0f3: add    rsp,0x40
    0x215e0f7: pop    rbx
    0x215e0f8: ret
    0x215e0f9: mov    rbx,rax
    0x215e0fc: lea    rdi,[rsp+0x10]
    0x215e101: call   1e30c10 <std::__1::function<bool (GameCore::AI::Operation::Operation const*)>::~function()@plt>
    0x215e106: mov    rdi,rbx
    0x215e109: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x215e0a0);
}

// XP2 pending 0x215e110
bool OperationConditionFunctions::IsCoastalTarget(const GameCore::AI::Operation::Operation * op) {
    /* XP2 assembly
    0x215e110: push   rbx
    0x215e111: sub    rsp,0x10
    0x215e115: test   rsi,rsi
    0x215e118: je     215e15d
    0x215e11a: mov    rdi,rsi
    0x215e11d: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x215e122: lea    rbx,[rsp+0x8]
    0x215e127: mov    rdi,rbx
    0x215e12a: mov    rsi,rax
    0x215e12d: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x215e132: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x215e137: mov    rcx,QWORD PTR [rax]
    0x215e13a: mov    rdi,rax
    0x215e13d: mov    rsi,rbx
    0x215e140: call   QWORD PTR [rcx+0x78]
    0x215e143: test   rax,rax
    0x215e146: je     215e15d
    0x215e148: mov    esi,0xffffffff
    0x215e14d: mov    rdi,rax
    0x215e150: call   1fb8ea8 <GameCore::Map::Plot::Instance::IsCoastalLand(int) const@plt>
    0x215e155: test   al,al
    0x215e157: je     215e15d
    0x215e159: mov    al,0x1
    0x215e15b: jmp    215e15f
    0x215e15d: xor    eax,eax
    0x215e15f: add    rsp,0x10
    0x215e163: pop    rbx
    0x215e164: ret
    */
    xp2::unimplemented(0x215e110);
}

// XP2 pending 0x215e170
void OperationConditionFunctions::Uninitialize() {
    /* XP2 assembly
    0x215e170: jmp    1e8cbe0 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, std::__1::function<bool (GameCore::AI::Operation::Operation const*)> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::AI::Operation::Operation const*)> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::clear()@plt>
    */
    xp2::unimplemented(0x215e170);
}

} // namespace xp2::GameCore::AI::Operation
