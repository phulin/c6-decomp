#include "GameCore/Definition/month.hpp"

namespace GameCore::Definition {

// XP2 pending 0x22033e0
void Month::SetDescription(const char * description) {
    /* XP2 assembly
    0x22033e0: add    rdi,0x20
    0x22033e4: test   rsi,rsi
    0x22033e7: je     22033ee
    0x22033e9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22033ee: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x22033e0);
}

// XP2 pending 0x2203400
void Month::SetMonthType(const char * monthType) {
    /* XP2 assembly
    0x2203400: push   r14
    0x2203402: push   rbx
    0x2203403: push   rax
    0x2203404: mov    rbx,rsi
    0x2203407: mov    r14,rdi
    0x220340a: lea    rdi,[r14+0x28]
    0x220340e: test   rbx,rbx
    0x2203411: je     2203425
    0x2203413: mov    rsi,rbx
    0x2203416: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220341b: mov    rdi,rbx
    0x220341e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2203423: jmp    220342c
    0x2203425: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x220342a: xor    eax,eax
    0x220342c: mov    DWORD PTR [r14+0x18],eax
    0x2203430: add    rsp,0x8
    0x2203434: pop    rbx
    0x2203435: pop    r14
    0x2203437: ret
    */
    ::xp2::unimplemented(0x2203400);
}

// XP2 pending 0x223f480
void Month::Construct() {
    /* XP2 assembly
    0x223f480: push   r15
    0x223f482: push   r14
    0x223f484: push   rbx
    0x223f485: mov    rbx,rdi
    0x223f488: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223f48d: mov    rax,QWORD PTR [rip+0x18da804]        # 3b19c98 <vtable for GameCore::Definition::Month+0xf3b30>
    0x223f494: add    rax,0x10
    0x223f498: mov    QWORD PTR [rbx],rax
    0x223f49b: lea    r14,[rbx+0x20]
    0x223f49f: mov    rdi,r14
    0x223f4a2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223f4a7: lea    rdi,[rbx+0x28]
    0x223f4ab: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223f4b0: pop    rbx
    0x223f4b1: pop    r14
    0x223f4b3: pop    r15
    0x223f4b5: ret
    0x223f4b6: mov    r15,rax
    0x223f4b9: mov    rdi,r14
    0x223f4bc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223f4c1: jmp    223f4c6
    0x223f4c3: mov    r15,rax
    0x223f4c6: mov    rdi,rbx
    0x223f4c9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223f4ce: mov    rdi,r15
    0x223f4d1: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x223f480);
}

// XP2 pending 0x223f4e0
void Month::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x223f4e0: mov    DWORD PTR [rdi+0x10],esi
    0x223f4e3: ret
    */
    ::xp2::unimplemented(0x223f4e0);
}

// XP2 pending 0x227e130
// XP2 pending 0x227e160
void Month::Destruct() {
    /* XP2 assembly
    0x227e130: push   rbx
    0x227e131: mov    rbx,rdi
    0x227e134: mov    rax,QWORD PTR [rip+0x189bb5d]        # 3b19c98 <vtable for GameCore::Definition::Month+0xf3b30>
    0x227e13b: add    rax,0x10
    0x227e13f: mov    QWORD PTR [rbx],rax
    0x227e142: lea    rdi,[rbx+0x28]
    0x227e146: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e14b: lea    rdi,[rbx+0x20]
    0x227e14f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e154: mov    rdi,rbx
    0x227e157: pop    rbx
    0x227e158: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227e160: push   rbx
    0x227e161: mov    rbx,rdi
    0x227e164: call   1eb8820 <GameCore::Definition::Month::~Month()@plt>
    0x227e169: mov    rdi,rbx
    0x227e16c: pop    rbx
    0x227e16d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227e130);
}

// XP2 pending 0x22e8020
void Month::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22e8020: mov    DWORD PTR [rdi+0x14],esi
    0x22e8023: ret
    */
    ::xp2::unimplemented(0x22e8020);
}

// XP2 pending 0x22e8550
uint32_t Month::GetTypeHash() const {
    /* XP2 assembly
    0x22e8550: mov    eax,DWORD PTR [rdi+0x18]
    0x22e8553: ret
    */
    ::xp2::unimplemented(0x22e8550);
}

// XP2 pending 0x231d090
void Month::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d090: push   r14
    0x231d092: push   rbx
    0x231d093: push   rax
    0x231d094: mov    r14,rsi
    0x231d097: mov    rbx,rdi
    0x231d09a: call   1ee0a40 <GameCore::Definition::Month::GetTypeName() const@plt>
    0x231d09f: mov    rdi,rbx
    0x231d0a2: mov    rsi,r14
    0x231d0a5: mov    rdx,rax
    0x231d0a8: add    rsp,0x8
    0x231d0ac: pop    rbx
    0x231d0ad: pop    r14
    0x231d0af: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231d090);
}

// XP2 pending 0x231d0c0
const char * Month::GetTypeName() const {
    /* XP2 assembly
    0x231d0c0: add    rdi,0x28
    0x231d0c4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231d0c0);
}

// XP2 pending 0x29651a0
const char * Month::GetDescription() const {
    /* XP2 assembly
    0x29651a0: add    rdi,0x20
    0x29651a4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x29651a0);
}

} // namespace GameCore::Definition
