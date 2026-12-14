#include "xp2/GameCore/Definition/CivilizationCitizenName.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21efc90
void CivilizationCitizenName::SetCitizenName(const char * citizenName) {
    /* XP2 assembly
    0x21efc90: add    rdi,0x18
    0x21efc94: test   rsi,rsi
    0x21efc97: je     21efc9e
    0x21efc99: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21efc9e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21efc90);
}

// XP2 pending 0x21efcb0
void CivilizationCitizenName::SetCivilizationType(const char * civilizationType) {
    /* XP2 assembly
    0x21efcb0: add    rdi,0x20
    0x21efcb4: test   rsi,rsi
    0x21efcb7: je     21efcbe
    0x21efcb9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21efcbe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21efcb0);
}

// XP2 pending 0x222a420
CivilizationCitizenName::CivilizationCitizenName() {
    /* XP2 assembly
    0x222a420: push   r15
    0x222a422: push   r14
    0x222a424: push   rbx
    0x222a425: mov    rbx,rdi
    0x222a428: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222a42d: mov    rax,QWORD PTR [rip+0x18ef5c4]        # 3b199f8 <vtable for GameCore::Definition::CivilizationCitizenName+0xf5910>
    0x222a434: add    rax,0x10
    0x222a438: mov    QWORD PTR [rbx],rax
    0x222a43b: lea    r14,[rbx+0x18]
    0x222a43f: mov    rdi,r14
    0x222a442: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222a447: lea    rdi,[rbx+0x20]
    0x222a44b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222a450: pop    rbx
    0x222a451: pop    r14
    0x222a453: pop    r15
    0x222a455: ret
    0x222a456: mov    r15,rax
    0x222a459: mov    rdi,r14
    0x222a45c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222a461: jmp    222a466
    0x222a463: mov    r15,rax
    0x222a466: mov    rdi,rbx
    0x222a469: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222a46e: mov    rdi,r15
    0x222a471: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x222a420);
}

// XP2 pending 0x222a480
void CivilizationCitizenName::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x222a480: mov    DWORD PTR [rdi+0x10],esi
    0x222a483: ret
    */
    xp2::unimplemented(0x222a480);
}

// XP2 pending 0x222a490
void CivilizationCitizenName::SetIsFemale(bool female) {
    /* XP2 assembly
    0x222a490: mov    al,BYTE PTR [rdi+0x28]
    0x222a493: and    al,0xfe
    0x222a495: or     al,sil
    0x222a498: mov    BYTE PTR [rdi+0x28],al
    0x222a49b: ret
    */
    xp2::unimplemented(0x222a490);
}

// XP2 pending 0x222a4a0
void CivilizationCitizenName::SetIsModern(bool modern) {
    /* XP2 assembly
    0x222a4a0: mov    al,BYTE PTR [rdi+0x28]
    0x222a4a3: add    sil,sil
    0x222a4a6: and    al,0xfd
    0x222a4a8: or     al,sil
    0x222a4ab: mov    BYTE PTR [rdi+0x28],al
    0x222a4ae: ret
    */
    xp2::unimplemented(0x222a4a0);
}

// XP2 pending 0x2279fb0
// XP2 pending 0x2279fe0
CivilizationCitizenName::~CivilizationCitizenName() {
    /* XP2 assembly
    0x2279fb0: push   rbx
    0x2279fb1: mov    rbx,rdi
    0x2279fb4: mov    rax,QWORD PTR [rip+0x189fa3d]        # 3b199f8 <vtable for GameCore::Definition::CivilizationCitizenName+0xf5910>
    0x2279fbb: add    rax,0x10
    0x2279fbf: mov    QWORD PTR [rbx],rax
    0x2279fc2: lea    rdi,[rbx+0x20]
    0x2279fc6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279fcb: lea    rdi,[rbx+0x18]
    0x2279fcf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279fd4: mov    rdi,rbx
    0x2279fd7: pop    rbx
    0x2279fd8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2279fe0: push   rbx
    0x2279fe1: mov    rbx,rdi
    0x2279fe4: call   1eab610 <GameCore::Definition::CivilizationCitizenName::~CivilizationCitizenName()@plt>
    0x2279fe9: mov    rdi,rbx
    0x2279fec: pop    rbx
    0x2279fed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2279fb0);
}

// XP2 pending 0x22897a0
int32_t CivilizationCitizenName::GetDatabaseRowId() const {
    /* XP2 assembly
    0x22897a0: mov    eax,DWORD PTR [rdi+0x10]
    0x22897a3: ret
    */
    xp2::unimplemented(0x22897a0);
}

// XP2 pending 0x22b7d00
void CivilizationCitizenName::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22b7d00: mov    DWORD PTR [rdi+0x14],esi
    0x22b7d03: ret
    */
    xp2::unimplemented(0x22b7d00);
}

// XP2 pending 0x231b390
void CivilizationCitizenName::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b390: ret
    */
    xp2::unimplemented(0x231b390);
}

} // namespace xp2::GameCore::Definition
