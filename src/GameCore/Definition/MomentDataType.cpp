#include "GameCore/Definition/MomentDataType.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203030
void MomentDataType::SetMomentDataType(const char* momentDataType) {
    m_MomentDataType = momentDataType ? momentDataType : "";
    m_MomentDataTypeHash = momentDataType ? c6::initialization::MakeHash(momentDataType) : 0;
}

// Linux XP2 RVA 0x223f320
MomentDataType::MomentDataType() = default;

// Linux XP2 RVA 0x227e030
// Linux XP2 RVA 0x227e060
MomentDataType::~MomentDataType() = default;

// XP2 pending 0x231cfa0
void MomentDataType::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231cfa0: push   r14
    0x231cfa2: push   rbx
    0x231cfa3: push   rax
    0x231cfa4: mov    r14,rsi
    0x231cfa7: mov    rbx,rdi
    0x231cfaa: call   1f52680 <GameCore::Definition::MomentDataType::GetTypeName() const@plt>
    0x231cfaf: mov    rdi,rbx
    0x231cfb2: mov    rsi,r14
    0x231cfb5: mov    rdx,rax
    0x231cfb8: add    rsp,0x8
    0x231cfbc: pop    rbx
    0x231cfbd: pop    r14
    0x231cfbf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231cfa0);
}

// Linux XP2 RVA 0x231cfd0
const char* MomentDataType::GetTypeName() const {
    return m_MomentDataType.c_str();
}

} // namespace GameCore::Definition
