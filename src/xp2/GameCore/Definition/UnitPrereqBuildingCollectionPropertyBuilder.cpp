#include "xp2/GameCore/Definition/UnitPrereqBuildingCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2324400
const char * UnitPrereqBuildingCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2324400: lea    rax,[rip+0xb3367d]        # 2e57a84 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x21e64>
    0x2324407: ret
    */
    xp2::unimplemented(0x2324400);
}

// XP2 pending 0x2324410
void UnitPrereqBuildingCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::BuildingReferenceCollection && prereqBuildingCollection) {
    /* XP2 assembly
    0x2324410: jmp    1f78590 <GameCore::Definition::Unit::SetPrereqBuildingCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>&&)@plt>
    */
    xp2::unimplemented(0x2324410);
}

} // namespace xp2::GameCore::Definition
