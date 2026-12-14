#include "GameCore/Definition/unit_capture.hpp"

namespace GameCore::Definition {

// XP2 pending 0x221c7f0
void UnitCapture::SetBecomesUnitType(const char * becomesUnitType) {
    /* XP2 assembly
    0x221c7f0: add    rdi,0x18
    0x221c7f4: test   rsi,rsi
    0x221c7f7: je     221c7fe
    0x221c7f9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221c7fe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x221c7f0);
}

// XP2 pending 0x221c810
void UnitCapture::SetCapturedUnitType(const char * capturedUnitType) {
    /* XP2 assembly
    0x221c810: add    rdi,0x20
    0x221c814: test   rsi,rsi
    0x221c817: je     221c81e
    0x221c819: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221c81e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x221c810);
}

// XP2 pending 0x2275680
void UnitCapture::Construct() {
    /* XP2 assembly
    0x2275680: push   r15
    0x2275682: push   r14
    0x2275684: push   rbx
    0x2275685: mov    rbx,rdi
    0x2275688: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x227568d: mov    rax,QWORD PTR [rip+0x18987d4]        # 3b0de68 <vtable for GameCore::Definition::UnitCapture+0xe5f40>
    0x2275694: add    rax,0x10
    0x2275698: mov    QWORD PTR [rbx],rax
    0x227569b: lea    r14,[rbx+0x18]
    0x227569f: mov    rdi,r14
    0x22756a2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22756a7: lea    rdi,[rbx+0x20]
    0x22756ab: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22756b0: pop    rbx
    0x22756b1: pop    r14
    0x22756b3: pop    r15
    0x22756b5: ret
    0x22756b6: mov    r15,rax
    0x22756b9: mov    rdi,r14
    0x22756bc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22756c1: jmp    22756c6
    0x22756c3: mov    r15,rax
    0x22756c6: mov    rdi,rbx
    0x22756c9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22756ce: mov    rdi,r15
    0x22756d1: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2275680);
}

// XP2 pending 0x22756e0
void UnitCapture::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x22756e0: mov    DWORD PTR [rdi+0x10],esi
    0x22756e3: ret
    */
    ::xp2::unimplemented(0x22756e0);
}

// XP2 pending 0x22815d0
// XP2 pending 0x2281600
void UnitCapture::Destruct() {
    /* XP2 assembly
    0x22815d0: push   rbx
    0x22815d1: mov    rbx,rdi
    0x22815d4: mov    rax,QWORD PTR [rip+0x188c88d]        # 3b0de68 <vtable for GameCore::Definition::UnitCapture+0xe5f40>
    0x22815db: add    rax,0x10
    0x22815df: mov    QWORD PTR [rbx],rax
    0x22815e2: lea    rdi,[rbx+0x20]
    0x22815e6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22815eb: lea    rdi,[rbx+0x18]
    0x22815ef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22815f4: mov    rdi,rbx
    0x22815f7: pop    rbx
    0x22815f8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2281600: push   rbx
    0x2281601: mov    rbx,rdi
    0x2281604: call   1e6a810 <GameCore::Definition::UnitCapture::~UnitCapture()@plt>
    0x2281609: mov    rdi,rbx
    0x228160c: pop    rbx
    0x228160d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x22815d0);
}

// XP2 pending 0x2313380
void UnitCapture::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x2313380: mov    DWORD PTR [rdi+0x14],esi
    0x2313383: ret
    */
    ::xp2::unimplemented(0x2313380);
}

// XP2 pending 0x231ef80
void UnitCapture::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231ef80: ret
    */
    ::xp2::unimplemented(0x231ef80);
}

// XP2 pending 0x2324030
int32_t UnitCapture::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2324030: mov    eax,DWORD PTR [rdi+0x10]
    0x2324033: ret
    */
    ::xp2::unimplemented(0x2324030);
}

// XP2 pending 0x2324dd0
void UnitCapture::SetBecomeUnitReference(const GameCore::Definition::Unit * becomeUnitReference) {
    /* XP2 assembly
    0x2324dd0: mov    QWORD PTR [rdi+0x28],rsi
    0x2324dd4: ret
    */
    ::xp2::unimplemented(0x2324dd0);
}

} // namespace GameCore::Definition
