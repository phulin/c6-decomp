#include "GameCore/Definition/StartBiasRiver.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217e80
void StartBiasRiver::SetCivilizationType(const char* civilizationType) {
    m_CivilizationType = civilizationType ? civilizationType : "";
    m_CivilizationTypeHash = civilizationType ? c6::initialization::MakeHash(civilizationType) : 0;
}

// Linux XP2 RVA 0x226ea10
StartBiasRiver::StartBiasRiver() = default;

// Linux XP2 RVA 0x22804f0
// Linux XP2 RVA 0x2280520
StartBiasRiver::~StartBiasRiver() = default;

// XP2 pending 0x231e4b0
void StartBiasRiver::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231e4b0: push   r14
    0x231e4b2: push   rbx
    0x231e4b3: push   rax
    0x231e4b4: mov    r14,rsi
    0x231e4b7: mov    rbx,rdi
    0x231e4ba: call   1e33f20 <GameCore::Definition::StartBiasRiver::GetTypeName() const@plt>
    0x231e4bf: mov    rdi,rbx
    0x231e4c2: mov    rsi,r14
    0x231e4c5: mov    rdx,rax
    0x231e4c8: add    rsp,0x8
    0x231e4cc: pop    rbx
    0x231e4cd: pop    r14
    0x231e4cf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231e4b0);
}

// Linux XP2 RVA 0x231e4e0
const char* StartBiasRiver::GetTypeName() const {
    return m_CivilizationType.c_str();
}

} // namespace GameCore::Definition
