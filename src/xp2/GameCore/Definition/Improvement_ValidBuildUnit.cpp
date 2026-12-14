#include "xp2/GameCore/Definition/Improvement_ValidBuildUnit.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2200780
void Improvement_ValidBuildUnit::SetImprovementType(const char * improvementType) {
    /* XP2 assembly
    0x2200780: add    rdi,0x18
    0x2200784: test   rsi,rsi
    0x2200787: je     220078e
    0x2200789: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220078e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2200780);
}

// XP2 pending 0x22007a0
void Improvement_ValidBuildUnit::SetUnitType(const char * unitType) {
    /* XP2 assembly
    0x22007a0: add    rdi,0x20
    0x22007a4: test   rsi,rsi
    0x22007a7: je     22007ae
    0x22007a9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22007ae: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x22007a0);
}

// XP2 pending 0x223c950
Improvement_ValidBuildUnit::Improvement_ValidBuildUnit() {
    /* XP2 assembly
    0x223c950: push   r15
    0x223c952: push   r14
    0x223c954: push   rbx
    0x223c955: mov    rbx,rdi
    0x223c958: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223c95d: mov    rax,QWORD PTR [rip+0x18cf7ec]        # 3b0c150 <vtable for GameCore::Definition::Improvement_ValidBuildUnit+0xe6568>
    0x223c964: add    rax,0x10
    0x223c968: mov    QWORD PTR [rbx],rax
    0x223c96b: lea    r14,[rbx+0x18]
    0x223c96f: mov    rdi,r14
    0x223c972: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223c977: lea    rdi,[rbx+0x20]
    0x223c97b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223c980: pop    rbx
    0x223c981: pop    r14
    0x223c983: pop    r15
    0x223c985: ret
    0x223c986: mov    r15,rax
    0x223c989: mov    rdi,r14
    0x223c98c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223c991: jmp    223c996
    0x223c993: mov    r15,rax
    0x223c996: mov    rdi,rbx
    0x223c999: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223c99e: mov    rdi,r15
    0x223c9a1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x223c950);
}

// XP2 pending 0x223c9b0
void Improvement_ValidBuildUnit::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x223c9b0: mov    DWORD PTR [rdi+0x10],esi
    0x223c9b3: ret
    */
    xp2::unimplemented(0x223c9b0);
}

// XP2 pending 0x223c9c0
void Improvement_ValidBuildUnit::SetIsConsumesCharge(bool consumesCharge) {
    /* XP2 assembly
    0x223c9c0: mov    al,BYTE PTR [rdi+0x28]
    0x223c9c3: and    al,0xfe
    0x223c9c5: or     al,sil
    0x223c9c8: mov    BYTE PTR [rdi+0x28],al
    0x223c9cb: ret
    */
    xp2::unimplemented(0x223c9c0);
}

// XP2 pending 0x223c9d0
void Improvement_ValidBuildUnit::SetIsValidRepairOnly(bool validRepairOnly) {
    /* XP2 assembly
    0x223c9d0: mov    al,BYTE PTR [rdi+0x28]
    0x223c9d3: add    sil,sil
    0x223c9d6: and    al,0xfd
    0x223c9d8: or     al,sil
    0x223c9db: mov    BYTE PTR [rdi+0x28],al
    0x223c9de: ret
    */
    xp2::unimplemented(0x223c9d0);
}

// XP2 pending 0x227d870
// XP2 pending 0x227d8a0
Improvement_ValidBuildUnit::~Improvement_ValidBuildUnit() {
    /* XP2 assembly
    0x227d870: push   rbx
    0x227d871: mov    rbx,rdi
    0x227d874: mov    rax,QWORD PTR [rip+0x188e8d5]        # 3b0c150 <vtable for GameCore::Definition::Improvement_ValidBuildUnit+0xe6568>
    0x227d87b: add    rax,0x10
    0x227d87f: mov    QWORD PTR [rbx],rax
    0x227d882: lea    rdi,[rbx+0x20]
    0x227d886: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d88b: lea    rdi,[rbx+0x18]
    0x227d88f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d894: mov    rdi,rbx
    0x227d897: pop    rbx
    0x227d898: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227d8a0: push   rbx
    0x227d8a1: mov    rbx,rdi
    0x227d8a4: call   1f5a680 <GameCore::Definition::Improvement_ValidBuildUnit::~Improvement_ValidBuildUnit()@plt>
    0x227d8a9: mov    rdi,rbx
    0x227d8ac: pop    rbx
    0x227d8ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227d870);
}

// XP2 pending 0x2297f70
int32_t Improvement_ValidBuildUnit::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2297f70: mov    eax,DWORD PTR [rdi+0x10]
    0x2297f73: ret
    */
    xp2::unimplemented(0x2297f70);
}

// XP2 pending 0x2298d80
void Improvement_ValidBuildUnit::SetUnitReference(const GameCore::Definition::Unit * unitReference) {
    /* XP2 assembly
    0x2298d80: mov    QWORD PTR [rdi+0x30],rsi
    0x2298d84: ret
    */
    xp2::unimplemented(0x2298d80);
}

// XP2 pending 0x22dfff0
void Improvement_ValidBuildUnit::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22dfff0: mov    DWORD PTR [rdi+0x14],esi
    0x22dfff3: ret
    */
    xp2::unimplemented(0x22dfff0);
}

// XP2 pending 0x231cb50
void Improvement_ValidBuildUnit::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231cb50: ret
    */
    xp2::unimplemented(0x231cb50);
}

} // namespace xp2::GameCore::Definition
