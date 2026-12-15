#include "GameCore/Quests/QuestData.hpp"

namespace GameCore::Quests {

// Linux XP2 RVA 0x2c9aa60
QuestData::QuestData() : QuestData(0, -1, -1, -1, -1, -1, -1, -1, -1) {}

QuestData::QuestData(int state, int client, int actor, int type, int id, int started,
                     int completed, int primary, int secondary)
    : m_eState(QuestStates(state)), m_eClient(PlayerTypes(client)), m_eActor(PlayerTypes(actor)),
      m_eType(QuestTypes(type)), m_iID(id), m_iTurnStarted(started), m_iTurnCompleted(completed),
      m_iPrimaryParameter(primary), m_iSecondaryParameter(secondary) {}

// XP2 pending 0x2c9aa80
AutoVariableString QuestData::toString() const {
    /* XP2 assembly
    0x2c9aa80: push   r15
    0x2c9aa82: push   r14
    0x2c9aa84: push   r12
    0x2c9aa86: push   rbx
    0x2c9aa87: push   rax
    0x2c9aa88: mov    rbx,rsi
    0x2c9aa8b: mov    r14,rdi
    0x2c9aa8e: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2c9aa93: mov    esi,0x100
    0x2c9aa98: mov    rdi,r14
    0x2c9aa9b: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2c9aaa0: mov    edx,DWORD PTR [rbx]
    0x2c9aaa2: mov    ecx,DWORD PTR [rbx+0x4]
    0x2c9aaa5: mov    r8d,DWORD PTR [rbx+0x8]
    0x2c9aaa9: mov    r9d,DWORD PTR [rbx+0xc]
    0x2c9aaad: mov    r10d,DWORD PTR [rbx+0x10]
    0x2c9aab1: mov    r11d,DWORD PTR [rbx+0x14]
    0x2c9aab5: mov    r15d,DWORD PTR [rbx+0x18]
    0x2c9aab9: mov    r12d,DWORD PTR [rbx+0x1c]
    0x2c9aabd: mov    ebx,DWORD PTR [rbx+0x20]
    0x2c9aac0: sub    rsp,0x8
    0x2c9aac4: lea    rsi,[rip+0x2de749]        # 2f79214 <Serialization::CurrentVersion+0x4>
    0x2c9aacb: mov    eax,0x0
    0x2c9aad0: mov    rdi,r14
    0x2c9aad3: push   rbx
    0x2c9aad4: push   r12
    0x2c9aad6: push   r15
    0x2c9aad8: push   r11
    0x2c9aada: push   r10
    0x2c9aadc: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2c9aae1: add    rsp,0x30
    0x2c9aae5: mov    rax,r14
    0x2c9aae8: add    rsp,0x8
    0x2c9aaec: pop    rbx
    0x2c9aaed: pop    r12
    0x2c9aaef: pop    r14
    0x2c9aaf1: pop    r15
    0x2c9aaf3: ret
    0x2c9aaf4: mov    rbx,rax
    0x2c9aaf7: mov    rdi,r14
    0x2c9aafa: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2c9aaff: mov    rdi,rbx
    0x2c9ab02: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c9aa80);
}

} // namespace GameCore::Quests
