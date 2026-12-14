#include "xp2/GameCore/Definition/Building_GreatWorkValidObjectTypesPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22876b0
const char * Building_GreatWorkValidObjectTypesPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22876b0: lea    rax,[rip+0xbbfa7a]        # 2e47131 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x11511>
    0x22876b7: ret
    */
    xp2::unimplemented(0x22876b0);
}

// XP2 pending 0x2287760
void Building_GreatWorkValidObjectTypesPropertyBuilder::AssignProperty(GameCore::Definition::Building_GreatWork * building_GreatWork, GameCore::Definition::GreatWorkObjectTypeReferenceCollection && validObjectTypes) {
    /* XP2 assembly
    0x2287760: jmp    1e855b0 <GameCore::Definition::Building_GreatWork::SetValidObjectTypes(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWorkObjectType>&&)@plt>
    */
    xp2::unimplemented(0x2287760);
}

} // namespace xp2::GameCore::Definition
