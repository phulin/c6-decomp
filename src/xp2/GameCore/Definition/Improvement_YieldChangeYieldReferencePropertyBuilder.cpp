#include "xp2/GameCore/Definition/Improvement_YieldChangeYieldReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2299010
const char * Improvement_YieldChangeYieldReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2299010: lea    rax,[rip+0xbb7876]        # 2e5088d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1ac6d>
    0x2299017: ret
    */
    xp2::unimplemented(0x2299010);
}

// XP2 pending 0x2299020
void Improvement_YieldChangeYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_YieldChange * improvement_YieldChange, const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x2299020: jmp    1e89c60 <GameCore::Definition::Improvement_YieldChange::SetYieldReference(GameCore::Definition::Yield const*)@plt>
    */
    xp2::unimplemented(0x2299020);
}

} // namespace xp2::GameCore::Definition
