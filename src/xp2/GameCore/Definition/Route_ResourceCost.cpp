#include "xp2/GameCore/Definition/Route_ResourceCost.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2216ae0
void Route_ResourceCost::SetResourceType(const char * resourceType) {
    /* XP2 assembly
    0x2216ae0: add    rdi,0x20
    0x2216ae4: test   rsi,rsi
    0x2216ae7: je     2216aee
    0x2216ae9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2216aee: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2216ae0);
}

// XP2 pending 0x2216b00
void Route_ResourceCost::SetRouteType(const char * routeType) {
    /* XP2 assembly
    0x2216b00: add    rdi,0x28
    0x2216b04: test   rsi,rsi
    0x2216b07: je     2216b0e
    0x2216b09: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2216b0e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2216b00);
}

// XP2 pending 0x226d440
Route_ResourceCost::Route_ResourceCost() {
    /* XP2 assembly
    0x226d440: push   r15
    0x226d442: push   r14
    0x226d444: push   rbx
    0x226d445: mov    rbx,rdi
    0x226d448: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226d44d: mov    rax,QWORD PTR [rip+0x1899d2c]        # 3b07180 <vtable for GameCore::Definition::Route_ResourceCost+0xdfd98>
    0x226d454: add    rax,0x10
    0x226d458: mov    QWORD PTR [rbx],rax
    0x226d45b: lea    r14,[rbx+0x20]
    0x226d45f: mov    rdi,r14
    0x226d462: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226d467: lea    rdi,[rbx+0x28]
    0x226d46b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226d470: pop    rbx
    0x226d471: pop    r14
    0x226d473: pop    r15
    0x226d475: ret
    0x226d476: mov    r15,rax
    0x226d479: mov    rdi,r14
    0x226d47c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226d481: jmp    226d486
    0x226d483: mov    r15,rax
    0x226d486: mov    rdi,rbx
    0x226d489: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226d48e: mov    rdi,r15
    0x226d491: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x226d440);
}

// XP2 pending 0x226d4a0
void Route_ResourceCost::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x226d4a0: mov    DWORD PTR [rdi+0x10],esi
    0x226d4a3: ret
    */
    xp2::unimplemented(0x226d4a0);
}

// XP2 pending 0x226d4b0
void Route_ResourceCost::SetBuildWithUnitCost(int32_t buildWithUnitCost) {
    /* XP2 assembly
    0x226d4b0: mov    DWORD PTR [rdi+0x18],esi
    0x226d4b3: ret
    */
    xp2::unimplemented(0x226d4b0);
}

// XP2 pending 0x2280080
// XP2 pending 0x22800b0
Route_ResourceCost::~Route_ResourceCost() {
    /* XP2 assembly
    0x2280080: push   rbx
    0x2280081: mov    rbx,rdi
    0x2280084: mov    rax,QWORD PTR [rip+0x18870f5]        # 3b07180 <vtable for GameCore::Definition::Route_ResourceCost+0xdfd98>
    0x228008b: add    rax,0x10
    0x228008f: mov    QWORD PTR [rbx],rax
    0x2280092: lea    rdi,[rbx+0x28]
    0x2280096: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228009b: lea    rdi,[rbx+0x20]
    0x228009f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22800a4: mov    rdi,rbx
    0x22800a7: pop    rbx
    0x22800a8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x22800b0: push   rbx
    0x22800b1: mov    rbx,rdi
    0x22800b4: call   1f55cf0 <GameCore::Definition::Route_ResourceCost::~Route_ResourceCost()@plt>
    0x22800b9: mov    rdi,rbx
    0x22800bc: pop    rbx
    0x22800bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2280080);
}

// XP2 pending 0x2301280
void Route_ResourceCost::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x2301280: mov    DWORD PTR [rdi+0x14],esi
    0x2301283: ret
    */
    xp2::unimplemented(0x2301280);
}

// XP2 pending 0x231e100
void Route_ResourceCost::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231e100: ret
    */
    xp2::unimplemented(0x231e100);
}

// XP2 pending 0x23209b0
int32_t Route_ResourceCost::GetDatabaseRowId() const {
    /* XP2 assembly
    0x23209b0: mov    eax,DWORD PTR [rdi+0x10]
    0x23209b3: ret
    */
    xp2::unimplemented(0x23209b0);
}

// XP2 pending 0x23209d0
void Route_ResourceCost::SetResourceReference(const GameCore::Definition::Resource * resourceReference) {
    /* XP2 assembly
    0x23209d0: mov    QWORD PTR [rdi+0x30],rsi
    0x23209d4: ret
    */
    xp2::unimplemented(0x23209d0);
}

// XP2 pending 0x2320a50
void Route_ResourceCost::SetRouteReference(const GameCore::Definition::Route * routeReference) {
    /* XP2 assembly
    0x2320a50: mov    QWORD PTR [rdi+0x38],rsi
    0x2320a54: ret
    */
    xp2::unimplemented(0x2320a50);
}

} // namespace xp2::GameCore::Definition
