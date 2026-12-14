#include "GameCore/Definition/UnitAiType.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221c640
void UnitAiType::SetAiType(const char* aiType) {
    m_AiType = aiType ? aiType : "";
    m_AiTypeHash = aiType ? c6::initialization::MakeHash(aiType) : 0;
}

// Linux XP2 RVA 0x22755f0
UnitAiType::UnitAiType() = default;

// Linux XP2 RVA 0x2281580
// Linux XP2 RVA 0x22815b0
UnitAiType::~UnitAiType() = default;

// XP2 pending 0x231ef20
void UnitAiType::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ef20: push   r14
    0x231ef22: push   rbx
    0x231ef23: push   rax
    0x231ef24: mov    r14,rsi
    0x231ef27: mov    rbx,rdi
    0x231ef2a: call   1e425f0 <GameCore::Definition::UnitAiType::GetTypeName() const@plt>
    0x231ef2f: mov    rdi,rbx
    0x231ef32: mov    rsi,r14
    0x231ef35: mov    rdx,rax
    0x231ef38: add    rsp,0x8
    0x231ef3c: pop    rbx
    0x231ef3d: pop    r14
    0x231ef3f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231ef20);
}

// Linux XP2 RVA 0x231ef50
const char* UnitAiType::GetTypeName() const {
    return m_AiType.c_str();
}

} // namespace GameCore::Definition
