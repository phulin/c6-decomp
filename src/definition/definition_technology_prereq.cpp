
#if 0 // XP2 scaffold
// GameCore::Definition::TechnologyPrereq
// XP2 pending 0x2280be0
GameCore::Definition::TechnologyPrereq::~TechnologyPrereq() {
    /* XP2 assembly
    0x2280be0: push   rbx
    0x2280be1: mov    rbx,rdi
    0x2280be4: mov    rax,QWORD PTR [rip+0x189660d]        # 3b171f8 <vtable for GameCore::Definition::TechnologyPrereq+0xef750>
    0x2280beb: add    rax,0x10
    0x2280bef: mov    QWORD PTR [rbx],rax
    0x2280bf2: lea    rdi,[rbx+0x20]
    0x2280bf6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280bfb: lea    rdi,[rbx+0x18]
    0x2280bff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280c04: mov    rdi,rbx
    0x2280c07: pop    rbx
    0x2280c08: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2280be0";
}
// XP2 pending 0x2280c10
GameCore::Definition::TechnologyPrereq::~TechnologyPrereq() {
    /* XP2 assembly
    0x2280c10: push   rbx
    0x2280c11: mov    rbx,rdi
    0x2280c14: call   1f27fc0 <GameCore::Definition::TechnologyPrereq::~TechnologyPrereq()@plt>
    0x2280c19: mov    rdi,rbx
    0x2280c1c: pop    rbx
    0x2280c1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2280c10";
}
// XP2 pending 0x2322440
int32 GameCore::Definition::TechnologyPrereq::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2322440: mov    eax,DWORD PTR [rdi+0x10]
    0x2322443: ret
    */
    throw "TODO: reconstruct 0x2322440";
}
// XP2 pending 0x230ae90
void GameCore::Definition::TechnologyPrereq::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x230ae90: mov    DWORD PTR [rdi+0x14],esi
    0x230ae93: ret
    */
    throw "TODO: reconstruct 0x230ae90";
}
// XP2 pending 0x23227a0
void GameCore::Definition::TechnologyPrereq::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x23227a0: mov    QWORD PTR [rdi+0x28],rsi
    0x23227a4: ret
    */
    throw "TODO: reconstruct 0x23227a0";
}
// XP2 pending 0x23227d0
void GameCore::Definition::TechnologyPrereq::SetTechnologyReference(const GameCore::Definition::Technology * technologyReference) {
    /* XP2 assembly
    0x23227d0: mov    QWORD PTR [rdi+0x30],rsi
    0x23227d4: ret
    */
    throw "TODO: reconstruct 0x23227d0";
}
// XP2 pending 0x231e920
void GameCore::Definition::TechnologyPrereq::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231e920: ret
    */
    throw "TODO: reconstruct 0x231e920";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TechnologyPrereqPrereqTechReferencePropertyBuilder
// XP2 pending 0x2322780
const char * GameCore::Definition::TechnologyPrereqPrereqTechReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2322780: lea    rax,[rip+0xb343fa]        # 2e56b81 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x20f61>
    0x2322787: ret
    */
    throw "TODO: reconstruct 0x2322780";
}
// XP2 pending 0x2322790
void GameCore::Definition::TechnologyPrereqPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::TechnologyPrereq * technologyPrereq, const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x2322790: jmp    1f330d0 <GameCore::Definition::TechnologyPrereq::SetPrereqTechReference(GameCore::Definition::Technology const*)@plt>
    */
    throw "TODO: reconstruct 0x2322790";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TechnologyPrereqTechnologyReferencePropertyBuilder
// XP2 pending 0x23227b0
const char * GameCore::Definition::TechnologyPrereqTechnologyReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23227b0: lea    rax,[rip+0xb3446b]        # 2e56c22 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x21002>
    0x23227b7: ret
    */
    throw "TODO: reconstruct 0x23227b0";
}
// XP2 pending 0x23227c0
void GameCore::Definition::TechnologyPrereqTechnologyReferencePropertyBuilder::AssignProperty(GameCore::Definition::TechnologyPrereq * technologyPrereq, const GameCore::Definition::Technology * technologyReference) {
    /* XP2 assembly
    0x23227c0: jmp    1f81160 <GameCore::Definition::TechnologyPrereq::SetTechnologyReference(GameCore::Definition::Technology const*)@plt>
    */
    throw "TODO: reconstruct 0x23227c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TechnologyPrereqCollectionBuilder
// XP2 pending 0x22199c0
const char * GameCore::Definition::TechnologyPrereqCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22199c0: lea    rax,[rip+0xc286f2]        # 2e420b9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc499>
    0x22199c7: ret
    */
    throw "TODO: reconstruct 0x22199c0";
}
// XP2 pending 0x22199d0
const char * GameCore::Definition::TechnologyPrereqCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22199d0: lea    rax,[rip+0xc28709]        # 2e420e0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc4c0>
    0x22199d7: ret
    */
    throw "TODO: reconstruct 0x22199d0";
}
#endif // XP2 scaffold
