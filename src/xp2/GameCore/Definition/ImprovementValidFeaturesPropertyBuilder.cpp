#include "xp2/GameCore/Definition/ImprovementValidFeaturesPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2298250
const char * ImprovementValidFeaturesPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2298250: lea    rax,[rip+0xbb7204]        # 2e4f45b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1983b>
    0x2298257: ret
    */
    xp2::unimplemented(0x2298250);
}

// XP2 pending 0x2298260
void ImprovementValidFeaturesPropertyBuilder::AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::FeatureReferenceCollection && validFeatures) {
    /* XP2 assembly
    0x2298260: jmp    1e1a8f0 <GameCore::Definition::Improvement::SetValidFeatures(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>&&)@plt>
    */
    xp2::unimplemented(0x2298260);
}

} // namespace xp2::GameCore::Definition
