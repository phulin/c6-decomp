#include "xp2/GameCore/Definition/ImprovementValidAdjacentTerrainsPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2297b50
const char * ImprovementValidAdjacentTerrainsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2297b50: lea    rax,[rip+0xbb77ac]        # 2e4f303 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x196e3>
    0x2297b57: ret
    */
    xp2::unimplemented(0x2297b50);
}

// XP2 pending 0x2297be0
void ImprovementValidAdjacentTerrainsPropertyBuilder::AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_ValidAdjacentTerrainReferenceCollection && validAdjacentTerrains) {
    /* XP2 assembly
    0x2297be0: jmp    1f78a90 <GameCore::Definition::Improvement::SetValidAdjacentTerrains(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>&&)@plt>
    */
    xp2::unimplemented(0x2297be0);
}

} // namespace xp2::GameCore::Definition
