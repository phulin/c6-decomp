#include "GameCore/Player/TreeManagement.hpp"

namespace GameCore::Player {

// XP2 pending 0x2ba0a40
AutoVariableString TreeManagement::toString() const {
    /* XP2 assembly
    0x2ba0a40: push   r14
    0x2ba0a42: push   rbx
    0x2ba0a43: push   rax
    0x2ba0a44: mov    r14,rsi
    0x2ba0a47: mov    rbx,rdi
    0x2ba0a4a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ba0a4f: mov    esi,0x20
    0x2ba0a54: mov    rdi,rbx
    0x2ba0a57: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2ba0a5c: mov    ecx,DWORD PTR [r14+0x18]
    0x2ba0a60: mov    edx,DWORD PTR [r14+0x1c]
    0x2ba0a64: lea    rsi,[rip+0x3c903d]        # 2f69aa8 <Serialization::CurrentVersion+0x4>
    0x2ba0a6b: xor    eax,eax
    0x2ba0a6d: mov    rdi,rbx
    0x2ba0a70: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2ba0a75: mov    rax,rbx
    0x2ba0a78: add    rsp,0x8
    0x2ba0a7c: pop    rbx
    0x2ba0a7d: pop    r14
    0x2ba0a7f: ret
    0x2ba0a80: mov    r14,rax
    0x2ba0a83: mov    rdi,rbx
    0x2ba0a86: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2ba0a8b: mov    rdi,r14
    0x2ba0a8e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2ba0a40);
}

// Linux XP2 RVA 0x2ba0aa0
TreeManagement::TreeManagement() : m_maxDepth(0), m_currentDepth(0) {}

// Linux XP2 RVA 0x2ba0ac0
TreeManagement::~TreeManagement() = default;

// Linux XP2 RVA 0x2ba0ad0
void TreeManagement::CompleteItem(int item) {
    m_currentDepth = std::max(m_currentDepth, m_treeDepth[item]);
}

// Linux XP2 RVA 0x2ba0af0
int TreeManagement::GetPercentThroughTree() const {
    if (!m_maxDepth) return 0;
    const int scaled = static_cast<int>(static_cast<unsigned int>(m_currentDepth) * 100u);
    return scaled / m_maxDepth;
}

} // namespace GameCore::Player
