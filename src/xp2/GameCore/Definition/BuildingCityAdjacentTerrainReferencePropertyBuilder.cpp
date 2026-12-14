#include "xp2/GameCore/Definition/BuildingCityAdjacentTerrainReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22849e0
const char * BuildingCityAdjacentTerrainReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22849e0: lea    rax,[rip+0xbc143c]        # 2e45e23 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x10203>
    0x22849e7: ret
    */
    xp2::unimplemented(0x22849e0);
}

// XP2 pending 0x22849f0
void BuildingCityAdjacentTerrainReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Terrain * cityAdjacentTerrainReference) {
    /* XP2 assembly
    0x22849f0: jmp    1eaad70 <GameCore::Definition::Building::SetCityAdjacentTerrainReference(GameCore::Definition::Terrain const*)@plt>
    */
    xp2::unimplemented(0x22849f0);
}

} // namespace xp2::GameCore::Definition
