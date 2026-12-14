#include "xp2/GameCore/Definition/ImprovementPrereqCivicReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2297710
const char * ImprovementPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2297710: lea    rax,[rip+0xbb78dd]        # 2e4eff4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x193d4>
    0x2297717: ret
    */
    xp2::unimplemented(0x2297710);
}

// XP2 pending 0x2297720
void ImprovementPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement * improvement, const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x2297720: jmp    1e6f4d0 <GameCore::Definition::Improvement::SetPrereqCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    xp2::unimplemented(0x2297720);
}

} // namespace xp2::GameCore::Definition
