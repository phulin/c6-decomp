#include "xp2/GameCore/Definition/BarbarianTribe_ExtraUnit.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21ea630
void BarbarianTribe_ExtraUnit::SetTribeType(const char * tribeType) {
    /* XP2 assembly
    0x21ea630: push   r14
    0x21ea632: push   rbx
    0x21ea633: push   rax
    0x21ea634: mov    rbx,rsi
    0x21ea637: mov    r14,rdi
    0x21ea63a: lea    rdi,[r14+0x28]
    0x21ea63e: test   rbx,rbx
    0x21ea641: je     21ea655
    0x21ea643: mov    rsi,rbx
    0x21ea646: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ea64b: mov    rdi,rbx
    0x21ea64e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ea653: jmp    21ea65c
    0x21ea655: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21ea65a: xor    eax,eax
    0x21ea65c: mov    DWORD PTR [r14+0x18],eax
    0x21ea660: add    rsp,0x8
    0x21ea664: pop    rbx
    0x21ea665: pop    r14
    0x21ea667: ret
    */
    xp2::unimplemented(0x21ea630);
}

// XP2 pending 0x21ea670
void BarbarianTribe_ExtraUnit::SetUnitType(const char * unitType) {
    /* XP2 assembly
    0x21ea670: push   r14
    0x21ea672: push   rbx
    0x21ea673: push   rax
    0x21ea674: mov    rbx,rsi
    0x21ea677: mov    r14,rdi
    0x21ea67a: lea    rdi,[r14+0x30]
    0x21ea67e: test   rbx,rbx
    0x21ea681: je     21ea695
    0x21ea683: mov    rsi,rbx
    0x21ea686: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ea68b: mov    rdi,rbx
    0x21ea68e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ea693: jmp    21ea69c
    0x21ea695: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21ea69a: xor    eax,eax
    0x21ea69c: mov    DWORD PTR [r14+0x1c],eax
    0x21ea6a0: add    rsp,0x8
    0x21ea6a4: pop    rbx
    0x21ea6a5: pop    r14
    0x21ea6a7: ret
    */
    xp2::unimplemented(0x21ea670);
}

// XP2 pending 0x2222910
BarbarianTribe_ExtraUnit::BarbarianTribe_ExtraUnit() {
    /* XP2 assembly
    0x2222910: push   r15
    0x2222912: push   r14
    0x2222914: push   rbx
    0x2222915: mov    rbx,rdi
    0x2222918: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222291d: mov    rax,QWORD PTR [rip+0x18f2a64]        # 3b15388 <vtable for GameCore::Definition::BarbarianTribe_ExtraUnit+0xf1b20>
    0x2222924: add    rax,0x10
    0x2222928: mov    QWORD PTR [rbx],rax
    0x222292b: lea    r14,[rbx+0x28]
    0x222292f: mov    rdi,r14
    0x2222932: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2222937: lea    rdi,[rbx+0x30]
    0x222293b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2222940: pop    rbx
    0x2222941: pop    r14
    0x2222943: pop    r15
    0x2222945: ret
    0x2222946: mov    r15,rax
    0x2222949: mov    rdi,r14
    0x222294c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2222951: jmp    2222956
    0x2222953: mov    r15,rax
    0x2222956: mov    rdi,rbx
    0x2222959: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222295e: mov    rdi,r15
    0x2222961: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2222910);
}

// XP2 pending 0x2222970
void BarbarianTribe_ExtraUnit::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2222970: mov    DWORD PTR [rdi+0x10],esi
    0x2222973: ret
    */
    xp2::unimplemented(0x2222970);
}

// XP2 pending 0x2222980
void BarbarianTribe_ExtraUnit::SetNumber(int32_t number) {
    /* XP2 assembly
    0x2222980: mov    DWORD PTR [rdi+0x20],esi
    0x2222983: ret
    */
    xp2::unimplemented(0x2222980);
}

// XP2 pending 0x22789c0
// XP2 pending 0x22789f0
BarbarianTribe_ExtraUnit::~BarbarianTribe_ExtraUnit() {
    /* XP2 assembly
    0x22789c0: push   rbx
    0x22789c1: mov    rbx,rdi
    0x22789c4: mov    rax,QWORD PTR [rip+0x189c9bd]        # 3b15388 <vtable for GameCore::Definition::BarbarianTribe_ExtraUnit+0xf1b20>
    0x22789cb: add    rax,0x10
    0x22789cf: mov    QWORD PTR [rbx],rax
    0x22789d2: lea    rdi,[rbx+0x30]
    0x22789d6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22789db: lea    rdi,[rbx+0x28]
    0x22789df: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22789e4: mov    rdi,rbx
    0x22789e7: pop    rbx
    0x22789e8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x22789f0: push   rbx
    0x22789f1: mov    rbx,rdi
    0x22789f4: call   1f65e30 <GameCore::Definition::BarbarianTribe_ExtraUnit::~BarbarianTribe_ExtraUnit()@plt>
    0x22789f9: mov    rdi,rbx
    0x22789fc: pop    rbx
    0x22789fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x22789c0);
}

// XP2 pending 0x22ac900
void BarbarianTribe_ExtraUnit::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22ac900: mov    DWORD PTR [rdi+0x14],esi
    0x22ac903: ret
    */
    xp2::unimplemented(0x22ac900);
}

// XP2 pending 0x231ad60
void BarbarianTribe_ExtraUnit::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231ad60: ret
    */
    xp2::unimplemented(0x231ad60);
}

} // namespace xp2::GameCore::Definition
