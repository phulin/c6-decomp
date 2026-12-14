#include "GameCore/Definition/ProposalBlocker.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2207540
void ProposalBlocker::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x2207560
void ProposalBlocker::SetProposalBlockerType(const char* proposalBlockerType) {
    m_ProposalBlockerType = proposalBlockerType ? proposalBlockerType : "";
    m_ProposalBlockerTypeHash = proposalBlockerType ? c6::initialization::MakeHash(proposalBlockerType) : 0;
}

// Linux XP2 RVA 0x2244070
ProposalBlocker::ProposalBlocker() = default;

// Linux XP2 RVA 0x227ef50
// Linux XP2 RVA 0x227ef80
ProposalBlocker::~ProposalBlocker() = default;

// XP2 pending 0x231d700
void ProposalBlocker::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d700: push   r14
    0x231d702: push   rbx
    0x231d703: push   rax
    0x231d704: mov    r14,rsi
    0x231d707: mov    rbx,rdi
    0x231d70a: call   1e76230 <GameCore::Definition::ProposalBlocker::GetTypeName() const@plt>
    0x231d70f: mov    rdi,rbx
    0x231d712: mov    rsi,r14
    0x231d715: mov    rdx,rax
    0x231d718: add    rsp,0x8
    0x231d71c: pop    rbx
    0x231d71d: pop    r14
    0x231d71f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231d700);
}

// Linux XP2 RVA 0x231d730
const char* ProposalBlocker::GetTypeName() const {
    return m_ProposalBlockerType.c_str();
}

} // namespace GameCore::Definition
