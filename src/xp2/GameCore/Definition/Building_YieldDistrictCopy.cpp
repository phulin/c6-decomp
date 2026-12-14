#include "xp2/GameCore/Definition/Building_YieldDistrictCopy.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21ee8f0
void Building_YieldDistrictCopy::SetBuildingType(const char * buildingType) {
    /* XP2 assembly
    0x21ee8f0: add    rdi,0x18
    0x21ee8f4: test   rsi,rsi
    0x21ee8f7: je     21ee8fe
    0x21ee8f9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ee8fe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21ee8f0);
}

// XP2 pending 0x21ee910
void Building_YieldDistrictCopy::SetNewYieldType(const char * newYieldType) {
    /* XP2 assembly
    0x21ee910: add    rdi,0x20
    0x21ee914: test   rsi,rsi
    0x21ee917: je     21ee91e
    0x21ee919: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ee91e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21ee910);
}

// XP2 pending 0x21ee930
void Building_YieldDistrictCopy::SetOldYieldType(const char * oldYieldType) {
    /* XP2 assembly
    0x21ee930: add    rdi,0x28
    0x21ee934: test   rsi,rsi
    0x21ee937: je     21ee93e
    0x21ee939: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ee93e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21ee930);
}

// XP2 pending 0x2227fa0
Building_YieldDistrictCopy::Building_YieldDistrictCopy() {
    /* XP2 assembly
    0x2227fa0: push   r15
    0x2227fa2: push   r14
    0x2227fa4: push   r12
    0x2227fa6: push   rbx
    0x2227fa7: push   rax
    0x2227fa8: mov    rbx,rdi
    0x2227fab: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2227fb0: mov    rax,QWORD PTR [rip+0x18e4cc1]        # 3b0cc78 <vtable for GameCore::Definition::Building_YieldDistrictCopy+0xe8e10>
    0x2227fb7: add    rax,0x10
    0x2227fbb: mov    QWORD PTR [rbx],rax
    0x2227fbe: lea    r14,[rbx+0x18]
    0x2227fc2: mov    rdi,r14
    0x2227fc5: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2227fca: lea    r12,[rbx+0x20]
    0x2227fce: mov    rdi,r12
    0x2227fd1: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2227fd6: lea    rdi,[rbx+0x28]
    0x2227fda: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2227fdf: add    rsp,0x8
    0x2227fe3: pop    rbx
    0x2227fe4: pop    r12
    0x2227fe6: pop    r14
    0x2227fe8: pop    r15
    0x2227fea: ret
    0x2227feb: mov    r15,rax
    0x2227fee: mov    rdi,r12
    0x2227ff1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2227ff6: jmp    2227ffb
    0x2227ff8: mov    r15,rax
    0x2227ffb: mov    rdi,r14
    0x2227ffe: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2228003: jmp    2228008
    0x2228005: mov    r15,rax
    0x2228008: mov    rdi,rbx
    0x222800b: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2228010: mov    rdi,r15
    0x2228013: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2227fa0);
}

// XP2 pending 0x2228020
void Building_YieldDistrictCopy::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2228020: mov    DWORD PTR [rdi+0x10],esi
    0x2228023: ret
    */
    xp2::unimplemented(0x2228020);
}

// XP2 pending 0x22797c0
// XP2 pending 0x2279800
Building_YieldDistrictCopy::~Building_YieldDistrictCopy() {
    /* XP2 assembly
    0x22797c0: push   rbx
    0x22797c1: mov    rbx,rdi
    0x22797c4: mov    rax,QWORD PTR [rip+0x18934ad]        # 3b0cc78 <vtable for GameCore::Definition::Building_YieldDistrictCopy+0xe8e10>
    0x22797cb: add    rax,0x10
    0x22797cf: mov    QWORD PTR [rbx],rax
    0x22797d2: lea    rdi,[rbx+0x28]
    0x22797d6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22797db: lea    rdi,[rbx+0x20]
    0x22797df: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22797e4: lea    rdi,[rbx+0x18]
    0x22797e8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22797ed: mov    rdi,rbx
    0x22797f0: pop    rbx
    0x22797f1: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2279800: push   rbx
    0x2279801: mov    rbx,rdi
    0x2279804: call   1ebda50 <GameCore::Definition::Building_YieldDistrictCopy::~Building_YieldDistrictCopy()@plt>
    0x2279809: mov    rdi,rbx
    0x227980c: pop    rbx
    0x227980d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x22797c0);
}

// XP2 pending 0x2286db0
int32_t Building_YieldDistrictCopy::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2286db0: mov    eax,DWORD PTR [rdi+0x10]
    0x2286db3: ret
    */
    xp2::unimplemented(0x2286db0);
}

// XP2 pending 0x2287cc0
void Building_YieldDistrictCopy::SetBuildingReference(const GameCore::Definition::Building * buildingReference) {
    /* XP2 assembly
    0x2287cc0: mov    QWORD PTR [rdi+0x30],rsi
    0x2287cc4: ret
    */
    xp2::unimplemented(0x2287cc0);
}

// XP2 pending 0x2287cf0
void Building_YieldDistrictCopy::SetNewYieldTypeReference(const GameCore::Definition::Yield * newYieldTypeReference) {
    /* XP2 assembly
    0x2287cf0: mov    QWORD PTR [rdi+0x38],rsi
    0x2287cf4: ret
    */
    xp2::unimplemented(0x2287cf0);
}

// XP2 pending 0x2287d20
void Building_YieldDistrictCopy::SetOldYieldTypeReference(const GameCore::Definition::Yield * oldYieldTypeReference) {
    /* XP2 assembly
    0x2287d20: mov    QWORD PTR [rdi+0x40],rsi
    0x2287d24: ret
    */
    xp2::unimplemented(0x2287d20);
}

// XP2 pending 0x22b3720
void Building_YieldDistrictCopy::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22b3720: mov    DWORD PTR [rdi+0x14],esi
    0x22b3723: ret
    */
    xp2::unimplemented(0x22b3720);
}

// XP2 pending 0x231b0e0
void Building_YieldDistrictCopy::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b0e0: ret
    */
    xp2::unimplemented(0x231b0e0);
}

} // namespace xp2::GameCore::Definition
