#include "GameCore/Definition/map_xp2.hpp"

namespace GameCore::Definition {

// XP2 pending 0x22025b0
void Map_XP2::SetMapSizeType(const char * mapSizeType) {
    /* XP2 assembly
    0x22025b0: push   r14
    0x22025b2: push   rbx
    0x22025b3: push   rax
    0x22025b4: mov    rbx,rsi
    0x22025b7: mov    r14,rdi
    0x22025ba: lea    rdi,[r14+0x38]
    0x22025be: test   rbx,rbx
    0x22025c1: je     22025d5
    0x22025c3: mov    rsi,rbx
    0x22025c6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22025cb: mov    rdi,rbx
    0x22025ce: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x22025d3: jmp    22025dc
    0x22025d5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x22025da: xor    eax,eax
    0x22025dc: mov    DWORD PTR [r14+0x18],eax
    0x22025e0: add    rsp,0x8
    0x22025e4: pop    rbx
    0x22025e5: pop    r14
    0x22025e7: ret
    */
    ::xp2::unimplemented(0x22025b0);
}

// XP2 pending 0x223ec10
void Map_XP2::Construct() {
    /* XP2 assembly
    0x223ec10: push   r14
    0x223ec12: push   rbx
    0x223ec13: push   rax
    0x223ec14: mov    rbx,rdi
    0x223ec17: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223ec1c: mov    rax,QWORD PTR [rip+0x18cbc7d]        # 3b0a8a0 <vtable for GameCore::Definition::Map_XP2+0xe48b8>
    0x223ec23: add    rax,0x10
    0x223ec27: mov    QWORD PTR [rbx],rax
    0x223ec2a: lea    rdi,[rbx+0x38]
    0x223ec2e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223ec33: add    rsp,0x8
    0x223ec37: pop    rbx
    0x223ec38: pop    r14
    0x223ec3a: ret
    0x223ec3b: mov    r14,rax
    0x223ec3e: mov    rdi,rbx
    0x223ec41: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223ec46: mov    rdi,r14
    0x223ec49: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x223ec10);
}

// XP2 pending 0x227dee0
// XP2 pending 0x227df10
void Map_XP2::Destruct() {
    /* XP2 assembly
    0x227dee0: push   rbx
    0x227dee1: mov    rbx,rdi
    0x227dee4: mov    rax,QWORD PTR [rip+0x188c9b5]        # 3b0a8a0 <vtable for GameCore::Definition::Map_XP2+0xe48b8>
    0x227deeb: add    rax,0x10
    0x227deef: mov    QWORD PTR [rbx],rax
    0x227def2: lea    rdi,[rbx+0x38]
    0x227def6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227defb: mov    rdi,rbx
    0x227defe: pop    rbx
    0x227deff: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227df10: push   rbx
    0x227df11: mov    rbx,rdi
    0x227df14: call   1eacbf0 <GameCore::Definition::Map_XP2::~Map_XP2()@plt>
    0x227df19: mov    rdi,rbx
    0x227df1c: pop    rbx
    0x227df1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227dee0);
}

// XP2 pending 0x231ce40
void Map_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ce40: push   r14
    0x231ce42: push   rbx
    0x231ce43: push   rax
    0x231ce44: mov    r14,rsi
    0x231ce47: mov    rbx,rdi
    0x231ce4a: call   1fb6f90 <GameCore::Definition::Map_XP2::GetTypeName() const@plt>
    0x231ce4f: mov    rdi,rbx
    0x231ce52: mov    rsi,r14
    0x231ce55: mov    rdx,rax
    0x231ce58: add    rsp,0x8
    0x231ce5c: pop    rbx
    0x231ce5d: pop    r14
    0x231ce5f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231ce40);
}

// XP2 pending 0x231ce70
const char * Map_XP2::GetTypeName() const {
    /* XP2 assembly
    0x231ce70: add    rdi,0x38
    0x231ce74: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231ce70);
}

} // namespace GameCore::Definition
