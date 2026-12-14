#include "GameCore/Definition/named_mountain.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2203be0
void NamedMountain::SetName(const char * name) {
    /* XP2 assembly
    0x2203be0: add    rdi,0x20
    0x2203be4: test   rsi,rsi
    0x2203be7: je     2203bee
    0x2203be9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2203bee: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x2203be0);
}

// XP2 pending 0x2203c00
void NamedMountain::SetNamedMountainType(const char * namedMountainType) {
    /* XP2 assembly
    0x2203c00: push   r14
    0x2203c02: push   rbx
    0x2203c03: push   rax
    0x2203c04: mov    rbx,rsi
    0x2203c07: mov    r14,rdi
    0x2203c0a: lea    rdi,[r14+0x28]
    0x2203c0e: test   rbx,rbx
    0x2203c11: je     2203c25
    0x2203c13: mov    rsi,rbx
    0x2203c16: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2203c1b: mov    rdi,rbx
    0x2203c1e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2203c23: jmp    2203c2c
    0x2203c25: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2203c2a: xor    eax,eax
    0x2203c2c: mov    DWORD PTR [r14+0x18],eax
    0x2203c30: add    rsp,0x8
    0x2203c34: pop    rbx
    0x2203c35: pop    r14
    0x2203c37: ret
    */
    ::xp2::unimplemented(0x2203c00);
}

// XP2 pending 0x2240010
void NamedMountain::Construct() {
    /* XP2 assembly
    0x2240010: push   r15
    0x2240012: push   r14
    0x2240014: push   rbx
    0x2240015: mov    rbx,rdi
    0x2240018: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x224001d: mov    rax,QWORD PTR [rip+0x18d7fec]        # 3b18010 <vtable for GameCore::Definition::NamedMountain+0xf1ce8>
    0x2240024: add    rax,0x10
    0x2240028: mov    QWORD PTR [rbx],rax
    0x224002b: lea    r14,[rbx+0x20]
    0x224002f: mov    rdi,r14
    0x2240032: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2240037: lea    rdi,[rbx+0x28]
    0x224003b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2240040: add    rbx,0x30
    0x2240044: mov    rdi,rbx
    0x2240047: pop    rbx
    0x2240048: pop    r14
    0x224004a: pop    r15
    0x224004c: jmp    1e71a00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::DefinitionReferenceCollection()@plt>
    0x2240051: mov    r15,rax
    0x2240054: mov    rdi,r14
    0x2240057: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x224005c: jmp    2240061
    0x224005e: mov    r15,rax
    0x2240061: mov    rdi,rbx
    0x2240064: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2240069: mov    rdi,r15
    0x224006c: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2240010);
}

// XP2 pending 0x2240080
void NamedMountain::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2240080: mov    DWORD PTR [rdi+0x10],esi
    0x2240083: ret
    */
    ::xp2::unimplemented(0x2240080);
}

// XP2 pending 0x227e380
// XP2 pending 0x227e3c0
void NamedMountain::Destruct() {
    /* XP2 assembly
    0x227e380: push   rbx
    0x227e381: mov    rbx,rdi
    0x227e384: mov    rax,QWORD PTR [rip+0x1899c85]        # 3b18010 <vtable for GameCore::Definition::NamedMountain+0xf1ce8>
    0x227e38b: add    rax,0x10
    0x227e38f: mov    QWORD PTR [rbx],rax
    0x227e392: lea    rdi,[rbx+0x30]
    0x227e396: call   1eb4a40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::~DefinitionReferenceCollection()@plt>
    0x227e39b: lea    rdi,[rbx+0x28]
    0x227e39f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e3a4: lea    rdi,[rbx+0x20]
    0x227e3a8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e3ad: mov    rdi,rbx
    0x227e3b0: pop    rbx
    0x227e3b1: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227e3c0: push   rbx
    0x227e3c1: mov    rbx,rdi
    0x227e3c4: call   1e0c2c0 <GameCore::Definition::NamedMountain::~NamedMountain()@plt>
    0x227e3c9: mov    rdi,rbx
    0x227e3cc: pop    rbx
    0x227e3cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227e380);
}

// XP2 pending 0x229a140
int32_t NamedMountain::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229a140: mov    eax,DWORD PTR [rdi+0x10]
    0x229a143: ret
    */
    ::xp2::unimplemented(0x229a140);
}

// XP2 pending 0x229a160
void NamedMountain::SetMountainCivilizations(GameCore::Definition::CivilizationReferenceCollection && mountainCivilizations) {
    /* XP2 assembly
    0x229a160: add    rdi,0x30
    0x229a164: jmp    1ee3520 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>&&)@plt>
    */
    ::xp2::unimplemented(0x229a160);
}

// XP2 pending 0x22ea4b0
void NamedMountain::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22ea4b0: mov    DWORD PTR [rdi+0x14],esi
    0x22ea4b3: ret
    */
    ::xp2::unimplemented(0x22ea4b0);
}

// XP2 pending 0x231d190
void NamedMountain::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d190: push   r14
    0x231d192: push   rbx
    0x231d193: push   rax
    0x231d194: mov    r14,rsi
    0x231d197: mov    rbx,rdi
    0x231d19a: call   1e1f180 <GameCore::Definition::NamedMountain::GetTypeName() const@plt>
    0x231d19f: mov    rdi,rbx
    0x231d1a2: mov    rsi,r14
    0x231d1a5: mov    rdx,rax
    0x231d1a8: add    rsp,0x8
    0x231d1ac: pop    rbx
    0x231d1ad: pop    r14
    0x231d1af: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231d190);
}

// XP2 pending 0x231d1c0
const char * NamedMountain::GetTypeName() const {
    /* XP2 assembly
    0x231d1c0: add    rdi,0x28
    0x231d1c4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231d1c0);
}

} // namespace GameCore::Definition
