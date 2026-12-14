#include "xp2/GameCore/Definition/CivilizationStartBiasFeatureCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228a180
const char * CivilizationStartBiasFeatureCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228a180: lea    rax,[rip+0xbbe18f]        # 2e48316 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x126f6>
    0x228a187: ret
    */
    xp2::unimplemented(0x228a180);
}

// XP2 pending 0x228a210
void CivilizationStartBiasFeatureCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::StartBiasFeatureReferenceCollection && startBiasFeatureCollection) {
    /* XP2 assembly
    0x228a210: jmp    1e95ee0 <GameCore::Definition::Civilization::SetStartBiasFeatureCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasFeature>&&)@plt>
    */
    xp2::unimplemented(0x228a210);
}

} // namespace xp2::GameCore::Definition
