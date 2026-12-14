#include "GameCore/Definition/VotingBlocker.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221f210
void VotingBlocker::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x221f230
void VotingBlocker::SetVotingBlockerType(const char* votingBlockerType) {
    m_VotingBlockerType = votingBlockerType ? votingBlockerType : "";
    m_VotingBlockerTypeHash = votingBlockerType ? c6::initialization::MakeHash(votingBlockerType) : 0;
}

// Linux XP2 RVA 0x2277840
VotingBlocker::VotingBlocker() = default;

// Linux XP2 RVA 0x2281d50
// Linux XP2 RVA 0x2281d80
VotingBlocker::~VotingBlocker() = default;

// XP2 pending 0x231f380
void VotingBlocker::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231f380: push   r14
    0x231f382: push   rbx
    0x231f383: push   rax
    0x231f384: mov    r14,rsi
    0x231f387: mov    rbx,rdi
    0x231f38a: call   1f861b0 <GameCore::Definition::VotingBlocker::GetTypeName() const@plt>
    0x231f38f: mov    rdi,rbx
    0x231f392: mov    rsi,r14
    0x231f395: mov    rdx,rax
    0x231f398: add    rsp,0x8
    0x231f39c: pop    rbx
    0x231f39d: pop    r14
    0x231f39f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231f380);
}

// Linux XP2 RVA 0x231f3b0
const char* VotingBlocker::GetTypeName() const {
    return m_VotingBlockerType.c_str();
}

} // namespace GameCore::Definition
