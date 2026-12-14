
#if 0 // XP2 scaffold
// GameCore::Definition::HeroClassProgression
// XP2 pending 0x2239c50
GameCore::Definition::HeroClassProgression::HeroClassProgression() {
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
    throw "TODO: reconstruct 0x2239c50";
}
// XP2 pending 0x227d230
GameCore::Definition::HeroClassProgression::~HeroClassProgression() {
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
    throw "TODO: reconstruct 0x227d230";
}
// XP2 pending 0x227d260
GameCore::Definition::HeroClassProgression::~HeroClassProgression() {
    /* XP2 assembly
    0x227d260: push   rbx
    0x227d261: mov    rbx,rdi
    0x227d264: call   1e30960 <GameCore::Definition::HeroClassProgression::~HeroClassProgression()@plt>
    0x227d269: mov    rdi,rbx
    0x227d26c: pop    rbx
    0x227d26d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227d260";
}
// XP2 pending 0x2296b00
int32 GameCore::Definition::HeroClassProgression::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2296b00: mov    eax,DWORD PTR [rdi+0x10]
    0x2296b03: ret
    */
    throw "TODO: reconstruct 0x2296b00";
}
// XP2 pending 0x2239cd0
void GameCore::Definition::HeroClassProgression::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2239cd0: mov    DWORD PTR [rdi+0x10],esi
    0x2239cd3: ret
    */
    throw "TODO: reconstruct 0x2239cd0";
}
// XP2 pending 0x22dd280
void GameCore::Definition::HeroClassProgression::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22dd280: mov    DWORD PTR [rdi+0x14],esi
    0x22dd283: ret
    */
    throw "TODO: reconstruct 0x22dd280";
}
// XP2 pending 0x265b1a0
GameCore::Optional<int> GameCore::Definition::HeroClassProgression::GetAbilityCharges() const {
    /* XP2 assembly
    0x265b1a0: push   rbx
    0x265b1a1: mov    rbx,rdi
    0x265b1a4: add    rsi,0x20
    0x265b1a8: call   1ea72a0 <GameCore::Optional<int>::Optional(GameCore::Optional<int> const&)@plt>
    0x265b1ad: mov    rax,rbx
    0x265b1b0: pop    rbx
    0x265b1b1: ret
    */
    throw "TODO: reconstruct 0x265b1a0";
}
// XP2 pending 0x2239ce0
void GameCore::Definition::HeroClassProgression::SetAbilityCharges(const GameCore::Optional<int> & abilityCharges) {
    /* XP2 assembly
    0x2239ce0: add    rdi,0x20
    0x2239ce4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x2239ce0";
}
// XP2 pending 0x265b160
GameCore::Optional<int> GameCore::Definition::HeroClassProgression::GetCombatStrength() const {
    /* XP2 assembly
    0x265b160: push   rbx
    0x265b161: mov    rbx,rdi
    0x265b164: add    rsi,0x28
    0x265b168: call   1ea72a0 <GameCore::Optional<int>::Optional(GameCore::Optional<int> const&)@plt>
    0x265b16d: mov    rax,rbx
    0x265b170: pop    rbx
    0x265b171: ret
    */
    throw "TODO: reconstruct 0x265b160";
}
// XP2 pending 0x2239cf0
void GameCore::Definition::HeroClassProgression::SetCombatStrength(const GameCore::Optional<int> & combatStrength) {
    /* XP2 assembly
    0x2239cf0: add    rdi,0x28
    0x2239cf4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x2239cf0";
}
// XP2 pending 0x265ae90
uint32 GameCore::Definition::HeroClassProgression::GetEraTypeHash() const {
    /* XP2 assembly
    0x265ae90: mov    eax,DWORD PTR [rdi+0x18]
    0x265ae93: ret
    */
    throw "TODO: reconstruct 0x265ae90";
}
// XP2 pending 0x21fec10
void GameCore::Definition::HeroClassProgression::SetEraType(const char * eraType) {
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
    throw "TODO: reconstruct 0x21fec10";
}
// XP2 pending 0x265ae80
uint32 GameCore::Definition::HeroClassProgression::GetHeroClassTypeHash() const {
    /* XP2 assembly
    0x265ae80: mov    eax,DWORD PTR [rdi+0x1c]
    0x265ae83: ret
    */
    throw "TODO: reconstruct 0x265ae80";
}
// XP2 pending 0x21fec50
void GameCore::Definition::HeroClassProgression::SetHeroClassType(const char * heroClassType) {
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
    throw "TODO: reconstruct 0x21fec50";
}
// XP2 pending 0x265b180
GameCore::Optional<int> GameCore::Definition::HeroClassProgression::GetRangedCombatStrength() const {
    /* XP2 assembly
    0x265b180: push   rbx
    0x265b181: mov    rbx,rdi
    0x265b184: add    rsi,0x30
    0x265b188: call   1ea72a0 <GameCore::Optional<int>::Optional(GameCore::Optional<int> const&)@plt>
    0x265b18d: mov    rax,rbx
    0x265b190: pop    rbx
    0x265b191: ret
    */
    throw "TODO: reconstruct 0x265b180";
}
// XP2 pending 0x2239d00
void GameCore::Definition::HeroClassProgression::SetRangedCombatStrength(const GameCore::Optional<int> & rangedCombatStrength) {
    /* XP2 assembly
    0x2239d00: add    rdi,0x30
    0x2239d04: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x2239d00";
}
// XP2 pending 0x2296b70
void GameCore::Definition::HeroClassProgression::SetHeroClassReference(const GameCore::Definition::HeroClass * heroClassReference) {
    /* XP2 assembly
    0x2296b70: mov    QWORD PTR [rdi+0x48],rsi
    0x2296b74: ret
    */
    throw "TODO: reconstruct 0x2296b70";
}
// XP2 pending 0x231ca10
void GameCore::Definition::HeroClassProgression::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231ca10: ret
    */
    throw "TODO: reconstruct 0x231ca10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::HeroClassProgressionCollectionBuilder
// XP2 pending 0x21fec90
GameCore::Definition::HeroClassProgression * GameCore::Definition::HeroClassProgressionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fec90: push   r15
    0x21fec92: push   r14
    0x21fec94: push   rbx
    0x21fec95: sub    rsp,0x10
    0x21fec99: mov    rbx,rdi
    0x21fec9c: mov    edi,0x50
    0x21feca1: call   1e72570 <operator new(unsigned long)@plt>
    0x21feca6: mov    r14,rax
    0x21feca9: xorps  xmm0,xmm0
    0x21fecac: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21fecb1: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21fecb6: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21fecbb: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21fecc0: movaps XMMWORD PTR [r14],xmm0
    0x21fecc4: mov    rdi,r14
    0x21fecc7: call   1f7cfe0 <GameCore::Definition::HeroClassProgression::HeroClassProgression()@plt>
    0x21feccc: mov    rax,QWORD PTR [rbx]
    0x21feccf: xor    esi,esi
    0x21fecd1: mov    rdi,rbx
    0x21fecd4: call   QWORD PTR [rax+0xf8]
    0x21fecda: mov    rdi,r14
    0x21fecdd: mov    esi,eax
    0x21fecdf: call   1f3aa20 <GameCore::Definition::HeroClassProgression::SetDatabaseRowId(int)@plt>
    0x21fece4: mov    rax,QWORD PTR [rbx]
    0x21fece7: mov    esi,0x1
    0x21fecec: mov    rdi,rbx
    0x21fecef: call   QWORD PTR [rax+0xd0]
    0x21fecf5: cmp    eax,0x5
    0x21fecf8: jne    21fed14
    0x21fecfa: mov    QWORD PTR [rsp],0x0
    0x21fed02: lea    r15,[rsp+0x8]
    0x21fed07: mov    rsi,rsp
    0x21fed0a: mov    rdi,r15
    0x21fed0d: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21fed12: jmp    21fed38
    0x21fed14: mov    rax,QWORD PTR [rbx]
    0x21fed17: mov    esi,0x1
    0x21fed1c: mov    rdi,rbx
    0x21fed1f: call   QWORD PTR [rax+0xf8]
    0x21fed25: mov    DWORD PTR [rsp],eax
    0x21fed28: lea    r15,[rsp+0x8]
    0x21fed2d: mov    rsi,rsp
    0x21fed30: mov    rdi,r15
    0x21fed33: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21fed38: mov    rdi,r14
    0x21fed3b: mov    rsi,r15
    0x21fed3e: call   1e4d3f0 <GameCore::Definition::HeroClassProgression::SetAbilityCharges(GameCore::Optional<int> const&)@plt>
    0x21fed43: mov    rax,QWORD PTR [rbx]
    0x21fed46: mov    esi,0x2
    0x21fed4b: mov    rdi,rbx
    0x21fed4e: call   QWORD PTR [rax+0xd0]
    0x21fed54: cmp    eax,0x5
    0x21fed57: jne    21fed73
    0x21fed59: mov    QWORD PTR [rsp],0x0
    0x21fed61: lea    r15,[rsp+0x8]
    0x21fed66: mov    rsi,rsp
    0x21fed69: mov    rdi,r15
    0x21fed6c: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21fed71: jmp    21fed97
    0x21fed73: mov    rax,QWORD PTR [rbx]
    0x21fed76: mov    esi,0x2
    0x21fed7b: mov    rdi,rbx
    0x21fed7e: call   QWORD PTR [rax+0xf8]
    0x21fed84: mov    DWORD PTR [rsp],eax
    0x21fed87: lea    r15,[rsp+0x8]
    0x21fed8c: mov    rsi,rsp
    0x21fed8f: mov    rdi,r15
    0x21fed92: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21fed97: mov    rdi,r14
    0x21fed9a: mov    rsi,r15
    0x21fed9d: call   1f727a0 <GameCore::Definition::HeroClassProgression::SetCombatStrength(GameCore::Optional<int> const&)@plt>
    0x21feda2: mov    rax,QWORD PTR [rbx]
    0x21feda5: mov    esi,0x3
    0x21fedaa: mov    rdi,rbx
    0x21fedad: call   QWORD PTR [rax+0xe8]
    0x21fedb3: mov    rdi,r14
    0x21fedb6: mov    rsi,rax
    0x21fedb9: call   1e10cd0 <GameCore::Definition::HeroClassProgression::SetEraType(char const*)@plt>
    0x21fedbe: mov    rax,QWORD PTR [rbx]
    0x21fedc1: mov    esi,0x4
    0x21fedc6: mov    rdi,rbx
    0x21fedc9: call   QWORD PTR [rax+0xe8]
    0x21fedcf: mov    rdi,r14
    0x21fedd2: mov    rsi,rax
    0x21fedd5: call   1e3b8a0 <GameCore::Definition::HeroClassProgression::SetHeroClassType(char const*)@plt>
    0x21fedda: mov    rax,QWORD PTR [rbx]
    0x21feddd: mov    esi,0x5
    0x21fede2: mov    rdi,rbx
    0x21fede5: call   QWORD PTR [rax+0xd0]
    0x21fedeb: cmp    eax,0x5
    0x21fedee: jne    21fee0a
    0x21fedf0: mov    QWORD PTR [rsp],0x0
    0x21fedf8: lea    rbx,[rsp+0x8]
    0x21fedfd: mov    rsi,rsp
    0x21fee00: mov    rdi,rbx
    0x21fee03: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21fee08: jmp    21fee2e
    0x21fee0a: mov    rax,QWORD PTR [rbx]
    0x21fee0d: mov    esi,0x5
    0x21fee12: mov    rdi,rbx
    0x21fee15: call   QWORD PTR [rax+0xf8]
    0x21fee1b: mov    DWORD PTR [rsp],eax
    0x21fee1e: lea    rbx,[rsp+0x8]
    0x21fee23: mov    rsi,rsp
    0x21fee26: mov    rdi,rbx
    0x21fee29: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21fee2e: mov    rdi,r14
    0x21fee31: mov    rsi,rbx
    0x21fee34: call   1f97150 <GameCore::Definition::HeroClassProgression::SetRangedCombatStrength(GameCore::Optional<int> const&)@plt>
    0x21fee39: mov    rax,r14
    0x21fee3c: add    rsp,0x10
    0x21fee40: pop    rbx
    0x21fee41: pop    r14
    0x21fee43: pop    r15
    0x21fee45: ret
    0x21fee46: mov    rbx,rax
    0x21fee49: mov    rdi,r14
    0x21fee4c: call   1e79f60 <operator delete(void*)@plt>
    0x21fee51: mov    rdi,rbx
    0x21fee54: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fec90";
}
// XP2 pending 0x21fee60
const char * GameCore::Definition::HeroClassProgressionCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fee60: lea    rax,[rip+0xc3ddc9]        # 2e3cc30 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7010>
    0x21fee67: ret
    */
    throw "TODO: reconstruct 0x21fee60";
}
// XP2 pending 0x21fee70
const char * GameCore::Definition::HeroClassProgressionCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fee70: lea    rax,[rip+0xc3dde4]        # 2e3cc5b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x703b>
    0x21fee77: ret
    */
    throw "TODO: reconstruct 0x21fee70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::HeroClassProgressionHeroClassReferencePropertyBuilder
// XP2 pending 0x2296ad0
const char * GameCore::Definition::HeroClassProgressionHeroClassReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2296ad0: lea    rax,[rip+0xbb8129]        # 2e4ec00 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x18fe0>
    0x2296ad7: ret
    */
    throw "TODO: reconstruct 0x2296ad0";
}
// XP2 pending 0x2296b60
void GameCore::Definition::HeroClassProgressionHeroClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::HeroClassProgression * heroClassProgression, const GameCore::Definition::HeroClass * heroClassReference) {
    /* XP2 assembly
    0x2296b60: jmp    1f8b600 <GameCore::Definition::HeroClassProgression::SetHeroClassReference(GameCore::Definition::HeroClass const*)@plt>
    */
    throw "TODO: reconstruct 0x2296b60";
}
#endif // XP2 scaffold
