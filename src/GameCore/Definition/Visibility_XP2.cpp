#include "GameCore/Definition/Visibility_XP2.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221f0f0
void Visibility_XP2::SetVisibilityType(const char* visibilityType) {
    m_VisibilityType = visibilityType ? visibilityType : "";
    m_VisibilityTypeHash = visibilityType ? c6::initialization::MakeHash(visibilityType) : 0;
}

// Linux XP2 RVA 0x22777d0
Visibility_XP2::Visibility_XP2() = default;

// Linux XP2 RVA 0x2281d00
// Linux XP2 RVA 0x2281d30
Visibility_XP2::~Visibility_XP2() = default;

// XP2 pending 0x231f320
void Visibility_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231f320: push   r14
    0x231f322: push   rbx
    0x231f323: push   rax
    0x231f324: mov    r14,rsi
    0x231f327: mov    rbx,rdi
    0x231f32a: call   1e6bc90 <GameCore::Definition::Visibility_XP2::GetTypeName() const@plt>
    0x231f32f: mov    rdi,rbx
    0x231f332: mov    rsi,r14
    0x231f335: mov    rdx,rax
    0x231f338: add    rsp,0x8
    0x231f33c: pop    rbx
    0x231f33d: pop    r14
    0x231f33f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231f320);
}

// Linux XP2 RVA 0x231f350
const char* Visibility_XP2::GetTypeName() const {
    return m_VisibilityType.c_str();
}

} // namespace GameCore::Definition
