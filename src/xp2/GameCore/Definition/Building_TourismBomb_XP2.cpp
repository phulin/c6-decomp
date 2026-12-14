#include "xp2/GameCore/Definition/Building_TourismBomb_XP2.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21ee260
void Building_TourismBomb_XP2::SetBuildingType(const char * buildingType) {
    /* XP2 assembly
    0x21ee260: push   r14
    0x21ee262: push   rbx
    0x21ee263: push   rax
    0x21ee264: mov    rbx,rsi
    0x21ee267: mov    r14,rdi
    0x21ee26a: lea    rdi,[r14+0x20]
    0x21ee26e: test   rbx,rbx
    0x21ee271: je     21ee285
    0x21ee273: mov    rsi,rbx
    0x21ee276: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ee27b: mov    rdi,rbx
    0x21ee27e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ee283: jmp    21ee28c
    0x21ee285: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21ee28a: xor    eax,eax
    0x21ee28c: mov    DWORD PTR [r14+0x18],eax
    0x21ee290: add    rsp,0x8
    0x21ee294: pop    rbx
    0x21ee295: pop    r14
    0x21ee297: ret
    */
    xp2::unimplemented(0x21ee260);
}

// XP2 pending 0x2227820
Building_TourismBomb_XP2::Building_TourismBomb_XP2() {
    /* XP2 assembly
    0x2227820: push   r14
    0x2227822: push   rbx
    0x2227823: push   rax
    0x2227824: mov    rbx,rdi
    0x2227827: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222782c: mov    rax,QWORD PTR [rip+0x18e9a95]        # 3b112c8 <vtable for GameCore::Definition::Building_TourismBomb_XP2+0xed560>
    0x2227833: add    rax,0x10
    0x2227837: mov    QWORD PTR [rbx],rax
    0x222783a: lea    rdi,[rbx+0x20]
    0x222783e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2227843: add    rsp,0x8
    0x2227847: pop    rbx
    0x2227848: pop    r14
    0x222784a: ret
    0x222784b: mov    r14,rax
    0x222784e: mov    rdi,rbx
    0x2227851: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2227856: mov    rdi,r14
    0x2227859: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2227820);
}

// XP2 pending 0x2227860
void Building_TourismBomb_XP2::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2227860: mov    DWORD PTR [rdi+0x10],esi
    0x2227863: ret
    */
    xp2::unimplemented(0x2227860);
}

// XP2 pending 0x2227870
void Building_TourismBomb_XP2::SetTourismBombValue(int32_t tourismBombValue) {
    /* XP2 assembly
    0x2227870: mov    DWORD PTR [rdi+0x1c],esi
    0x2227873: ret
    */
    xp2::unimplemented(0x2227870);
}

// XP2 pending 0x2279680
// XP2 pending 0x22796b0
Building_TourismBomb_XP2::~Building_TourismBomb_XP2() {
    /* XP2 assembly
    0x2279680: push   rbx
    0x2279681: mov    rbx,rdi
    0x2279684: mov    rax,QWORD PTR [rip+0x1897c3d]        # 3b112c8 <vtable for GameCore::Definition::Building_TourismBomb_XP2+0xed560>
    0x227968b: add    rax,0x10
    0x227968f: mov    QWORD PTR [rbx],rax
    0x2279692: lea    rdi,[rbx+0x20]
    0x2279696: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227969b: mov    rdi,rbx
    0x227969e: pop    rbx
    0x227969f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x22796b0: push   rbx
    0x22796b1: mov    rbx,rdi
    0x22796b4: call   1f26c70 <GameCore::Definition::Building_TourismBomb_XP2::~Building_TourismBomb_XP2()@plt>
    0x22796b9: mov    rdi,rbx
    0x22796bc: pop    rbx
    0x22796bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2279680);
}

// XP2 pending 0x2287b10
int32_t Building_TourismBomb_XP2::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2287b10: mov    eax,DWORD PTR [rdi+0x10]
    0x2287b13: ret
    */
    xp2::unimplemented(0x2287b10);
}

// XP2 pending 0x2287b30
void Building_TourismBomb_XP2::SetBuildingReference(const GameCore::Definition::Building * buildingReference) {
    /* XP2 assembly
    0x2287b30: mov    QWORD PTR [rdi+0x28],rsi
    0x2287b34: ret
    */
    xp2::unimplemented(0x2287b30);
}

// XP2 pending 0x22b20f0
void Building_TourismBomb_XP2::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22b20f0: mov    DWORD PTR [rdi+0x14],esi
    0x22b20f3: ret
    */
    xp2::unimplemented(0x22b20f0);
}

// XP2 pending 0x231b040
void Building_TourismBomb_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b040: push   r14
    0x231b042: push   rbx
    0x231b043: push   rax
    0x231b044: mov    r14,rsi
    0x231b047: mov    rbx,rdi
    0x231b04a: call   1f0beb0 <GameCore::Definition::Building_TourismBomb_XP2::GetTypeName() const@plt>
    0x231b04f: mov    rdi,rbx
    0x231b052: mov    rsi,r14
    0x231b055: mov    rdx,rax
    0x231b058: add    rsp,0x8
    0x231b05c: pop    rbx
    0x231b05d: pop    r14
    0x231b05f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231b040);
}

// XP2 pending 0x231b070
const char * Building_TourismBomb_XP2::GetTypeName() const {
    /* XP2 assembly
    0x231b070: add    rdi,0x20
    0x231b074: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231b070);
}

} // namespace xp2::GameCore::Definition
