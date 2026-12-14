#include "xp2/GameCore/Definition/CivicBuildingCollectionReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22880c0
const char * CivicBuildingCollectionReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22880c0: lea    rax,[rip+0xbbf8a7]        # 2e4796e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x11d4e>
    0x22880c7: ret
    */
    xp2::unimplemented(0x22880c0);
}

// XP2 pending 0x22880d0
void CivicBuildingCollectionReferencePropertyBuilder::AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::BuildingReferenceCollection && buildingCollectionReference) {
    /* XP2 assembly
    0x22880d0: jmp    1eb6900 <GameCore::Definition::Civic::SetBuildingCollectionReference(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>&&)@plt>
    */
    xp2::unimplemented(0x22880d0);
}

} // namespace xp2::GameCore::Definition
