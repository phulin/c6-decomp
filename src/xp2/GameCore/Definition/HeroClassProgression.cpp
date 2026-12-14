#include "xp2/GameCore/Definition/HeroClassProgression.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fec10
void HeroClassProgression::SetEraType(const char * eraType) {
    /* XP2 assembly
    0x21fec10: push   r14
    0x21fec12: push   rbx
    0x21fec13: push   rax
    0x21fec14: mov    rbx,rsi
    0x21fec17: mov    r14,rdi
    0x21fec1a: lea    rdi,[r14+0x38]
    0x21fec1e: test   rbx,rbx
    0x21fec21: je     21fec35
    0x21fec23: mov    rsi,rbx
    0x21fec26: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fec2b: mov    rdi,rbx
    0x21fec2e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fec33: jmp    21fec3c
    0x21fec35: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fec3a: xor    eax,eax
    0x21fec3c: mov    DWORD PTR [r14+0x18],eax
    0x21fec40: add    rsp,0x8
    0x21fec44: pop    rbx
    0x21fec45: pop    r14
    0x21fec47: ret
    */
    xp2::unimplemented(0x21fec10);
}

// XP2 pending 0x21fec50
void HeroClassProgression::SetHeroClassType(const char * heroClassType) {
    /* XP2 assembly
    0x21fec50: push   r14
    0x21fec52: push   rbx
    0x21fec53: push   rax
    0x21fec54: mov    rbx,rsi
    0x21fec57: mov    r14,rdi
    0x21fec5a: lea    rdi,[r14+0x40]
    0x21fec5e: test   rbx,rbx
    0x21fec61: je     21fec75
    0x21fec63: mov    rsi,rbx
    0x21fec66: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fec6b: mov    rdi,rbx
    0x21fec6e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fec73: jmp    21fec7c
    0x21fec75: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fec7a: xor    eax,eax
    0x21fec7c: mov    DWORD PTR [r14+0x1c],eax
    0x21fec80: add    rsp,0x8
    0x21fec84: pop    rbx
    0x21fec85: pop    r14
    0x21fec87: ret
    */
    xp2::unimplemented(0x21fec50);
}

// XP2 pending 0x2239c50
HeroClassProgression::HeroClassProgression() {
    /* XP2 assembly
    0x2239c50: push   r15
    0x2239c52: push   r14
    0x2239c54: push   rbx
    0x2239c55: mov    rbx,rdi
    0x2239c58: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2239c5d: mov    rax,QWORD PTR [rip+0x18dd5a4]        # 3b17208 <vtable for GameCore::Definition::HeroClassProgression+0xf18a0>
    0x2239c64: add    rax,0x10
    0x2239c68: mov    QWORD PTR [rbx],rax
    0x2239c6b: lea    rdi,[rbx+0x20]
    0x2239c6f: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2239c74: lea    rdi,[rbx+0x28]
    0x2239c78: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2239c7d: lea    rdi,[rbx+0x30]
    0x2239c81: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2239c86: lea    r14,[rbx+0x38]
    0x2239c8a: mov    rdi,r14
    0x2239c8d: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2239c92: lea    rdi,[rbx+0x40]
    0x2239c96: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2239c9b: pop    rbx
    0x2239c9c: pop    r14
    0x2239c9e: pop    r15
    0x2239ca0: ret
    0x2239ca1: mov    r15,rax
    0x2239ca4: mov    rdi,r14
    0x2239ca7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2239cac: jmp    2239cb1
    0x2239cae: mov    r15,rax
    0x2239cb1: mov    rdi,rbx
    0x2239cb4: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2239cb9: mov    rdi,r15
    0x2239cbc: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2239c50);
}

// XP2 pending 0x2239cd0
void HeroClassProgression::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2239cd0: mov    DWORD PTR [rdi+0x10],esi
    0x2239cd3: ret
    */
    xp2::unimplemented(0x2239cd0);
}

// XP2 pending 0x2239ce0
void HeroClassProgression::SetAbilityCharges(const xp2::Type<"GameCore::Optional<int>"> & abilityCharges) {
    /* XP2 assembly
    0x2239ce0: add    rdi,0x20
    0x2239ce4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    xp2::unimplemented(0x2239ce0);
}

// XP2 pending 0x2239cf0
void HeroClassProgression::SetCombatStrength(const xp2::Type<"GameCore::Optional<int>"> & combatStrength) {
    /* XP2 assembly
    0x2239cf0: add    rdi,0x28
    0x2239cf4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    xp2::unimplemented(0x2239cf0);
}

// XP2 pending 0x2239d00
void HeroClassProgression::SetRangedCombatStrength(const xp2::Type<"GameCore::Optional<int>"> & rangedCombatStrength) {
    /* XP2 assembly
    0x2239d00: add    rdi,0x30
    0x2239d04: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    xp2::unimplemented(0x2239d00);
}

// XP2 pending 0x227d230
// XP2 pending 0x227d260
HeroClassProgression::~HeroClassProgression() {
    /* XP2 assembly
    0x227d230: push   rbx
    0x227d231: mov    rbx,rdi
    0x227d234: mov    rax,QWORD PTR [rip+0x1899fcd]        # 3b17208 <vtable for GameCore::Definition::HeroClassProgression+0xf18a0>
    0x227d23b: add    rax,0x10
    0x227d23f: mov    QWORD PTR [rbx],rax
    0x227d242: lea    rdi,[rbx+0x40]
    0x227d246: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d24b: lea    rdi,[rbx+0x38]
    0x227d24f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d254: mov    rdi,rbx
    0x227d257: pop    rbx
    0x227d258: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227d260: push   rbx
    0x227d261: mov    rbx,rdi
    0x227d264: call   1e30960 <GameCore::Definition::HeroClassProgression::~HeroClassProgression()@plt>
    0x227d269: mov    rdi,rbx
    0x227d26c: pop    rbx
    0x227d26d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227d230);
}

// XP2 pending 0x2296b00
int32_t HeroClassProgression::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2296b00: mov    eax,DWORD PTR [rdi+0x10]
    0x2296b03: ret
    */
    xp2::unimplemented(0x2296b00);
}

// XP2 pending 0x2296b70
void HeroClassProgression::SetHeroClassReference(const GameCore::Definition::HeroClass * heroClassReference) {
    /* XP2 assembly
    0x2296b70: mov    QWORD PTR [rdi+0x48],rsi
    0x2296b74: ret
    */
    xp2::unimplemented(0x2296b70);
}

// XP2 pending 0x22dd280
void HeroClassProgression::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22dd280: mov    DWORD PTR [rdi+0x14],esi
    0x22dd283: ret
    */
    xp2::unimplemented(0x22dd280);
}

// XP2 pending 0x231ca10
void HeroClassProgression::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231ca10: ret
    */
    xp2::unimplemented(0x231ca10);
}

// XP2 pending 0x265ae80
uint32_t HeroClassProgression::GetHeroClassTypeHash() const {
    /* XP2 assembly
    0x265ae80: mov    eax,DWORD PTR [rdi+0x1c]
    0x265ae83: ret
    */
    xp2::unimplemented(0x265ae80);
}

// XP2 pending 0x265ae90
uint32_t HeroClassProgression::GetEraTypeHash() const {
    /* XP2 assembly
    0x265ae90: mov    eax,DWORD PTR [rdi+0x18]
    0x265ae93: ret
    */
    xp2::unimplemented(0x265ae90);
}

// XP2 pending 0x265b160
xp2::Type<"GameCore::Optional<int>"> HeroClassProgression::GetCombatStrength() const {
    /* XP2 assembly
    0x265b160: push   rbx
    0x265b161: mov    rbx,rdi
    0x265b164: add    rsi,0x28
    0x265b168: call   1ea72a0 <GameCore::Optional<int>::Optional(GameCore::Optional<int> const&)@plt>
    0x265b16d: mov    rax,rbx
    0x265b170: pop    rbx
    0x265b171: ret
    */
    xp2::unimplemented(0x265b160);
}

// XP2 pending 0x265b180
xp2::Type<"GameCore::Optional<int>"> HeroClassProgression::GetRangedCombatStrength() const {
    /* XP2 assembly
    0x265b180: push   rbx
    0x265b181: mov    rbx,rdi
    0x265b184: add    rsi,0x30
    0x265b188: call   1ea72a0 <GameCore::Optional<int>::Optional(GameCore::Optional<int> const&)@plt>
    0x265b18d: mov    rax,rbx
    0x265b190: pop    rbx
    0x265b191: ret
    */
    xp2::unimplemented(0x265b180);
}

// XP2 pending 0x265b1a0
xp2::Type<"GameCore::Optional<int>"> HeroClassProgression::GetAbilityCharges() const {
    /* XP2 assembly
    0x265b1a0: push   rbx
    0x265b1a1: mov    rbx,rdi
    0x265b1a4: add    rsi,0x20
    0x265b1a8: call   1ea72a0 <GameCore::Optional<int>::Optional(GameCore::Optional<int> const&)@plt>
    0x265b1ad: mov    rax,rbx
    0x265b1b0: pop    rbx
    0x265b1b1: ret
    */
    xp2::unimplemented(0x265b1a0);
}

} // namespace xp2::GameCore::Definition
