#include "GameCore/Definition/belief_class.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eb1b0
void BeliefClass::SetBeliefClassType(const char* beliefClassType) {
    m_BeliefClassType = beliefClassType ? beliefClassType : "";
    m_BeliefClassTypeHash = beliefClassType ? c6::initialization::MakeHash(beliefClassType) : 0;
}

// Linux XP2 RVA 0x21eb1f0
void BeliefClass::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x22230c0
BeliefClass::BeliefClass() = default;

// Linux XP2 RVA 0x2278c20
// Linux XP2 RVA 0x2278c50
BeliefClass::~BeliefClass() = default;

// XP2 pending 0x231aed0
void BeliefClass::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231aed0: push   r14
    0x231aed2: push   rbx
    0x231aed3: push   rax
    0x231aed4: mov    r14,rsi
    0x231aed7: mov    rbx,rdi
    0x231aeda: call   1e5b050 <GameCore::Definition::BeliefClass::GetTypeName() const@plt>
    0x231aedf: mov    rdi,rbx
    0x231aee2: mov    rsi,r14
    0x231aee5: mov    rdx,rax
    0x231aee8: add    rsp,0x8
    0x231aeec: pop    rbx
    0x231aeed: pop    r14
    0x231aeef: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231aed0);
}

// Linux XP2 RVA 0x231af00
const char* BeliefClass::GetTypeName() const {
    return m_BeliefClassType.c_str();
}

} // namespace GameCore::Definition
