#include "GameCore/Definition/Type.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221ae00
void Type::SetKind(const char* kind) {
    m_Kind = kind ? kind : "";
}

// Linux XP2 RVA 0x221ae20
void Type::SetType(const char* type) {
    m_Type = type ? type : "";
    m_TypeHash = type ? c6::initialization::MakeHash(type) : 0;
}

// Linux XP2 RVA 0x22732b0
Type::Type() = default;

// Linux XP2 RVA 0x2281140
// Linux XP2 RVA 0x2281170
Type::~Type() = default;

// XP2 pending 0x231ec40
void Type::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ec40: push   r14
    0x231ec42: push   rbx
    0x231ec43: push   rax
    0x231ec44: mov    r14,rsi
    0x231ec47: mov    rbx,rdi
    0x231ec4a: call   1e79b10 <GameCore::Definition::Type::GetTypeName() const@plt>
    0x231ec4f: mov    rdi,rbx
    0x231ec52: mov    rsi,r14
    0x231ec55: mov    rdx,rax
    0x231ec58: add    rsp,0x8
    0x231ec5c: pop    rbx
    0x231ec5d: pop    r14
    0x231ec5f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231ec40);
}

// Linux XP2 RVA 0x231ec70
const char* Type::GetTypeName() const {
    return m_Type.c_str();
}

} // namespace GameCore::Definition
