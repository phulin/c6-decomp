#include "xp2/GameCore/Definition/BuildingYieldsPerEraPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2287090
const char * BuildingYieldsPerEraPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2287090: lea    rax,[rip+0xbbfad9]        # 2e46b70 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x10f50>
    0x2287097: ret
    */
    xp2::unimplemented(0x2287090);
}

// XP2 pending 0x2287120
void BuildingYieldsPerEraPropertyBuilder::AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::Building_YieldPerEraReferenceCollection && yieldsPerEra) {
    /* XP2 assembly
    0x2287120: jmp    1f1f3d0 <GameCore::Definition::Building::SetYieldsPerEra(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldPerEra>&&)@plt>
    */
    xp2::unimplemented(0x2287120);
}

} // namespace xp2::GameCore::Definition
