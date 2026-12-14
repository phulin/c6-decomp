#include "xp2/GameCore/Definition/CivilizationLeader.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21efdd0
void CivilizationLeader::SetCapitalName(const char * capitalName) {
    /* XP2 assembly
    0x21efdd0: add    rdi,0x18
    0x21efdd4: test   rsi,rsi
    0x21efdd7: je     21efdde
    0x21efdd9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21efdde: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21efdd0);
}

// XP2 pending 0x21efdf0
void CivilizationLeader::SetCivilizationType(const char * civilizationType) {
    /* XP2 assembly
    0x21efdf0: add    rdi,0x20
    0x21efdf4: test   rsi,rsi
    0x21efdf7: je     21efdfe
    0x21efdf9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21efdfe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21efdf0);
}

// XP2 pending 0x21efe10
void CivilizationLeader::SetLeaderType(const char * leaderType) {
    /* XP2 assembly
    0x21efe10: add    rdi,0x28
    0x21efe14: test   rsi,rsi
    0x21efe17: je     21efe1e
    0x21efe19: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21efe1e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21efe10);
}

// XP2 pending 0x222a4b0
CivilizationLeader::CivilizationLeader() {
    /* XP2 assembly
    0x222a4b0: push   r15
    0x222a4b2: push   r14
    0x222a4b4: push   r12
    0x222a4b6: push   rbx
    0x222a4b7: push   rax
    0x222a4b8: mov    rbx,rdi
    0x222a4bb: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222a4c0: mov    rax,QWORD PTR [rip+0x18e80e1]        # 3b125a8 <vtable for GameCore::Definition::CivilizationLeader+0xee480>
    0x222a4c7: add    rax,0x10
    0x222a4cb: mov    QWORD PTR [rbx],rax
    0x222a4ce: lea    r14,[rbx+0x18]
    0x222a4d2: mov    rdi,r14
    0x222a4d5: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222a4da: lea    r12,[rbx+0x20]
    0x222a4de: mov    rdi,r12
    0x222a4e1: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222a4e6: lea    rdi,[rbx+0x28]
    0x222a4ea: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222a4ef: add    rsp,0x8
    0x222a4f3: pop    rbx
    0x222a4f4: pop    r12
    0x222a4f6: pop    r14
    0x222a4f8: pop    r15
    0x222a4fa: ret
    0x222a4fb: mov    r15,rax
    0x222a4fe: mov    rdi,r12
    0x222a501: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222a506: jmp    222a50b
    0x222a508: mov    r15,rax
    0x222a50b: mov    rdi,r14
    0x222a50e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222a513: jmp    222a518
    0x222a515: mov    r15,rax
    0x222a518: mov    rdi,rbx
    0x222a51b: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222a520: mov    rdi,r15
    0x222a523: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x222a4b0);
}

// XP2 pending 0x222a530
void CivilizationLeader::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x222a530: mov    DWORD PTR [rdi+0x10],esi
    0x222a533: ret
    */
    xp2::unimplemented(0x222a530);
}

// XP2 pending 0x227a000
// XP2 pending 0x227a040
CivilizationLeader::~CivilizationLeader() {
    /* XP2 assembly
    0x227a000: push   rbx
    0x227a001: mov    rbx,rdi
    0x227a004: mov    rax,QWORD PTR [rip+0x189859d]        # 3b125a8 <vtable for GameCore::Definition::CivilizationLeader+0xee480>
    0x227a00b: add    rax,0x10
    0x227a00f: mov    QWORD PTR [rbx],rax
    0x227a012: lea    rdi,[rbx+0x28]
    0x227a016: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a01b: lea    rdi,[rbx+0x20]
    0x227a01f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a024: lea    rdi,[rbx+0x18]
    0x227a028: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a02d: mov    rdi,rbx
    0x227a030: pop    rbx
    0x227a031: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227a040: push   rbx
    0x227a041: mov    rbx,rdi
    0x227a044: call   1f49a10 <GameCore::Definition::CivilizationLeader::~CivilizationLeader()@plt>
    0x227a049: mov    rdi,rbx
    0x227a04c: pop    rbx
    0x227a04d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227a000);
}

// XP2 pending 0x22b8000
void CivilizationLeader::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22b8000: mov    DWORD PTR [rdi+0x14],esi
    0x22b8003: ret
    */
    xp2::unimplemented(0x22b8000);
}

// XP2 pending 0x231b3c0
void CivilizationLeader::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b3c0: ret
    */
    xp2::unimplemented(0x231b3c0);
}

} // namespace xp2::GameCore::Definition
