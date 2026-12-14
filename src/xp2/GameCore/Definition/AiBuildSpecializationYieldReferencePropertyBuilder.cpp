#include "xp2/GameCore/Definition/AiBuildSpecializationYieldReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2282e80
const char * AiBuildSpecializationYieldReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2282e80: lea    rax,[rip+0xbc194f]        # 2e447d6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xebb6>
    0x2282e87: ret
    */
    xp2::unimplemented(0x2282e80);
}

// XP2 pending 0x2282e90
void AiBuildSpecializationYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::AiBuildSpecialization * aiBuildSpecialization, const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x2282e90: jmp    1ef0010 <GameCore::Definition::AiBuildSpecialization::SetYieldReference(GameCore::Definition::Yield const*)@plt>
    */
    xp2::unimplemented(0x2282e90);
}

} // namespace xp2::GameCore::Definition
