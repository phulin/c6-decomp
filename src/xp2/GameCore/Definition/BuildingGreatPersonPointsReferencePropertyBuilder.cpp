#include "xp2/GameCore/Definition/BuildingGreatPersonPointsReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2284d30
const char * BuildingGreatPersonPointsReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2284d30: lea    rax,[rip+0xbc1259]        # 2e45f90 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x10370>
    0x2284d37: ret
    */
    xp2::unimplemented(0x2284d30);
}

// XP2 pending 0x2284dc0
void BuildingGreatPersonPointsReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::Building_GreatPersonPointReferenceCollection && greatPersonPointsReference) {
    /* XP2 assembly
    0x2284dc0: jmp    1eed240 <GameCore::Definition::Building::SetGreatPersonPointsReference(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatPersonPoint>&&)@plt>
    */
    xp2::unimplemented(0x2284dc0);
}

} // namespace xp2::GameCore::Definition
