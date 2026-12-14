#include "xp2/GameCore/Definition/FeatureAdjacentYieldsPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2292a40
const char * FeatureAdjacentYieldsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2292a40: lea    rax,[rip+0xbb999c]        # 2e4c3e3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x167c3>
    0x2292a47: ret
    */
    xp2::unimplemented(0x2292a40);
}

// XP2 pending 0x2292ad0
void FeatureAdjacentYieldsPropertyBuilder::AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::Feature_AdjacentYieldReferenceCollection && adjacentYields) {
    /* XP2 assembly
    0x2292ad0: jmp    1e5f1e0 <GameCore::Definition::Feature::SetAdjacentYields(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_AdjacentYield>&&)@plt>
    */
    xp2::unimplemented(0x2292ad0);
}

} // namespace xp2::GameCore::Definition
