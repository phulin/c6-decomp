#include "xp2/GameCore/Definition/Resource_SeaLuxury.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x226cc00
Resource_SeaLuxury::Resource_SeaLuxury() {
    /* XP2 assembly
    0x226cc00: push   rbx
    0x226cc01: mov    rbx,rdi
    0x226cc04: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226cc09: mov    rax,QWORD PTR [rip+0x18b46e8]        # 3b212f8 <vtable for GameCore::Definition::Resource_SeaLuxury+0xfa090>
    0x226cc10: add    rax,0x10
    0x226cc14: mov    QWORD PTR [rbx],rax
    0x226cc17: lea    rdi,[rbx+0x20]
    0x226cc1b: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x226cc20: lea    rdi,[rbx+0x28]
    0x226cc24: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x226cc29: lea    rdi,[rbx+0x30]
    0x226cc2d: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x226cc32: lea    rdi,[rbx+0x38]
    0x226cc36: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x226cc3b: add    rbx,0x40
    0x226cc3f: mov    rdi,rbx
    0x226cc42: pop    rbx
    0x226cc43: jmp    1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    */
    xp2::unimplemented(0x226cc00);
}

// XP2 pending 0x226cc50
void Resource_SeaLuxury::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x226cc50: mov    DWORD PTR [rdi+0x10],esi
    0x226cc53: ret
    */
    xp2::unimplemented(0x226cc50);
}

// XP2 pending 0x226cc60
void Resource_SeaLuxury::SetDuel(int32_t duel) {
    /* XP2 assembly
    0x226cc60: mov    DWORD PTR [rdi+0x18],esi
    0x226cc63: ret
    */
    xp2::unimplemented(0x226cc60);
}

// XP2 pending 0x226cc70
void Resource_SeaLuxury::SetHuge(const xp2::Type<"GameCore::Optional<int>"> & huge) {
    /* XP2 assembly
    0x226cc70: add    rdi,0x20
    0x226cc74: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    xp2::unimplemented(0x226cc70);
}

// XP2 pending 0x226cc80
void Resource_SeaLuxury::SetLarge(const xp2::Type<"GameCore::Optional<int>"> & large) {
    /* XP2 assembly
    0x226cc80: add    rdi,0x28
    0x226cc84: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    xp2::unimplemented(0x226cc80);
}

// XP2 pending 0x226cc90
void Resource_SeaLuxury::SetMapArgument(int32_t mapArgument) {
    /* XP2 assembly
    0x226cc90: mov    DWORD PTR [rdi+0x1c],esi
    0x226cc93: ret
    */
    xp2::unimplemented(0x226cc90);
}

// XP2 pending 0x226cca0
void Resource_SeaLuxury::SetSmall(const xp2::Type<"GameCore::Optional<int>"> & small_) {
    /* XP2 assembly
    0x226cca0: add    rdi,0x30
    0x226cca4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    xp2::unimplemented(0x226cca0);
}

// XP2 pending 0x226ccb0
void Resource_SeaLuxury::SetStandard(const xp2::Type<"GameCore::Optional<int>"> & standard) {
    /* XP2 assembly
    0x226ccb0: add    rdi,0x38
    0x226ccb4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    xp2::unimplemented(0x226ccb0);
}

// XP2 pending 0x226ccc0
void Resource_SeaLuxury::SetTiny(const xp2::Type<"GameCore::Optional<int>"> & tiny) {
    /* XP2 assembly
    0x226ccc0: add    rdi,0x40
    0x226ccc4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    xp2::unimplemented(0x226ccc0);
}

// XP2 pending 0x227fea0
Resource_SeaLuxury::~Resource_SeaLuxury() {
    /* XP2 assembly
    0x227fea0: push   rbx
    0x227fea1: mov    rbx,rdi
    0x227fea4: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x227fea9: mov    rdi,rbx
    0x227feac: pop    rbx
    0x227fead: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227fea0);
}

// XP2 pending 0x22feaf0
void Resource_SeaLuxury::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22feaf0: mov    DWORD PTR [rdi+0x14],esi
    0x22feaf3: ret
    */
    xp2::unimplemented(0x22feaf0);
}

// XP2 pending 0x231def0
void Resource_SeaLuxury::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231def0: ret
    */
    xp2::unimplemented(0x231def0);
}

} // namespace xp2::GameCore::Definition
