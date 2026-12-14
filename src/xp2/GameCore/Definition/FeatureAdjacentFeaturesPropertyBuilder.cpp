#include "xp2/GameCore/Definition/FeatureAdjacentFeaturesPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22929e0
const char * FeatureAdjacentFeaturesPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22929e0: lea    rax,[rip+0xbb9846]        # 2e4c22d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1660d>
    0x22929e7: ret
    */
    xp2::unimplemented(0x22929e0);
}

// XP2 pending 0x22929f0
void FeatureAdjacentFeaturesPropertyBuilder::AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::FeatureReferenceCollection && adjacentFeatures) {
    /* XP2 assembly
    0x22929f0: jmp    1e64380 <GameCore::Definition::Feature::SetAdjacentFeatures(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>&&)@plt>
    */
    xp2::unimplemented(0x22929f0);
}

} // namespace xp2::GameCore::Definition
