#include "xp2/GameCore/Definition/TechnologyEraReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2321f90
const char * TechnologyEraReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2321f90: lea    rax,[rip+0xb346c4]        # 2e5665b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x20a3b>
    0x2321f97: ret
    */
    xp2::unimplemented(0x2321f90);
}

// XP2 pending 0x2321fa0
void TechnologyEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::Technology * technology, const GameCore::Definition::Era * eraReference) {
    /* XP2 assembly
    0x2321fa0: jmp    1f8da20 <GameCore::Definition::Technology::SetEraReference(GameCore::Definition::Era const*)@plt>
    */
    xp2::unimplemented(0x2321fa0);
}

} // namespace xp2::GameCore::Definition
