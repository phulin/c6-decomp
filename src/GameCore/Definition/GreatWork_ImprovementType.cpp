#include "GameCore/Definition/GreatWork_ImprovementType.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fdd20
void GreatWork_ImprovementType::SetGreatWorkType(const char* greatWorkType) {
    m_GreatWorkType = greatWorkType ? greatWorkType : "";
    m_GreatWorkTypeHash = greatWorkType ? c6::initialization::MakeHash(greatWorkType) : 0;
}

// Linux XP2 RVA 0x21fdd60
void GreatWork_ImprovementType::SetImprovementType(const char* improvementType) {
    if (improvementType) m_ImprovementType = improvementType;
    else m_ImprovementType.reset();
    m_ImprovementTypeHash = improvementType ? c6::initialization::MakeHash(improvementType) : 0;
}

// Linux XP2 RVA 0x21fdde0
void GreatWork_ImprovementType::SetResourceType(const char* resourceType) {
    if (resourceType) m_ResourceType = resourceType;
    else m_ResourceType.reset();
    m_ResourceTypeHash = resourceType ? c6::initialization::MakeHash(resourceType) : 0;
}

// Linux XP2 RVA 0x22392d0
GreatWork_ImprovementType::GreatWork_ImprovementType() = default;

// Linux XP2 RVA 0x227cf90
// Linux XP2 RVA 0x227cfd0
GreatWork_ImprovementType::~GreatWork_ImprovementType() = default;

// XP2 pending 0x231c7a0
void GreatWork_ImprovementType::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c7a0: push   r14
    0x231c7a2: push   rbx
    0x231c7a3: push   rax
    0x231c7a4: mov    r14,rsi
    0x231c7a7: mov    rbx,rdi
    0x231c7aa: call   1e86a20 <GameCore::Definition::GreatWork_ImprovementType::GetTypeName() const@plt>
    0x231c7af: mov    rdi,rbx
    0x231c7b2: mov    rsi,r14
    0x231c7b5: mov    rdx,rax
    0x231c7b8: add    rsp,0x8
    0x231c7bc: pop    rbx
    0x231c7bd: pop    r14
    0x231c7bf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231c7a0);
}

// Linux XP2 RVA 0x231c7d0
const char* GreatWork_ImprovementType::GetTypeName() const {
    return m_GreatWorkType.c_str();
}

} // namespace GameCore::Definition
