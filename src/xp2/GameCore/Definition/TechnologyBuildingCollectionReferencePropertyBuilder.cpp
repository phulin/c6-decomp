#include "xp2/GameCore/Definition/TechnologyBuildingCollectionReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2321f00
const char * TechnologyBuildingCollectionReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2321f00: lea    rax,[rip+0xb3459f]        # 2e564a6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x20886>
    0x2321f07: ret
    */
    xp2::unimplemented(0x2321f00);
}

// XP2 pending 0x2321f10
void TechnologyBuildingCollectionReferencePropertyBuilder::AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::BuildingReferenceCollection && buildingCollectionReference) {
    /* XP2 assembly
    0x2321f10: jmp    1fa0380 <GameCore::Definition::Technology::SetBuildingCollectionReference(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>&&)@plt>
    */
    xp2::unimplemented(0x2321f10);
}

} // namespace xp2::GameCore::Definition
