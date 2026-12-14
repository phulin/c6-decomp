#include "xp2/GameCore/Definition/Unit_BuildingPrereq.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x221e370
void Unit_BuildingPrereq::SetPrereqBuilding(const char * prereqBuilding) {
    /* XP2 assembly
    0x221e370: add    rdi,0x20
    0x221e374: test   rsi,rsi
    0x221e377: je     221e37e
    0x221e379: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221e37e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x221e370);
}

// XP2 pending 0x221e390
void Unit_BuildingPrereq::SetUnit(const char * unit) {
    /* XP2 assembly
    0x221e390: add    rdi,0x28
    0x221e394: test   rsi,rsi
    0x221e397: je     221e39e
    0x221e399: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221e39e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x221e390);
}

// XP2 pending 0x2276fb0
Unit_BuildingPrereq::Unit_BuildingPrereq() {
    /* XP2 assembly
    0x2276fb0: push   r15
    0x2276fb2: push   r14
    0x2276fb4: push   rbx
    0x2276fb5: mov    rbx,rdi
    0x2276fb8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2276fbd: mov    rax,QWORD PTR [rip+0x188fc74]        # 3b06c38 <vtable for GameCore::Definition::Unit_BuildingPrereq+0xdea90>
    0x2276fc4: add    rax,0x10
    0x2276fc8: mov    QWORD PTR [rbx],rax
    0x2276fcb: lea    r14,[rbx+0x20]
    0x2276fcf: mov    rdi,r14
    0x2276fd2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2276fd7: lea    rdi,[rbx+0x28]
    0x2276fdb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2276fe0: pop    rbx
    0x2276fe1: pop    r14
    0x2276fe3: pop    r15
    0x2276fe5: ret
    0x2276fe6: mov    r15,rax
    0x2276fe9: mov    rdi,r14
    0x2276fec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2276ff1: jmp    2276ff6
    0x2276ff3: mov    r15,rax
    0x2276ff6: mov    rdi,rbx
    0x2276ff9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2276ffe: mov    rdi,r15
    0x2277001: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2276fb0);
}

// XP2 pending 0x2277010
void Unit_BuildingPrereq::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2277010: mov    DWORD PTR [rdi+0x10],esi
    0x2277013: ret
    */
    xp2::unimplemented(0x2277010);
}

// XP2 pending 0x2277020
void Unit_BuildingPrereq::SetNumSupported(int32_t numSupported) {
    /* XP2 assembly
    0x2277020: mov    DWORD PTR [rdi+0x18],esi
    0x2277023: ret
    */
    xp2::unimplemented(0x2277020);
}

// XP2 pending 0x2281a90
// XP2 pending 0x2281ac0
Unit_BuildingPrereq::~Unit_BuildingPrereq() {
    /* XP2 assembly
    0x2281a90: push   rbx
    0x2281a91: mov    rbx,rdi
    0x2281a94: mov    rax,QWORD PTR [rip+0x188519d]        # 3b06c38 <vtable for GameCore::Definition::Unit_BuildingPrereq+0xdea90>
    0x2281a9b: add    rax,0x10
    0x2281a9f: mov    QWORD PTR [rbx],rax
    0x2281aa2: lea    rdi,[rbx+0x28]
    0x2281aa6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281aab: lea    rdi,[rbx+0x20]
    0x2281aaf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281ab4: mov    rdi,rbx
    0x2281ab7: pop    rbx
    0x2281ab8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2281ac0: push   rbx
    0x2281ac1: mov    rbx,rdi
    0x2281ac4: call   1fa2f40 <GameCore::Definition::Unit_BuildingPrereq::~Unit_BuildingPrereq()@plt>
    0x2281ac9: mov    rdi,rbx
    0x2281acc: pop    rbx
    0x2281acd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2281a90);
}

// XP2 pending 0x230fed0
void Unit_BuildingPrereq::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x230fed0: mov    DWORD PTR [rdi+0x14],esi
    0x230fed3: ret
    */
    xp2::unimplemented(0x230fed0);
}

// XP2 pending 0x231ecf0
void Unit_BuildingPrereq::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231ecf0: ret
    */
    xp2::unimplemented(0x231ecf0);
}

// XP2 pending 0x2325770
int32_t Unit_BuildingPrereq::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2325770: mov    eax,DWORD PTR [rdi+0x10]
    0x2325773: ret
    */
    xp2::unimplemented(0x2325770);
}

// XP2 pending 0x2325790
void Unit_BuildingPrereq::SetPrereqBuildingReference(const GameCore::Definition::Building * prereqBuildingReference) {
    /* XP2 assembly
    0x2325790: mov    QWORD PTR [rdi+0x30],rsi
    0x2325794: ret
    */
    xp2::unimplemented(0x2325790);
}

// XP2 pending 0x23257c0
void Unit_BuildingPrereq::SetUnitReference(const GameCore::Definition::Unit * unitReference) {
    /* XP2 assembly
    0x23257c0: mov    QWORD PTR [rdi+0x38],rsi
    0x23257c4: ret
    */
    xp2::unimplemented(0x23257c0);
}

} // namespace xp2::GameCore::Definition
