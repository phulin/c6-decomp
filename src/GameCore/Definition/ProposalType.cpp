#include "GameCore/Definition/ProposalType.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2207660
void ProposalType::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x2207680
void ProposalType::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x22076a0
void ProposalType::SetProposalType(const char* proposalType) {
    if (proposalType) m_ProposalType = proposalType;
    else m_ProposalType.reset();
    m_ProposalTypeHash = proposalType ? c6::initialization::MakeHash(proposalType) : 0;
}

// Linux XP2 RVA 0x22440e0
ProposalType::ProposalType() = default;

// Linux XP2 RVA 0x227efa0
// Linux XP2 RVA 0x227efe0
ProposalType::~ProposalType() = default;

// XP2 pending 0x231d760
void ProposalType::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d760: push   r14
    0x231d762: push   rbx
    0x231d763: push   rax
    0x231d764: mov    r14,rsi
    0x231d767: mov    rbx,rdi
    0x231d76a: call   1e36710 <GameCore::Definition::ProposalType::GetTypeName() const@plt>
    0x231d76f: mov    rdi,rbx
    0x231d772: mov    rsi,r14
    0x231d775: mov    rdx,rax
    0x231d778: add    rsp,0x8
    0x231d77c: pop    rbx
    0x231d77d: pop    r14
    0x231d77f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231d760);
}

// Linux XP2 RVA 0x231d790
const char* ProposalType::GetTypeName() const {
    return m_ProposalType ? m_ProposalType->c_str() : nullptr;
}

} // namespace GameCore::Definition
