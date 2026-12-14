#include "xp2/GameCore/Definition/Feature_UnitMovement.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f9570
void Feature_UnitMovement::SetFeatureType(const char * featureType) {
    /* XP2 assembly
    0x21f9570: push   r14
    0x21f9572: push   rbx
    0x21f9573: push   rax
    0x21f9574: mov    rbx,rsi
    0x21f9577: mov    r14,rdi
    0x21f957a: lea    rdi,[r14+0x20]
    0x21f957e: test   rbx,rbx
    0x21f9581: je     21f9595
    0x21f9583: mov    rsi,rbx
    0x21f9586: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f958b: mov    rdi,rbx
    0x21f958e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f9593: jmp    21f959c
    0x21f9595: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f959a: xor    eax,eax
    0x21f959c: mov    DWORD PTR [r14+0x18],eax
    0x21f95a0: add    rsp,0x8
    0x21f95a4: pop    rbx
    0x21f95a5: pop    r14
    0x21f95a7: ret
    */
    xp2::unimplemented(0x21f9570);
}

// XP2 pending 0x2234dc0
Feature_UnitMovement::Feature_UnitMovement() {
    /* XP2 assembly
    0x2234dc0: push   r14
    0x2234dc2: push   rbx
    0x2234dc3: push   rax
    0x2234dc4: mov    rbx,rdi
    0x2234dc7: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2234dcc: mov    rax,QWORD PTR [rip+0x18e2ca5]        # 3b17a78 <vtable for GameCore::Definition::Feature_UnitMovement+0xf2b50>
    0x2234dd3: add    rax,0x10
    0x2234dd7: mov    QWORD PTR [rbx],rax
    0x2234dda: lea    rdi,[rbx+0x20]
    0x2234dde: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2234de3: add    rsp,0x8
    0x2234de7: pop    rbx
    0x2234de8: pop    r14
    0x2234dea: ret
    0x2234deb: mov    r14,rax
    0x2234dee: mov    rdi,rbx
    0x2234df1: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2234df6: mov    rdi,r14
    0x2234df9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2234dc0);
}

// XP2 pending 0x2234e00
void Feature_UnitMovement::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2234e00: mov    DWORD PTR [rdi+0x10],esi
    0x2234e03: ret
    */
    xp2::unimplemented(0x2234e00);
}

// XP2 pending 0x2234e10
void Feature_UnitMovement::SetIsAllowDestination(bool allowDestination) {
    /* XP2 assembly
    0x2234e10: mov    al,BYTE PTR [rdi+0x28]
    0x2234e13: and    al,0xfe
    0x2234e15: or     al,sil
    0x2234e18: mov    BYTE PTR [rdi+0x28],al
    0x2234e1b: ret
    */
    xp2::unimplemented(0x2234e10);
}

// XP2 pending 0x2234e20
void Feature_UnitMovement::SetIsAllowPassthrough(bool allowPassthrough) {
    /* XP2 assembly
    0x2234e20: mov    al,BYTE PTR [rdi+0x28]
    0x2234e23: add    sil,sil
    0x2234e26: and    al,0xfd
    0x2234e28: or     al,sil
    0x2234e2b: mov    BYTE PTR [rdi+0x28],al
    0x2234e2e: ret
    */
    xp2::unimplemented(0x2234e20);
}

// XP2 pending 0x227bfa0
// XP2 pending 0x227bfd0
Feature_UnitMovement::~Feature_UnitMovement() {
    /* XP2 assembly
    0x227bfa0: push   rbx
    0x227bfa1: mov    rbx,rdi
    0x227bfa4: mov    rax,QWORD PTR [rip+0x189bacd]        # 3b17a78 <vtable for GameCore::Definition::Feature_UnitMovement+0xf2b50>
    0x227bfab: add    rax,0x10
    0x227bfaf: mov    QWORD PTR [rbx],rax
    0x227bfb2: lea    rdi,[rbx+0x20]
    0x227bfb6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227bfbb: mov    rdi,rbx
    0x227bfbe: pop    rbx
    0x227bfbf: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227bfd0: push   rbx
    0x227bfd1: mov    rbx,rdi
    0x227bfd4: call   1e90220 <GameCore::Definition::Feature_UnitMovement::~Feature_UnitMovement()@plt>
    0x227bfd9: mov    rdi,rbx
    0x227bfdc: pop    rbx
    0x227bfdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227bfa0);
}

// XP2 pending 0x22932a0
int32_t Feature_UnitMovement::GetDatabaseRowId() const {
    /* XP2 assembly
    0x22932a0: mov    eax,DWORD PTR [rdi+0x10]
    0x22932a3: ret
    */
    xp2::unimplemented(0x22932a0);
}

// XP2 pending 0x22cc240
void Feature_UnitMovement::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22cc240: mov    DWORD PTR [rdi+0x14],esi
    0x22cc243: ret
    */
    xp2::unimplemented(0x22cc240);
}

// XP2 pending 0x22cc770
uint32_t Feature_UnitMovement::GetTypeHash() const {
    /* XP2 assembly
    0x22cc770: mov    eax,DWORD PTR [rdi+0x18]
    0x22cc773: ret
    */
    xp2::unimplemented(0x22cc770);
}

// XP2 pending 0x231bfd0
void Feature_UnitMovement::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231bfd0: push   r14
    0x231bfd2: push   rbx
    0x231bfd3: push   rax
    0x231bfd4: mov    r14,rsi
    0x231bfd7: mov    rbx,rdi
    0x231bfda: call   1ef7fb0 <GameCore::Definition::Feature_UnitMovement::GetTypeName() const@plt>
    0x231bfdf: mov    rdi,rbx
    0x231bfe2: mov    rsi,r14
    0x231bfe5: mov    rdx,rax
    0x231bfe8: add    rsp,0x8
    0x231bfec: pop    rbx
    0x231bfed: pop    r14
    0x231bfef: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231bfd0);
}

// XP2 pending 0x231c000
const char * Feature_UnitMovement::GetTypeName() const {
    /* XP2 assembly
    0x231c000: add    rdi,0x20
    0x231c004: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231c000);
}

} // namespace xp2::GameCore::Definition
