#include "xp2/GameCore/Definition/DistrictBuildingCollectionReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228dc70
const char * DistrictBuildingCollectionReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228dc70: lea    rax,[rip+0xbbc6ac]        # 2e4a323 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x14703>
    0x228dc77: ret
    */
    xp2::unimplemented(0x228dc70);
}

// XP2 pending 0x228dc80
void DistrictBuildingCollectionReferencePropertyBuilder::AssignProperty(GameCore::Definition::District * district, GameCore::Definition::BuildingReferenceCollection && buildingCollectionReference) {
    /* XP2 assembly
    0x228dc80: jmp    1f42360 <GameCore::Definition::District::SetBuildingCollectionReference(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>&&)@plt>
    */
    xp2::unimplemented(0x228dc80);
}

} // namespace xp2::GameCore::Definition
