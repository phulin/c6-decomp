#include "GameCore/Definition/BehaviorTree.hpp"

namespace GameCore::Definition {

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

// Linux XP2 RVA 0x2222d90
BehaviorTree::BehaviorTree() = default;

// Linux XP2 RVA 0x2278b40
// Linux XP2 RVA 0x2278b70
BehaviorTree::~BehaviorTree() = default;

// XP2 pending 0x231ae60
void BehaviorTree::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231ae60: ret
    */
    xp2::unimplemented(0x231ae60);
}

// XP2 pending 0x26e22b0
const char * BehaviorTree::GetTreeName() const {
    /* XP2 assembly
    0x26e22b0: add    rdi,0x20
    0x26e22b4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26e22b0);
}

} // namespace GameCore::Definition
