#include "GameCore/Definition/SavingType.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2216ec0
void SavingType::SetSavingType(const char* savingType) {
    m_SavingType = savingType ? savingType : "";
    m_SavingTypeHash = savingType ? c6::initialization::MakeHash(savingType) : 0;
}

// Linux XP2 RVA 0x226dbc0
SavingType::SavingType() = default;

// Linux XP2 RVA 0x2280170
// Linux XP2 RVA 0x22801a0
SavingType::~SavingType() = default;

// XP2 pending 0x231e1c0
void SavingType::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231e1c0: push   r14
    0x231e1c2: push   rbx
    0x231e1c3: push   rax
    0x231e1c4: mov    r14,rsi
    0x231e1c7: mov    rbx,rdi
    0x231e1ca: call   1ecb380 <GameCore::Definition::SavingType::GetTypeName() const@plt>
    0x231e1cf: mov    rdi,rbx
    0x231e1d2: mov    rsi,r14
    0x231e1d5: mov    rdx,rax
    0x231e1d8: add    rsp,0x8
    0x231e1dc: pop    rbx
    0x231e1dd: pop    r14
    0x231e1df: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231e1c0);
}

// Linux XP2 RVA 0x231e1f0
const char* SavingType::GetTypeName() const {
    return m_SavingType.c_str();
}

} // namespace GameCore::Definition
