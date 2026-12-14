#include "xp2/GameCore/Definition/FeatureStartBiasFeatureCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22931d0
const char * FeatureStartBiasFeatureCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22931d0: lea    rax,[rip+0xbb9582]        # 2e4c759 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x16b39>
    0x22931d7: ret
    */
    xp2::unimplemented(0x22931d0);
}

// XP2 pending 0x22931e0
void FeatureStartBiasFeatureCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::StartBiasFeatureReferenceCollection && startBiasFeatureCollection) {
    /* XP2 assembly
    0x22931e0: jmp    1f8e690 <GameCore::Definition::Feature::SetStartBiasFeatureCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasFeature>&&)@plt>
    */
    xp2::unimplemented(0x22931e0);
}

} // namespace xp2::GameCore::Definition
