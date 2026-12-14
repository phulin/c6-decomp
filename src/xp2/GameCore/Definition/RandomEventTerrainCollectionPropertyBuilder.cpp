#include "xp2/GameCore/Definition/RandomEventTerrainCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229d2a0
const char * RandomEventTerrainCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229d2a0: lea    rax,[rip+0xbb6c11]        # 2e53eb8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1e298>
    0x229d2a7: ret
    */
    xp2::unimplemented(0x229d2a0);
}

// XP2 pending 0x229d330
void RandomEventTerrainCollectionPropertyBuilder::AssignProperty(GameCore::Definition::RandomEvent * randomEvent, GameCore::Definition::RandomEvent_TerrainReferenceCollection && terrainCollection) {
    /* XP2 assembly
    0x229d330: jmp    1fa8c70 <GameCore::Definition::RandomEvent::SetTerrainCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Terrain>&&)@plt>
    */
    xp2::unimplemented(0x229d330);
}

} // namespace xp2::GameCore::Definition
