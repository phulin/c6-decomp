#include "xp2/GameCore/Definition/FeatureAddCivicReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2292990
const char * FeatureAddCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2292990: lea    rax,[rip+0xbb980b]        # 2e4c1a2 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x16582>
    0x2292997: ret
    */
    xp2::unimplemented(0x2292990);
}

// XP2 pending 0x22929c0
void FeatureAddCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Feature * feature, const GameCore::Definition::Civic * addCivicReference) {
    /* XP2 assembly
    0x22929c0: jmp    1fa95e0 <GameCore::Definition::Feature::SetAddCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    xp2::unimplemented(0x22929c0);
}

} // namespace xp2::GameCore::Definition
