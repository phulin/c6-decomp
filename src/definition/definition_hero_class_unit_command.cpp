
#if 0 // XP2 scaffold
// GameCore::Definition::HeroClassUnitCommand
// XP2 pending 0x2239e10
GameCore::Definition::HeroClassUnitCommand::HeroClassUnitCommand() {
    /* XP2 assembly
    0x2239e10: push   r15
    0x2239e12: push   r14
    0x2239e14: push   rbx
    0x2239e15: mov    rbx,rdi
    0x2239e18: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2239e1d: mov    rax,QWORD PTR [rip+0x18df104]        # 3b18f28 <vtable for GameCore::Definition::HeroClassUnitCommand+0xf3580>
    0x2239e24: add    rax,0x10
    0x2239e28: mov    QWORD PTR [rbx],rax
    0x2239e2b: lea    r14,[rbx+0x20]
    0x2239e2f: mov    rdi,r14
    0x2239e32: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2239e37: lea    rdi,[rbx+0x28]
    0x2239e3b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2239e40: add    rbx,0x30
    0x2239e44: mov    rdi,rbx
    0x2239e47: pop    rbx
    0x2239e48: pop    r14
    0x2239e4a: pop    r15
    0x2239e4c: jmp    1ea2c90 <GameCore::Optional<bool>::Optional()@plt>
    0x2239e51: mov    r15,rax
    0x2239e54: mov    rdi,r14
    0x2239e57: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2239e5c: jmp    2239e61
    0x2239e5e: mov    r15,rax
    0x2239e61: mov    rdi,rbx
    0x2239e64: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2239e69: mov    rdi,r15
    0x2239e6c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2239e10";
}
// XP2 pending 0x227d280
GameCore::Definition::HeroClassUnitCommand::~HeroClassUnitCommand() {
    /* XP2 assembly
    0x227d280: push   rbx
    0x227d281: mov    rbx,rdi
    0x227d284: mov    rax,QWORD PTR [rip+0x189bc9d]        # 3b18f28 <vtable for GameCore::Definition::HeroClassUnitCommand+0xf3580>
    0x227d28b: add    rax,0x10
    0x227d28f: mov    QWORD PTR [rbx],rax
    0x227d292: lea    rdi,[rbx+0x28]
    0x227d296: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d29b: lea    rdi,[rbx+0x20]
    0x227d29f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d2a4: mov    rdi,rbx
    0x227d2a7: pop    rbx
    0x227d2a8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227d280";
}
// XP2 pending 0x227d2b0
GameCore::Definition::HeroClassUnitCommand::~HeroClassUnitCommand() {
    /* XP2 assembly
    0x227d2b0: push   rbx
    0x227d2b1: mov    rbx,rdi
    0x227d2b4: call   1e5dec0 <GameCore::Definition::HeroClassUnitCommand::~HeroClassUnitCommand()@plt>
    0x227d2b9: mov    rdi,rbx
    0x227d2bc: pop    rbx
    0x227d2bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227d2b0";
}
// XP2 pending 0x2296bb0
int32 GameCore::Definition::HeroClassUnitCommand::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2296bb0: mov    eax,DWORD PTR [rdi+0x10]
    0x2296bb3: ret
    */
    throw "TODO: reconstruct 0x2296bb0";
}
// XP2 pending 0x2239e80
void GameCore::Definition::HeroClassUnitCommand::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2239e80: mov    DWORD PTR [rdi+0x10],esi
    0x2239e83: ret
    */
    throw "TODO: reconstruct 0x2239e80";
}
// XP2 pending 0x22dd580
void GameCore::Definition::HeroClassUnitCommand::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22dd580: mov    DWORD PTR [rdi+0x14],esi
    0x22dd583: ret
    */
    throw "TODO: reconstruct 0x22dd580";
}
// XP2 pending 0x21fee90
void GameCore::Definition::HeroClassUnitCommand::SetHeroClassType(const char * heroClassType) {
    /* XP2 assembly
    0x21fee90: push   r14
    0x21fee92: push   rbx
    0x21fee93: push   rax
    0x21fee94: mov    rbx,rsi
    0x21fee97: mov    r14,rdi
    0x21fee9a: lea    rdi,[r14+0x20]
    0x21fee9e: test   rbx,rbx
    0x21feea1: je     21feeb5
    0x21feea3: mov    rsi,rbx
    0x21feea6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21feeab: mov    rdi,rbx
    0x21feeae: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21feeb3: jmp    21feebc
    0x21feeb5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21feeba: xor    eax,eax
    0x21feebc: mov    DWORD PTR [r14+0x18],eax
    0x21feec0: add    rsp,0x8
    0x21feec4: pop    rbx
    0x21feec5: pop    r14
    0x21feec7: ret
    */
    throw "TODO: reconstruct 0x21fee90";
}
// XP2 pending 0x265b350
GameCore::Optional<bool> GameCore::Definition::HeroClassUnitCommand::IsPassive() const {
    /* XP2 assembly
    0x265b350: push   rbx
    0x265b351: mov    rbx,rdi
    0x265b354: add    rsi,0x30
    0x265b358: call   1f8b2c0 <GameCore::Optional<bool>::Optional(GameCore::Optional<bool> const&)@plt>
    0x265b35d: mov    rax,rbx
    0x265b360: pop    rbx
    0x265b361: ret
    */
    throw "TODO: reconstruct 0x265b350";
}
// XP2 pending 0x2239e90
void GameCore::Definition::HeroClassUnitCommand::SetIsPassive(const GameCore::Optional<bool> & passive) {
    /* XP2 assembly
    0x2239e90: add    rdi,0x30
    0x2239e94: jmp    1eedc50 <GameCore::Optional<bool>::operator=(GameCore::Optional<bool> const&)@plt>
    */
    throw "TODO: reconstruct 0x2239e90";
}
// XP2 pending 0x265b330
uint32 GameCore::Definition::HeroClassUnitCommand::GetUnitCommandTypeHash() const {
    /* XP2 assembly
    0x265b330: mov    eax,DWORD PTR [rdi+0x1c]
    0x265b333: ret
    */
    throw "TODO: reconstruct 0x265b330";
}
// XP2 pending 0x21feed0
void GameCore::Definition::HeroClassUnitCommand::SetUnitCommandType(const char * unitCommandType) {
    /* XP2 assembly
    0x21feed0: push   r14
    0x21feed2: push   rbx
    0x21feed3: push   rax
    0x21feed4: mov    rbx,rsi
    0x21feed7: mov    r14,rdi
    0x21feeda: lea    rdi,[r14+0x28]
    0x21feede: test   rbx,rbx
    0x21feee1: je     21feef5
    0x21feee3: mov    rsi,rbx
    0x21feee6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21feeeb: mov    rdi,rbx
    0x21feeee: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21feef3: jmp    21feefc
    0x21feef5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21feefa: xor    eax,eax
    0x21feefc: mov    DWORD PTR [r14+0x1c],eax
    0x21fef00: add    rsp,0x8
    0x21fef04: pop    rbx
    0x21fef05: pop    r14
    0x21fef07: ret
    */
    throw "TODO: reconstruct 0x21feed0";
}
// XP2 pending 0x265b340
const GameCore::Definition::HeroClass * GameCore::Definition::HeroClassUnitCommand::GetHeroClassReference() const {
    /* XP2 assembly
    0x265b340: mov    rax,QWORD PTR [rdi+0x38]
    0x265b344: ret
    */
    throw "TODO: reconstruct 0x265b340";
}
// XP2 pending 0x2296bd0
void GameCore::Definition::HeroClassUnitCommand::SetHeroClassReference(const GameCore::Definition::HeroClass * heroClassReference) {
    /* XP2 assembly
    0x2296bd0: mov    QWORD PTR [rdi+0x38],rsi
    0x2296bd4: ret
    */
    throw "TODO: reconstruct 0x2296bd0";
}
// XP2 pending 0x2296c60
void GameCore::Definition::HeroClassUnitCommand::SetUnitCommandReference(const GameCore::Definition::UnitCommand * unitCommandReference) {
    /* XP2 assembly
    0x2296c60: mov    QWORD PTR [rdi+0x40],rsi
    0x2296c64: ret
    */
    throw "TODO: reconstruct 0x2296c60";
}
// XP2 pending 0x231ca20
void GameCore::Definition::HeroClassUnitCommand::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231ca20: ret
    */
    throw "TODO: reconstruct 0x231ca20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::HeroClassUnitCommandCollectionBuilder
// XP2 pending 0x21fef10
GameCore::Definition::HeroClassUnitCommand * GameCore::Definition::HeroClassUnitCommandCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fef10: push   r15
    0x21fef12: push   r14
    0x21fef14: push   rbx
    0x21fef15: sub    rsp,0x20
    0x21fef19: mov    r14,rdi
    0x21fef1c: mov    edi,0x48
    0x21fef21: call   1e72570 <operator new(unsigned long)@plt>
    0x21fef26: mov    rbx,rax
    0x21fef29: xorps  xmm0,xmm0
    0x21fef2c: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21fef30: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21fef34: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fef38: movaps XMMWORD PTR [rbx],xmm0
    0x21fef3b: mov    QWORD PTR [rbx+0x40],0x0
    0x21fef43: mov    rdi,rbx
    0x21fef46: call   1e112b0 <GameCore::Definition::HeroClassUnitCommand::HeroClassUnitCommand()@plt>
    0x21fef4b: mov    rax,QWORD PTR [r14]
    0x21fef4e: xor    esi,esi
    0x21fef50: mov    rdi,r14
    0x21fef53: call   QWORD PTR [rax+0xf8]
    0x21fef59: mov    rdi,rbx
    0x21fef5c: mov    esi,eax
    0x21fef5e: call   1f10430 <GameCore::Definition::HeroClassUnitCommand::SetDatabaseRowId(int)@plt>
    0x21fef63: mov    rax,QWORD PTR [r14]
    0x21fef66: mov    esi,0x1
    0x21fef6b: mov    rdi,r14
    0x21fef6e: call   QWORD PTR [rax+0xe8]
    0x21fef74: mov    rdi,rbx
    0x21fef77: mov    rsi,rax
    0x21fef7a: call   1eab540 <GameCore::Definition::HeroClassUnitCommand::SetHeroClassType(char const*)@plt>
    0x21fef7f: mov    rax,QWORD PTR [r14]
    0x21fef82: mov    esi,0x2
    0x21fef87: mov    rdi,r14
    0x21fef8a: call   QWORD PTR [rax+0xd0]
    0x21fef90: cmp    eax,0x5
    0x21fef93: jne    21fefb2
    0x21fef95: mov    QWORD PTR [rsp+0x18],0x0
    0x21fef9e: lea    r15,[rsp+0x10]
    0x21fefa3: lea    rsi,[rsp+0x18]
    0x21fefa8: mov    rdi,r15
    0x21fefab: call   1e68e40 <GameCore::Optional<bool>::Optional(decltype(nullptr) const&)@plt>
    0x21fefb0: jmp    21fefd9
    0x21fefb2: mov    rax,QWORD PTR [r14]
    0x21fefb5: mov    esi,0x2
    0x21fefba: mov    rdi,r14
    0x21fefbd: call   QWORD PTR [rax+0xf0]
    0x21fefc3: mov    BYTE PTR [rsp+0x7],al
    0x21fefc7: lea    r15,[rsp+0x8]
    0x21fefcc: lea    rsi,[rsp+0x7]
    0x21fefd1: mov    rdi,r15
    0x21fefd4: call   1ec1840 <GameCore::Optional<bool>::Optional(bool const&)@plt>
    0x21fefd9: mov    rdi,rbx
    0x21fefdc: mov    rsi,r15
    0x21fefdf: call   1e57930 <GameCore::Definition::HeroClassUnitCommand::SetIsPassive(GameCore::Optional<bool> const&)@plt>
    0x21fefe4: mov    rax,QWORD PTR [r14]
    0x21fefe7: mov    esi,0x3
    0x21fefec: mov    rdi,r14
    0x21fefef: call   QWORD PTR [rax+0xe8]
    0x21feff5: mov    rdi,rbx
    0x21feff8: mov    rsi,rax
    0x21feffb: call   1ef10f0 <GameCore::Definition::HeroClassUnitCommand::SetUnitCommandType(char const*)@plt>
    0x21ff000: mov    rax,rbx
    0x21ff003: add    rsp,0x20
    0x21ff007: pop    rbx
    0x21ff008: pop    r14
    0x21ff00a: pop    r15
    0x21ff00c: ret
    0x21ff00d: mov    r14,rax
    0x21ff010: mov    rdi,rbx
    0x21ff013: call   1e79f60 <operator delete(void*)@plt>
    0x21ff018: mov    rdi,r14
    0x21ff01b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fef10";
}
// XP2 pending 0x21ff020
const char * GameCore::Definition::HeroClassUnitCommandCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21ff020: lea    rax,[rip+0xc3dcb9]        # 2e3cce0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x70c0>
    0x21ff027: ret
    */
    throw "TODO: reconstruct 0x21ff020";
}
// XP2 pending 0x21ff030
const char * GameCore::Definition::HeroClassUnitCommandCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21ff030: lea    rax,[rip+0xc3dcd4]        # 2e3cd0b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x70eb>
    0x21ff037: ret
    */
    throw "TODO: reconstruct 0x21ff030";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::HeroClassUnitCommandHeroClassReferencePropertyBuilder
// XP2 pending 0x2296b80
const char * GameCore::Definition::HeroClassUnitCommandHeroClassReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2296b80: lea    rax,[rip+0xbb811f]        # 2e4eca6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x19086>
    0x2296b87: ret
    */
    throw "TODO: reconstruct 0x2296b80";
}
// XP2 pending 0x2296bc0
void GameCore::Definition::HeroClassUnitCommandHeroClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::HeroClassUnitCommand * heroClassUnitCommand, const GameCore::Definition::HeroClass * heroClassReference) {
    /* XP2 assembly
    0x2296bc0: jmp    1fa5110 <GameCore::Definition::HeroClassUnitCommand::SetHeroClassReference(GameCore::Definition::HeroClass const*)@plt>
    */
    throw "TODO: reconstruct 0x2296bc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::HeroClassUnitCommandUnitCommandReferencePropertyBuilder
// XP2 pending 0x2296be0
const char * GameCore::Definition::HeroClassUnitCommandUnitCommandReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2296be0: lea    rax,[rip+0xbb8165]        # 2e4ed4c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1912c>
    0x2296be7: ret
    */
    throw "TODO: reconstruct 0x2296be0";
}
// XP2 pending 0x2296c40
void GameCore::Definition::HeroClassUnitCommandUnitCommandReferencePropertyBuilder::AssignProperty(GameCore::Definition::HeroClassUnitCommand * heroClassUnitCommand, const GameCore::Definition::UnitCommand * unitCommandReference) {
    /* XP2 assembly
    0x2296c40: jmp    1e1b960 <GameCore::Definition::HeroClassUnitCommand::SetUnitCommandReference(GameCore::Definition::UnitCommand const*)@plt>
    */
    throw "TODO: reconstruct 0x2296c40";
}
#endif // XP2 scaffold
