#include "xp2/GameCore/Definition/District_BuildChargeProduction.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f5570
void District_BuildChargeProduction::SetDistrictType(const char * districtType) {
    /* XP2 assembly
    0x21f5570: add    rdi,0x20
    0x21f5574: test   rsi,rsi
    0x21f5577: je     21f557e
    0x21f5579: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f557e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f5570);
}

// XP2 pending 0x21f5590
void District_BuildChargeProduction::SetUnitType(const char * unitType) {
    /* XP2 assembly
    0x21f5590: add    rdi,0x28
    0x21f5594: test   rsi,rsi
    0x21f5597: je     21f559e
    0x21f5599: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f559e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f5590);
}

// XP2 pending 0x2230390
District_BuildChargeProduction::District_BuildChargeProduction() {
    /* XP2 assembly
    0x2230390: push   r15
    0x2230392: push   r14
    0x2230394: push   rbx
    0x2230395: mov    rbx,rdi
    0x2230398: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223039d: mov    rax,QWORD PTR [rip+0x18e249c]        # 3b12840 <vtable for GameCore::Definition::District_BuildChargeProduction+0xedf58>
    0x22303a4: add    rax,0x10
    0x22303a8: mov    QWORD PTR [rbx],rax
    0x22303ab: lea    r14,[rbx+0x20]
    0x22303af: mov    rdi,r14
    0x22303b2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22303b7: lea    rdi,[rbx+0x28]
    0x22303bb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22303c0: pop    rbx
    0x22303c1: pop    r14
    0x22303c3: pop    r15
    0x22303c5: ret
    0x22303c6: mov    r15,rax
    0x22303c9: mov    rdi,r14
    0x22303cc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22303d1: jmp    22303d6
    0x22303d3: mov    r15,rax
    0x22303d6: mov    rdi,rbx
    0x22303d9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22303de: mov    rdi,r15
    0x22303e1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2230390);
}

// XP2 pending 0x22303f0
void District_BuildChargeProduction::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x22303f0: mov    DWORD PTR [rdi+0x10],esi
    0x22303f3: ret
    */
    xp2::unimplemented(0x22303f0);
}

// XP2 pending 0x2230400
void District_BuildChargeProduction::SetPercentProductionPerCharge(int32_t percentProductionPerCharge) {
    /* XP2 assembly
    0x2230400: mov    DWORD PTR [rdi+0x18],esi
    0x2230403: ret
    */
    xp2::unimplemented(0x2230400);
}

// XP2 pending 0x227b140
// XP2 pending 0x227b170
District_BuildChargeProduction::~District_BuildChargeProduction() {
    /* XP2 assembly
    0x227b140: push   rbx
    0x227b141: mov    rbx,rdi
    0x227b144: mov    rax,QWORD PTR [rip+0x18976f5]        # 3b12840 <vtable for GameCore::Definition::District_BuildChargeProduction+0xedf58>
    0x227b14b: add    rax,0x10
    0x227b14f: mov    QWORD PTR [rbx],rax
    0x227b152: lea    rdi,[rbx+0x28]
    0x227b156: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b15b: lea    rdi,[rbx+0x20]
    0x227b15f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b164: mov    rdi,rbx
    0x227b167: pop    rbx
    0x227b168: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227b170: push   rbx
    0x227b171: mov    rbx,rdi
    0x227b174: call   1f9cd40 <GameCore::Definition::District_BuildChargeProduction::~District_BuildChargeProduction()@plt>
    0x227b179: mov    rdi,rbx
    0x227b17c: pop    rbx
    0x227b17d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227b140);
}

// XP2 pending 0x22c3650
void District_BuildChargeProduction::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22c3650: mov    DWORD PTR [rdi+0x14],esi
    0x22c3653: ret
    */
    xp2::unimplemented(0x22c3650);
}

// XP2 pending 0x231ba90
void District_BuildChargeProduction::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231ba90: ret
    */
    xp2::unimplemented(0x231ba90);
}

} // namespace xp2::GameCore::Definition
