#include "xp2/GameCore/Definition/DistrictStartingBuildingCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228f580
const char * DistrictStartingBuildingCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228f580: lea    rax,[rip+0xbbb510]        # 2e4aa97 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x14e77>
    0x228f587: ret
    */
    xp2::unimplemented(0x228f580);
}

// XP2 pending 0x228f590
void DistrictStartingBuildingCollectionPropertyBuilder::AssignProperty(GameCore::Definition::District * district, GameCore::Definition::StartingBuildingReferenceCollection && startingBuildingCollection) {
    /* XP2 assembly
    0x228f590: jmp    1e0fa20 <GameCore::Definition::District::SetStartingBuildingCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>&&)@plt>
    */
    xp2::unimplemented(0x228f590);
}

} // namespace xp2::GameCore::Definition
