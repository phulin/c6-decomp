#include "xp2/GameCore/Definition/BuildingRequiredFeaturesPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2285c50
const char * BuildingRequiredFeaturesPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2285c50: lea    rax,[rip+0xbc0969]        # 2e465c0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x109a0>
    0x2285c57: ret
    */
    xp2::unimplemented(0x2285c50);
}

// XP2 pending 0x2285c90
void BuildingRequiredFeaturesPropertyBuilder::AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::FeatureReferenceCollection && requiredFeatures) {
    /* XP2 assembly
    0x2285c90: jmp    1f984d0 <GameCore::Definition::Building::SetRequiredFeatures(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>&&)@plt>
    */
    xp2::unimplemented(0x2285c90);
}

} // namespace xp2::GameCore::Definition
