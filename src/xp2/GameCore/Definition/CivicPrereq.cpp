#include "xp2/GameCore/Definition/CivicPrereq.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2279c30
// XP2 pending 0x2279c60
CivicPrereq::~CivicPrereq() {
    /* XP2 assembly
    0x2279c30: push   rbx
    0x2279c31: mov    rbx,rdi
    0x2279c34: mov    rax,QWORD PTR [rip+0x18a06fd]        # 3b1a338 <vtable for GameCore::Definition::CivicPrereq+0xf6350>
    0x2279c3b: add    rax,0x10
    0x2279c3f: mov    QWORD PTR [rbx],rax
    0x2279c42: lea    rdi,[rbx+0x20]
    0x2279c46: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279c4b: lea    rdi,[rbx+0x18]
    0x2279c4f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279c54: mov    rdi,rbx
    0x2279c57: pop    rbx
    0x2279c58: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2279c60: push   rbx
    0x2279c61: mov    rbx,rdi
    0x2279c64: call   1fb08d0 <GameCore::Definition::CivicPrereq::~CivicPrereq()@plt>
    0x2279c69: mov    rdi,rbx
    0x2279c6c: pop    rbx
    0x2279c6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2279c30);
}

// XP2 pending 0x2288f60
int32_t CivicPrereq::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2288f60: mov    eax,DWORD PTR [rdi+0x10]
    0x2288f63: ret
    */
    xp2::unimplemented(0x2288f60);
}

// XP2 pending 0x2289630
void CivicPrereq::SetCivicReference(const GameCore::Definition::Civic * civicReference) {
    /* XP2 assembly
    0x2289630: mov    QWORD PTR [rdi+0x28],rsi
    0x2289634: ret
    */
    xp2::unimplemented(0x2289630);
}

// XP2 pending 0x2289660
void CivicPrereq::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x2289660: mov    QWORD PTR [rdi+0x30],rsi
    0x2289664: ret
    */
    xp2::unimplemented(0x2289660);
}

// XP2 pending 0x22b6ee0
void CivicPrereq::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22b6ee0: mov    DWORD PTR [rdi+0x14],esi
    0x22b6ee3: ret
    */
    xp2::unimplemented(0x22b6ee0);
}

// XP2 pending 0x231b310
void CivicPrereq::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b310: ret
    */
    xp2::unimplemented(0x231b310);
}

} // namespace xp2::GameCore::Definition
