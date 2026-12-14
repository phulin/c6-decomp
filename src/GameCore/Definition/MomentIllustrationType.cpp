#include "GameCore/Definition/MomentIllustrationType.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203300
void MomentIllustrationType::SetMomentIllustrationType(const char* momentIllustrationType) {
    m_MomentIllustrationType = momentIllustrationType ? momentIllustrationType : "";
    m_MomentIllustrationTypeHash = momentIllustrationType ? c6::initialization::MakeHash(momentIllustrationType) : 0;
}

// Linux XP2 RVA 0x223f430
MomentIllustrationType::MomentIllustrationType() = default;

// Linux XP2 RVA 0x227e0e0
// Linux XP2 RVA 0x227e110
MomentIllustrationType::~MomentIllustrationType() = default;

// XP2 pending 0x231d030
void MomentIllustrationType::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d030: push   r14
    0x231d032: push   rbx
    0x231d033: push   rax
    0x231d034: mov    r14,rsi
    0x231d037: mov    rbx,rdi
    0x231d03a: call   1ebdf40 <GameCore::Definition::MomentIllustrationType::GetTypeName() const@plt>
    0x231d03f: mov    rdi,rbx
    0x231d042: mov    rsi,r14
    0x231d045: mov    rdx,rax
    0x231d048: add    rsp,0x8
    0x231d04c: pop    rbx
    0x231d04d: pop    r14
    0x231d04f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231d030);
}

// Linux XP2 RVA 0x231d060
const char* MomentIllustrationType::GetTypeName() const {
    return m_MomentIllustrationType.c_str();
}

} // namespace GameCore::Definition
