#include "xp2/GameCore/Definition/ImprovementPrereqTechReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2297740
const char * ImprovementPrereqTechReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2297740: lea    rax,[rip+0xbb793f]        # 2e4f086 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x19466>
    0x2297747: ret
    */
    xp2::unimplemented(0x2297740);
}

// XP2 pending 0x2297750
void ImprovementPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement * improvement, const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x2297750: jmp    1e79eb0 <GameCore::Definition::Improvement::SetPrereqTechReference(GameCore::Definition::Technology const*)@plt>
    */
    xp2::unimplemented(0x2297750);
}

} // namespace xp2::GameCore::Definition
