#include "xp2/GameCore/Definition/GoodyHutSubType_XP2.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fa560
void GoodyHutSubType_XP2::SetSubTypeGoodyHut(const char * subTypeGoodyHut) {
    /* XP2 assembly
    0x21fa560: push   r14
    0x21fa562: push   rbx
    0x21fa563: push   rax
    0x21fa564: mov    rbx,rsi
    0x21fa567: mov    r14,rdi
    0x21fa56a: lea    rdi,[r14+0x20]
    0x21fa56e: test   rbx,rbx
    0x21fa571: je     21fa585
    0x21fa573: mov    rsi,rbx
    0x21fa576: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fa57b: mov    rdi,rbx
    0x21fa57e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fa583: jmp    21fa58c
    0x21fa585: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fa58a: xor    eax,eax
    0x21fa58c: mov    DWORD PTR [r14+0x18],eax
    0x21fa590: add    rsp,0x8
    0x21fa594: pop    rbx
    0x21fa595: pop    r14
    0x21fa597: ret
    */
    xp2::unimplemented(0x21fa560);
}

// XP2 pending 0x2235ba0
GoodyHutSubType_XP2::GoodyHutSubType_XP2() {
    /* XP2 assembly
    0x2235ba0: push   r14
    0x2235ba2: push   rbx
    0x2235ba3: push   rax
    0x2235ba4: mov    rbx,rdi
    0x2235ba7: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2235bac: mov    rax,QWORD PTR [rip+0x18d709d]        # 3b0cc50 <vtable for GameCore::Definition::GoodyHutSubType_XP2+0xe7aa8>
    0x2235bb3: add    rax,0x10
    0x2235bb7: mov    QWORD PTR [rbx],rax
    0x2235bba: lea    rdi,[rbx+0x20]
    0x2235bbe: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2235bc3: add    rsp,0x8
    0x2235bc7: pop    rbx
    0x2235bc8: pop    r14
    0x2235bca: ret
    0x2235bcb: mov    r14,rax
    0x2235bce: mov    rdi,rbx
    0x2235bd1: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2235bd6: mov    rdi,r14
    0x2235bd9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2235ba0);
}

// XP2 pending 0x2235be0
void GoodyHutSubType_XP2::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2235be0: mov    DWORD PTR [rdi+0x10],esi
    0x2235be3: ret
    */
    xp2::unimplemented(0x2235be0);
}

// XP2 pending 0x2235bf0
void GoodyHutSubType_XP2::SetIsCityState(bool cityState) {
    /* XP2 assembly
    0x2235bf0: mov    al,BYTE PTR [rdi+0x28]
    0x2235bf3: and    al,0xfe
    0x2235bf5: or     al,sil
    0x2235bf8: mov    BYTE PTR [rdi+0x28],al
    0x2235bfb: ret
    */
    xp2::unimplemented(0x2235bf0);
}

// XP2 pending 0x2235c00
void GoodyHutSubType_XP2::SetIsStrategicResources(bool strategicResources) {
    /* XP2 assembly
    0x2235c00: mov    al,BYTE PTR [rdi+0x28]
    0x2235c03: add    sil,sil
    0x2235c06: and    al,0xfd
    0x2235c08: or     al,sil
    0x2235c0b: mov    BYTE PTR [rdi+0x28],al
    0x2235c0e: ret
    */
    xp2::unimplemented(0x2235c00);
}

// XP2 pending 0x227c410
// XP2 pending 0x227c440
GoodyHutSubType_XP2::~GoodyHutSubType_XP2() {
    /* XP2 assembly
    0x227c410: push   rbx
    0x227c411: mov    rbx,rdi
    0x227c414: mov    rax,QWORD PTR [rip+0x1890835]        # 3b0cc50 <vtable for GameCore::Definition::GoodyHutSubType_XP2+0xe7aa8>
    0x227c41b: add    rax,0x10
    0x227c41f: mov    QWORD PTR [rbx],rax
    0x227c422: lea    rdi,[rbx+0x20]
    0x227c426: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c42b: mov    rdi,rbx
    0x227c42e: pop    rbx
    0x227c42f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227c440: push   rbx
    0x227c441: mov    rbx,rdi
    0x227c444: call   1e682c0 <GameCore::Definition::GoodyHutSubType_XP2::~GoodyHutSubType_XP2()@plt>
    0x227c449: mov    rdi,rbx
    0x227c44c: pop    rbx
    0x227c44d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227c410);
}

// XP2 pending 0x22d0470
void GoodyHutSubType_XP2::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22d0470: mov    DWORD PTR [rdi+0x14],esi
    0x22d0473: ret
    */
    xp2::unimplemented(0x22d0470);
}

// XP2 pending 0x231c260
void GoodyHutSubType_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c260: push   r14
    0x231c262: push   rbx
    0x231c263: push   rax
    0x231c264: mov    r14,rsi
    0x231c267: mov    rbx,rdi
    0x231c26a: call   1ef4d30 <GameCore::Definition::GoodyHutSubType_XP2::GetTypeName() const@plt>
    0x231c26f: mov    rdi,rbx
    0x231c272: mov    rsi,r14
    0x231c275: mov    rdx,rax
    0x231c278: add    rsp,0x8
    0x231c27c: pop    rbx
    0x231c27d: pop    r14
    0x231c27f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231c260);
}

// XP2 pending 0x231c290
const char * GoodyHutSubType_XP2::GetTypeName() const {
    /* XP2 assembly
    0x231c290: add    rdi,0x20
    0x231c294: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231c290);
}

} // namespace xp2::GameCore::Definition
