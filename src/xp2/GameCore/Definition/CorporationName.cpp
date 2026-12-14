#include "xp2/GameCore/Definition/CorporationName.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f1a30
void CorporationName::SetNameType(const char * nameType) {
    /* XP2 assembly
    0x21f1a30: add    rdi,0x20
    0x21f1a34: test   rsi,rsi
    0x21f1a37: je     21f1a3e
    0x21f1a39: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f1a3e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f1a30);
}

// XP2 pending 0x21f1a50
void CorporationName::SetTextKey(const char * textKey) {
    /* XP2 assembly
    0x21f1a50: add    rdi,0x28
    0x21f1a54: test   rsi,rsi
    0x21f1a57: je     21f1a5e
    0x21f1a59: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f1a5e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f1a50);
}

// XP2 pending 0x222b4a0
CorporationName::CorporationName() {
    /* XP2 assembly
    0x222b4a0: push   r15
    0x222b4a2: push   r14
    0x222b4a4: push   rbx
    0x222b4a5: mov    rbx,rdi
    0x222b4a8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222b4ad: mov    rax,QWORD PTR [rip+0x18ecc24]        # 3b180d8 <vtable for GameCore::Definition::CorporationName+0xf3d70>
    0x222b4b4: add    rax,0x10
    0x222b4b8: mov    QWORD PTR [rbx],rax
    0x222b4bb: lea    r14,[rbx+0x20]
    0x222b4bf: mov    rdi,r14
    0x222b4c2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222b4c7: lea    rdi,[rbx+0x28]
    0x222b4cb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222b4d0: pop    rbx
    0x222b4d1: pop    r14
    0x222b4d3: pop    r15
    0x222b4d5: ret
    0x222b4d6: mov    r15,rax
    0x222b4d9: mov    rdi,r14
    0x222b4dc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222b4e1: jmp    222b4e6
    0x222b4e3: mov    r15,rax
    0x222b4e6: mov    rdi,rbx
    0x222b4e9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222b4ee: mov    rdi,r15
    0x222b4f1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x222b4a0);
}

// XP2 pending 0x222b500
void CorporationName::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x222b500: mov    DWORD PTR [rdi+0x10],esi
    0x222b503: ret
    */
    xp2::unimplemented(0x222b500);
}

// XP2 pending 0x222b510
void CorporationName::SetID(int32_t iD) {
    /* XP2 assembly
    0x222b510: mov    DWORD PTR [rdi+0x18],esi
    0x222b513: ret
    */
    xp2::unimplemented(0x222b510);
}

// XP2 pending 0x227a420
// XP2 pending 0x227a450
CorporationName::~CorporationName() {
    /* XP2 assembly
    0x227a420: push   rbx
    0x227a421: mov    rbx,rdi
    0x227a424: mov    rax,QWORD PTR [rip+0x189dcad]        # 3b180d8 <vtable for GameCore::Definition::CorporationName+0xf3d70>
    0x227a42b: add    rax,0x10
    0x227a42f: mov    QWORD PTR [rbx],rax
    0x227a432: lea    rdi,[rbx+0x28]
    0x227a436: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a43b: lea    rdi,[rbx+0x20]
    0x227a43f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a444: mov    rdi,rbx
    0x227a447: pop    rbx
    0x227a448: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227a450: push   rbx
    0x227a451: mov    rbx,rdi
    0x227a454: call   1ed24c0 <GameCore::Definition::CorporationName::~CorporationName()@plt>
    0x227a459: mov    rdi,rbx
    0x227a45c: pop    rbx
    0x227a45d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227a420);
}

// XP2 pending 0x22bafa0
void CorporationName::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22bafa0: mov    DWORD PTR [rdi+0x14],esi
    0x22bafa3: ret
    */
    xp2::unimplemented(0x22bafa0);
}

// XP2 pending 0x231b5d0
void CorporationName::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b5d0: ret
    */
    xp2::unimplemented(0x231b5d0);
}

} // namespace xp2::GameCore::Definition
