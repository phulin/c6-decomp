#include "xp2/GameCore/Definition/GreatWorkBuildingCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2296420
const char * GreatWorkBuildingCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2296420: lea    rax,[rip+0xbb7de5]        # 2e4e20c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x185ec>
    0x2296427: ret
    */
    xp2::unimplemented(0x2296420);
}

// XP2 pending 0x2296450
void GreatWorkBuildingCollectionPropertyBuilder::AssignProperty(GameCore::Definition::GreatWork * greatWork, GameCore::Definition::BuildingReferenceCollection && buildingCollection) {
    /* XP2 assembly
    0x2296450: jmp    1e213f0 <GameCore::Definition::GreatWork::SetBuildingCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>&&)@plt>
    */
    xp2::unimplemented(0x2296450);
}

} // namespace xp2::GameCore::Definition
