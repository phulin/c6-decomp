#include "GameCore/Definition/governor_xp2.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21fc100
void Governor_XP2::SetGovernorType(const char * governorType) {
    /* XP2 assembly
    0x21fc100: push   r14
    0x21fc102: push   rbx
    0x21fc103: push   rax
    0x21fc104: mov    rbx,rsi
    0x21fc107: mov    r14,rdi
    0x21fc10a: lea    rdi,[r14+0x20]
    0x21fc10e: test   rbx,rbx
    0x21fc111: je     21fc125
    0x21fc113: mov    rsi,rbx
    0x21fc116: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fc11b: mov    rdi,rbx
    0x21fc11e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fc123: jmp    21fc12c
    0x21fc125: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fc12a: xor    eax,eax
    0x21fc12c: mov    DWORD PTR [r14+0x18],eax
    0x21fc130: add    rsp,0x8
    0x21fc134: pop    rbx
    0x21fc135: pop    r14
    0x21fc137: ret
    */
    ::xp2::unimplemented(0x21fc100);
}

// XP2 pending 0x2237640
void Governor_XP2::Construct() {
    /* XP2 assembly
    0x2237640: push   r14
    0x2237642: push   rbx
    0x2237643: push   rax
    0x2237644: mov    rbx,rdi
    0x2237647: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223764c: mov    rax,QWORD PTR [rip+0x18e7c2d]        # 3b1f280 <vtable for GameCore::Definition::Governor_XP2+0xf9c98>
    0x2237653: add    rax,0x10
    0x2237657: mov    QWORD PTR [rbx],rax
    0x223765a: lea    rdi,[rbx+0x20]
    0x223765e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2237663: add    rsp,0x8
    0x2237667: pop    rbx
    0x2237668: pop    r14
    0x223766a: ret
    0x223766b: mov    r14,rax
    0x223766e: mov    rdi,rbx
    0x2237671: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2237676: mov    rdi,r14
    0x2237679: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2237640);
}

// XP2 pending 0x2237680
void Governor_XP2::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2237680: mov    DWORD PTR [rdi+0x10],esi
    0x2237683: ret
    */
    ::xp2::unimplemented(0x2237680);
}

// XP2 pending 0x2237690
void Governor_XP2::SetIsAssignToMajor(bool assignToMajor) {
    /* XP2 assembly
    0x2237690: mov    al,BYTE PTR [rdi+0x28]
    0x2237693: and    al,0xfe
    0x2237695: or     al,sil
    0x2237698: mov    BYTE PTR [rdi+0x28],al
    0x223769b: ret
    */
    ::xp2::unimplemented(0x2237690);
}

// XP2 pending 0x227cb30
// XP2 pending 0x227cb60
void Governor_XP2::Destruct() {
    /* XP2 assembly
    0x227cb30: push   rbx
    0x227cb31: mov    rbx,rdi
    0x227cb34: mov    rax,QWORD PTR [rip+0x18a2745]        # 3b1f280 <vtable for GameCore::Definition::Governor_XP2+0xf9c98>
    0x227cb3b: add    rax,0x10
    0x227cb3f: mov    QWORD PTR [rbx],rax
    0x227cb42: lea    rdi,[rbx+0x20]
    0x227cb46: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cb4b: mov    rdi,rbx
    0x227cb4e: pop    rbx
    0x227cb4f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227cb60: push   rbx
    0x227cb61: mov    rbx,rdi
    0x227cb64: call   1ed9e80 <GameCore::Definition::Governor_XP2::~Governor_XP2()@plt>
    0x227cb69: mov    rdi,rbx
    0x227cb6c: pop    rbx
    0x227cb6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227cb30);
}

// XP2 pending 0x22d4880
void Governor_XP2::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22d4880: mov    DWORD PTR [rdi+0x14],esi
    0x22d4883: ret
    */
    ::xp2::unimplemented(0x22d4880);
}

// XP2 pending 0x231c500
void Governor_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c500: push   r14
    0x231c502: push   rbx
    0x231c503: push   rax
    0x231c504: mov    r14,rsi
    0x231c507: mov    rbx,rdi
    0x231c50a: call   1f10080 <GameCore::Definition::Governor_XP2::GetTypeName() const@plt>
    0x231c50f: mov    rdi,rbx
    0x231c512: mov    rsi,r14
    0x231c515: mov    rdx,rax
    0x231c518: add    rsp,0x8
    0x231c51c: pop    rbx
    0x231c51d: pop    r14
    0x231c51f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231c500);
}

// XP2 pending 0x231c530
const char * Governor_XP2::GetTypeName() const {
    /* XP2 assembly
    0x231c530: add    rdi,0x20
    0x231c534: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231c530);
}

} // namespace GameCore::Definition
