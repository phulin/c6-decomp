
#if 0 // XP2 scaffold
// GameCore::Definition::CivicRandomCost
// XP2 pending 0x2279c80
GameCore::Definition::CivicRandomCost::~CivicRandomCost() {
    /* XP2 assembly
    0x2279c80: push   rbx
    0x2279c81: mov    rbx,rdi
    0x2279c84: mov    rax,QWORD PTR [rip+0x189db75]        # 3b17800 <vtable for GameCore::Definition::CivicRandomCost+0xf37d8>
    0x2279c8b: add    rax,0x10
    0x2279c8f: mov    QWORD PTR [rbx],rax
    0x2279c92: lea    rdi,[rbx+0x20]
    0x2279c96: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279c9b: mov    rdi,rbx
    0x2279c9e: pop    rbx
    0x2279c9f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2279c80";
}
// XP2 pending 0x2279cb0
GameCore::Definition::CivicRandomCost::~CivicRandomCost() {
    /* XP2 assembly
    0x2279cb0: push   rbx
    0x2279cb1: mov    rbx,rdi
    0x2279cb4: call   1e559e0 <GameCore::Definition::CivicRandomCost::~CivicRandomCost()@plt>
    0x2279cb9: mov    rdi,rbx
    0x2279cbc: pop    rbx
    0x2279cbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2279cb0";
}
// XP2 pending 0x22896a0
int32 GameCore::Definition::CivicRandomCost::GetDatabaseRowId() const {
    /* XP2 assembly
    0x22896a0: mov    eax,DWORD PTR [rdi+0x10]
    0x22896a3: ret
    */
    throw "TODO: reconstruct 0x22896a0";
}
// XP2 pending 0x22b71e0
void GameCore::Definition::CivicRandomCost::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22b71e0: mov    DWORD PTR [rdi+0x14],esi
    0x22b71e3: ret
    */
    throw "TODO: reconstruct 0x22b71e0";
}
// XP2 pending 0x22896c0
void GameCore::Definition::CivicRandomCost::SetCivicReference(const GameCore::Definition::Civic * civicReference) {
    /* XP2 assembly
    0x22896c0: mov    QWORD PTR [rdi+0x28],rsi
    0x22896c4: ret
    */
    throw "TODO: reconstruct 0x22896c0";
}
// XP2 pending 0x231b320
void GameCore::Definition::CivicRandomCost::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b320: ret
    */
    throw "TODO: reconstruct 0x231b320";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivicRandomCostCivicReferencePropertyBuilder
// XP2 pending 0x2289670
const char * GameCore::Definition::CivicRandomCostCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2289670: lea    rax,[rip+0xbbe9e7]        # 2e4805e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1243e>
    0x2289677: ret
    */
    throw "TODO: reconstruct 0x2289670";
}
// XP2 pending 0x22896b0
void GameCore::Definition::CivicRandomCostCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::CivicRandomCost * civicRandomCost, const GameCore::Definition::Civic * civicReference) {
    /* XP2 assembly
    0x22896b0: jmp    1f02290 <GameCore::Definition::CivicRandomCost::SetCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    throw "TODO: reconstruct 0x22896b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivicRandomCostCollectionBuilder
// XP2 pending 0x21ef7e0
const char * GameCore::Definition::CivicRandomCostCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21ef7e0: lea    rax,[rip+0xc487bd]        # 2e37fa4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2384>
    0x21ef7e7: ret
    */
    throw "TODO: reconstruct 0x21ef7e0";
}
// XP2 pending 0x21ef7f0
const char * GameCore::Definition::CivicRandomCostCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21ef7f0: lea    rax,[rip+0xc487d3]        # 2e37fca <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x23aa>
    0x21ef7f7: ret
    */
    throw "TODO: reconstruct 0x21ef7f0";
}
#endif // XP2 scaffold
