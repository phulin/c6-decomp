#include "xp2/GameCore/Definition/BehaviorTree.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21eaef0
void BehaviorTree::SetTreeName(const char * treeName) {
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
    xp2::unimplemented(0x21eaef0);
}

// XP2 pending 0x2222d90
BehaviorTree::BehaviorTree() {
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
    xp2::unimplemented(0x2222d90);
}

// XP2 pending 0x2222de0
void BehaviorTree::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2222de0: mov    DWORD PTR [rdi+0x10],esi
    0x2222de3: ret
    */
    xp2::unimplemented(0x2222de0);
}

// XP2 pending 0x2278b40
// XP2 pending 0x2278b70
BehaviorTree::~BehaviorTree() {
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
    /* XP2 assembly
    0x2278b70: push   rbx
    0x2278b71: mov    rbx,rdi
    0x2278b74: call   1f2f5e0 <GameCore::Definition::BehaviorTree::~BehaviorTree()@plt>
    0x2278b79: mov    rdi,rbx
    0x2278b7c: pop    rbx
    0x2278b7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2278b40);
}

// XP2 pending 0x2283d30
int32_t BehaviorTree::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2283d30: mov    eax,DWORD PTR [rdi+0x10]
    0x2283d33: ret
    */
    xp2::unimplemented(0x2283d30);
}

// XP2 pending 0x2283fb0
void BehaviorTree::SetTriggerCollection(GameCore::Definition::TriggeredBehaviorTreeReferenceCollection && triggerCollection) {
    /* XP2 assembly
    0x2283fb0: add    rdi,0x28
    0x2283fb4: jmp    1fa8100 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TriggeredBehaviorTree>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TriggeredBehaviorTree>&&)@plt>
    */
    xp2::unimplemented(0x2283fb0);
}

// XP2 pending 0x22ae560
void BehaviorTree::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22ae560: mov    DWORD PTR [rdi+0x14],esi
    0x22ae563: ret
    */
    xp2::unimplemented(0x22ae560);
}

// XP2 pending 0x231ae60
void BehaviorTree::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231ae60: ret
    */
    xp2::unimplemented(0x231ae60);
}

// XP2 pending 0x26e22a0
uint32_t BehaviorTree::GetCollectionIndex() const {
    /* XP2 assembly
    0x26e22a0: mov    eax,DWORD PTR [rdi+0x14]
    0x26e22a3: ret
    */
    xp2::unimplemented(0x26e22a0);
}

// XP2 pending 0x26e22b0
const char * BehaviorTree::GetTreeName() const {
    /* XP2 assembly
    0x26e22b0: add    rdi,0x20
    0x26e22b4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26e22b0);
}

// XP2 pending 0x26e38f0
uint32_t BehaviorTree::GetTreeNameHash() const {
    /* XP2 assembly
    0x26e38f0: mov    eax,DWORD PTR [rdi+0x18]
    0x26e38f3: ret
    */
    xp2::unimplemented(0x26e38f0);
}

} // namespace xp2::GameCore::Definition
