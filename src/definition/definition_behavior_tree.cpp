
#if 0 // XP2 scaffold
// GameCore::Definition::BehaviorTree
// XP2 pending 0x2222d90
GameCore::Definition::BehaviorTree::BehaviorTree() {
    /* XP2 assembly
    0x2222d90: push   r14
    0x2222d92: push   rbx
    0x2222d93: push   rax
    0x2222d94: mov    rbx,rdi
    0x2222d97: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2222d9c: mov    rax,QWORD PTR [rip+0x18e40d5]        # 3b06e78 <vtable for GameCore::Definition::BehaviorTree+0xe3510>
    0x2222da3: add    rax,0x10
    0x2222da7: mov    QWORD PTR [rbx],rax
    0x2222daa: lea    rdi,[rbx+0x20]
    0x2222dae: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2222db3: add    rbx,0x28
    0x2222db7: mov    rdi,rbx
    0x2222dba: add    rsp,0x8
    0x2222dbe: pop    rbx
    0x2222dbf: pop    r14
    0x2222dc1: jmp    1e3bf30 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TriggeredBehaviorTree>::DefinitionReferenceCollection()@plt>
    0x2222dc6: mov    r14,rax
    0x2222dc9: mov    rdi,rbx
    0x2222dcc: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2222dd1: mov    rdi,r14
    0x2222dd4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2222d90";
}
// XP2 pending 0x2278b40
GameCore::Definition::BehaviorTree::~BehaviorTree() {
    /* XP2 assembly
    0x2278b40: push   rbx
    0x2278b41: mov    rbx,rdi
    0x2278b44: mov    rax,QWORD PTR [rip+0x188e32d]        # 3b06e78 <vtable for GameCore::Definition::BehaviorTree+0xe3510>
    0x2278b4b: add    rax,0x10
    0x2278b4f: mov    QWORD PTR [rbx],rax
    0x2278b52: lea    rdi,[rbx+0x28]
    0x2278b56: call   1e6ad80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TriggeredBehaviorTree>::~DefinitionReferenceCollection()@plt>
    0x2278b5b: lea    rdi,[rbx+0x20]
    0x2278b5f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278b64: mov    rdi,rbx
    0x2278b67: pop    rbx
    0x2278b68: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2278b40";
}
// XP2 pending 0x2278b70
GameCore::Definition::BehaviorTree::~BehaviorTree() {
    /* XP2 assembly
    0x2278b70: push   rbx
    0x2278b71: mov    rbx,rdi
    0x2278b74: call   1f2f5e0 <GameCore::Definition::BehaviorTree::~BehaviorTree()@plt>
    0x2278b79: mov    rdi,rbx
    0x2278b7c: pop    rbx
    0x2278b7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2278b70";
}
// XP2 pending 0x2283d30
int32 GameCore::Definition::BehaviorTree::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2283d30: mov    eax,DWORD PTR [rdi+0x10]
    0x2283d33: ret
    */
    throw "TODO: reconstruct 0x2283d30";
}
// XP2 pending 0x2222de0
void GameCore::Definition::BehaviorTree::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2222de0: mov    DWORD PTR [rdi+0x10],esi
    0x2222de3: ret
    */
    throw "TODO: reconstruct 0x2222de0";
}
// XP2 pending 0x26e22a0
uint32 GameCore::Definition::BehaviorTree::GetCollectionIndex() const {
    /* XP2 assembly
    0x26e22a0: mov    eax,DWORD PTR [rdi+0x14]
    0x26e22a3: ret
    */
    throw "TODO: reconstruct 0x26e22a0";
}
// XP2 pending 0x22ae560
void GameCore::Definition::BehaviorTree::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22ae560: mov    DWORD PTR [rdi+0x14],esi
    0x22ae563: ret
    */
    throw "TODO: reconstruct 0x22ae560";
}
// XP2 pending 0x26e22b0
const char * GameCore::Definition::BehaviorTree::GetTreeName() const {
    /* XP2 assembly
    0x26e22b0: add    rdi,0x20
    0x26e22b4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26e22b0";
}
// XP2 pending 0x26e38f0
uint32 GameCore::Definition::BehaviorTree::GetTreeNameHash() const {
    /* XP2 assembly
    0x26e38f0: mov    eax,DWORD PTR [rdi+0x18]
    0x26e38f3: ret
    */
    throw "TODO: reconstruct 0x26e38f0";
}
// XP2 pending 0x21eaef0
void GameCore::Definition::BehaviorTree::SetTreeName(const char * treeName) {
    /* XP2 assembly
    0x21eaef0: push   r14
    0x21eaef2: push   rbx
    0x21eaef3: push   rax
    0x21eaef4: mov    rbx,rsi
    0x21eaef7: mov    r14,rdi
    0x21eaefa: lea    rdi,[r14+0x20]
    0x21eaefe: test   rbx,rbx
    0x21eaf01: je     21eaf15
    0x21eaf03: mov    rsi,rbx
    0x21eaf06: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21eaf0b: mov    rdi,rbx
    0x21eaf0e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21eaf13: jmp    21eaf1c
    0x21eaf15: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21eaf1a: xor    eax,eax
    0x21eaf1c: mov    DWORD PTR [r14+0x18],eax
    0x21eaf20: add    rsp,0x8
    0x21eaf24: pop    rbx
    0x21eaf25: pop    r14
    0x21eaf27: ret
    */
    throw "TODO: reconstruct 0x21eaef0";
}
// XP2 pending 0x2283fb0
void GameCore::Definition::BehaviorTree::SetTriggerCollection(GameCore::Definition::TriggeredBehaviorTreeReferenceCollection && triggerCollection) {
    /* XP2 assembly
    0x2283fb0: add    rdi,0x28
    0x2283fb4: jmp    1fa8100 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TriggeredBehaviorTree>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TriggeredBehaviorTree>&&)@plt>
    */
    throw "TODO: reconstruct 0x2283fb0";
}
// XP2 pending 0x231ae60
void GameCore::Definition::BehaviorTree::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231ae60: ret
    */
    throw "TODO: reconstruct 0x231ae60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BehaviorTreeCollectionBuilder
// XP2 pending 0x21eaf30
GameCore::Definition::BehaviorTree * GameCore::Definition::BehaviorTreeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21eaf30: push   r14
    0x21eaf32: push   rbx
    0x21eaf33: push   rax
    0x21eaf34: mov    r14,rdi
    0x21eaf37: mov    edi,0x40
    0x21eaf3c: call   1e72570 <operator new(unsigned long)@plt>
    0x21eaf41: mov    rbx,rax
    0x21eaf44: xorps  xmm0,xmm0
    0x21eaf47: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21eaf4b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21eaf4f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21eaf53: movaps XMMWORD PTR [rbx],xmm0
    0x21eaf56: mov    rdi,rbx
    0x21eaf59: call   1f0c770 <GameCore::Definition::BehaviorTree::BehaviorTree()@plt>
    0x21eaf5e: mov    rax,QWORD PTR [r14]
    0x21eaf61: xor    esi,esi
    0x21eaf63: mov    rdi,r14
    0x21eaf66: call   QWORD PTR [rax+0xf8]
    0x21eaf6c: mov    rdi,rbx
    0x21eaf6f: mov    esi,eax
    0x21eaf71: call   1e875e0 <GameCore::Definition::BehaviorTree::SetDatabaseRowId(int)@plt>
    0x21eaf76: mov    rax,QWORD PTR [r14]
    0x21eaf79: mov    esi,0x1
    0x21eaf7e: mov    rdi,r14
    0x21eaf81: call   QWORD PTR [rax+0xe8]
    0x21eaf87: mov    rdi,rbx
    0x21eaf8a: mov    rsi,rax
    0x21eaf8d: call   1ea0640 <GameCore::Definition::BehaviorTree::SetTreeName(char const*)@plt>
    0x21eaf92: mov    rax,rbx
    0x21eaf95: add    rsp,0x8
    0x21eaf99: pop    rbx
    0x21eaf9a: pop    r14
    0x21eaf9c: ret
    0x21eaf9d: mov    r14,rax
    0x21eafa0: mov    rdi,rbx
    0x21eafa3: call   1e79f60 <operator delete(void*)@plt>
    0x21eafa8: mov    rdi,r14
    0x21eafab: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21eaf30";
}
// XP2 pending 0x21eafb0
const char * GameCore::Definition::BehaviorTreeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21eafb0: lea    rax,[rip+0xc4bc59]        # 2e36c10 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xff0>
    0x21eafb7: ret
    */
    throw "TODO: reconstruct 0x21eafb0";
}
// XP2 pending 0x21eafc0
const char * GameCore::Definition::BehaviorTreeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21eafc0: lea    rax,[rip+0xc4bc6c]        # 2e36c33 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1013>
    0x21eafc7: ret
    */
    throw "TODO: reconstruct 0x21eafc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BehaviorTreeTriggerCollectionPropertyBuilder
// XP2 pending 0x2283d00
const char * GameCore::Definition::BehaviorTreeTriggerCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2283d00: lea    rax,[rip+0xbc1426]        # 2e4512d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xf50d>
    0x2283d07: ret
    */
    throw "TODO: reconstruct 0x2283d00";
}
// XP2 pending 0x2283d70
void GameCore::Definition::BehaviorTreeTriggerCollectionPropertyBuilder::AssignProperty(GameCore::Definition::BehaviorTree * behaviorTree, GameCore::Definition::TriggeredBehaviorTreeReferenceCollection && triggerCollection) {
    /* XP2 assembly
    0x2283d70: jmp    1f02fa0 <GameCore::Definition::BehaviorTree::SetTriggerCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TriggeredBehaviorTree>&&)@plt>
    */
    throw "TODO: reconstruct 0x2283d70";
}
#endif // XP2 scaffold
