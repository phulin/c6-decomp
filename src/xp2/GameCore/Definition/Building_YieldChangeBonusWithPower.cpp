#include "xp2/GameCore/Definition/Building_YieldChangeBonusWithPower.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21ee7a0
void Building_YieldChangeBonusWithPower::SetBuildingType(const char * buildingType) {
    /* XP2 assembly
    0x21ee7a0: push   r14
    0x21ee7a2: push   rbx
    0x21ee7a3: push   rax
    0x21ee7a4: mov    rbx,rsi
    0x21ee7a7: mov    r14,rdi
    0x21ee7aa: lea    rdi,[r14+0x20]
    0x21ee7ae: test   rbx,rbx
    0x21ee7b1: je     21ee7c5
    0x21ee7b3: mov    rsi,rbx
    0x21ee7b6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ee7bb: mov    rdi,rbx
    0x21ee7be: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ee7c3: jmp    21ee7cc
    0x21ee7c5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21ee7ca: xor    eax,eax
    0x21ee7cc: mov    DWORD PTR [r14+0x18],eax
    0x21ee7d0: add    rsp,0x8
    0x21ee7d4: pop    rbx
    0x21ee7d5: pop    r14
    0x21ee7d7: ret
    */
    xp2::unimplemented(0x21ee7a0);
}

// XP2 pending 0x21ee7e0
void Building_YieldChangeBonusWithPower::SetYieldType(const char * yieldType) {
    /* XP2 assembly
    0x21ee7e0: add    rdi,0x28
    0x21ee7e4: test   rsi,rsi
    0x21ee7e7: je     21ee7ee
    0x21ee7e9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ee7ee: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21ee7e0);
}

// XP2 pending 0x2227e20
Building_YieldChangeBonusWithPower::Building_YieldChangeBonusWithPower() {
    /* XP2 assembly
    0x2227e20: push   r15
    0x2227e22: push   r14
    0x2227e24: push   rbx
    0x2227e25: mov    rbx,rdi
    0x2227e28: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2227e2d: mov    rax,QWORD PTR [rip+0x18e5834]        # 3b0d668 <vtable for GameCore::Definition::Building_YieldChangeBonusWithPower+0xe9840>
    0x2227e34: add    rax,0x10
    0x2227e38: mov    QWORD PTR [rbx],rax
    0x2227e3b: lea    r14,[rbx+0x20]
    0x2227e3f: mov    rdi,r14
    0x2227e42: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2227e47: lea    rdi,[rbx+0x28]
    0x2227e4b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2227e50: pop    rbx
    0x2227e51: pop    r14
    0x2227e53: pop    r15
    0x2227e55: ret
    0x2227e56: mov    r15,rax
    0x2227e59: mov    rdi,r14
    0x2227e5c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2227e61: jmp    2227e66
    0x2227e63: mov    r15,rax
    0x2227e66: mov    rdi,rbx
    0x2227e69: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2227e6e: mov    rdi,r15
    0x2227e71: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2227e20);
}

// XP2 pending 0x2227e80
void Building_YieldChangeBonusWithPower::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2227e80: mov    DWORD PTR [rdi+0x10],esi
    0x2227e83: ret
    */
    xp2::unimplemented(0x2227e80);
}

// XP2 pending 0x2227e90
void Building_YieldChangeBonusWithPower::SetYieldChange(int32_t yieldChange) {
    /* XP2 assembly
    0x2227e90: mov    DWORD PTR [rdi+0x1c],esi
    0x2227e93: ret
    */
    xp2::unimplemented(0x2227e90);
}

// XP2 pending 0x2279770
// XP2 pending 0x22797a0
Building_YieldChangeBonusWithPower::~Building_YieldChangeBonusWithPower() {
    /* XP2 assembly
    0x2279770: push   rbx
    0x2279771: mov    rbx,rdi
    0x2279774: mov    rax,QWORD PTR [rip+0x1893eed]        # 3b0d668 <vtable for GameCore::Definition::Building_YieldChangeBonusWithPower+0xe9840>
    0x227977b: add    rax,0x10
    0x227977f: mov    QWORD PTR [rbx],rax
    0x2279782: lea    rdi,[rbx+0x28]
    0x2279786: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227978b: lea    rdi,[rbx+0x20]
    0x227978f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279794: mov    rdi,rbx
    0x2279797: pop    rbx
    0x2279798: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x22797a0: push   rbx
    0x22797a1: mov    rbx,rdi
    0x22797a4: call   1ef7900 <GameCore::Definition::Building_YieldChangeBonusWithPower::~Building_YieldChangeBonusWithPower()@plt>
    0x22797a9: mov    rdi,rbx
    0x22797ac: pop    rbx
    0x22797ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2279770);
}

// XP2 pending 0x2287c50
int32_t Building_YieldChangeBonusWithPower::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2287c50: mov    eax,DWORD PTR [rdi+0x10]
    0x2287c53: ret
    */
    xp2::unimplemented(0x2287c50);
}

// XP2 pending 0x2287c70
void Building_YieldChangeBonusWithPower::SetYieldReference(const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x2287c70: mov    QWORD PTR [rdi+0x30],rsi
    0x2287c74: ret
    */
    xp2::unimplemented(0x2287c70);
}

// XP2 pending 0x22b3420
void Building_YieldChangeBonusWithPower::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22b3420: mov    DWORD PTR [rdi+0x14],esi
    0x22b3423: ret
    */
    xp2::unimplemented(0x22b3420);
}

// XP2 pending 0x231b0d0
void Building_YieldChangeBonusWithPower::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b0d0: ret
    */
    xp2::unimplemented(0x231b0d0);
}

} // namespace xp2::GameCore::Definition
