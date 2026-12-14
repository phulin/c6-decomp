#include "GameCore/Definition/AllowedMove.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e9190
void AllowedMove::SetAllowedMoveType(const char* allowedMoveType) {
    m_AllowedMoveType = allowedMoveType ? allowedMoveType : "";
    m_AllowedMoveTypeHash = allowedMoveType ? c6::initialization::MakeHash(allowedMoveType) : 0;
}

// Linux XP2 RVA 0x2221ab0
AllowedMove::AllowedMove() = default;

// Linux XP2 RVA 0x2278650
// Linux XP2 RVA 0x2278680
AllowedMove::~AllowedMove() = default;

// XP2 pending 0x231ac50
void AllowedMove::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ac50: push   r14
    0x231ac52: push   rbx
    0x231ac53: push   rax
    0x231ac54: mov    r14,rsi
    0x231ac57: mov    rbx,rdi
    0x231ac5a: call   1e4c9d0 <GameCore::Definition::AllowedMove::GetTypeName() const@plt>
    0x231ac5f: mov    rdi,rbx
    0x231ac62: mov    rsi,r14
    0x231ac65: mov    rdx,rax
    0x231ac68: add    rsp,0x8
    0x231ac6c: pop    rbx
    0x231ac6d: pop    r14
    0x231ac6f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231ac50);
}

// Linux XP2 RVA 0x231ac80
const char* AllowedMove::GetTypeName() const {
    return m_AllowedMoveType.c_str();
}

} // namespace GameCore::Definition
