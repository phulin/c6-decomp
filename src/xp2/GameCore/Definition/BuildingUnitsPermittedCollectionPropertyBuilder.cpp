#include "xp2/GameCore/Definition/BuildingUnitsPermittedCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2286320
const char * BuildingUnitsPermittedCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2286320: lea    rax,[rip+0xbc0493]        # 2e467ba <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x10b9a>
    0x2286327: ret
    */
    xp2::unimplemented(0x2286320);
}

// XP2 pending 0x2286360
void BuildingUnitsPermittedCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::UnitReferenceCollection && unitsPermittedCollection) {
    /* XP2 assembly
    0x2286360: jmp    1f77470 <GameCore::Definition::Building::SetUnitsPermittedCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>&&)@plt>
    */
    xp2::unimplemented(0x2286360);
}

} // namespace xp2::GameCore::Definition
