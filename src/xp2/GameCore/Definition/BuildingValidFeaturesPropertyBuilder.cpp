#include "xp2/GameCore/Definition/BuildingValidFeaturesPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2286640
const char * BuildingValidFeaturesPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2286640: lea    rax,[rip+0xbc023e]        # 2e46885 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x10c65>
    0x2286647: ret
    */
    xp2::unimplemented(0x2286640);
}

// XP2 pending 0x2286650
void BuildingValidFeaturesPropertyBuilder::AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::FeatureReferenceCollection && validFeatures) {
    /* XP2 assembly
    0x2286650: jmp    1f78f10 <GameCore::Definition::Building::SetValidFeatures(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>&&)@plt>
    */
    xp2::unimplemented(0x2286650);
}

} // namespace xp2::GameCore::Definition
