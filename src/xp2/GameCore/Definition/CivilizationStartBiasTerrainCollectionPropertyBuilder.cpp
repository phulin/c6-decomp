#include "xp2/GameCore/Definition/CivilizationStartBiasTerrainCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228ac00
const char * CivilizationStartBiasTerrainCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228ac00: lea    rax,[rip+0xbbd8f4]        # 2e484fb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x128db>
    0x228ac07: ret
    */
    xp2::unimplemented(0x228ac00);
}

// XP2 pending 0x228ac90
void CivilizationStartBiasTerrainCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::StartBiasTerrainReferenceCollection && startBiasTerrainCollection) {
    /* XP2 assembly
    0x228ac90: jmp    1e25d80 <GameCore::Definition::Civilization::SetStartBiasTerrainCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasTerrain>&&)@plt>
    */
    xp2::unimplemented(0x228ac90);
}

} // namespace xp2::GameCore::Definition
