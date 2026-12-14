#include "xp2/GameCore/Definition/BuildingGreatWorkCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22850b0
const char * BuildingGreatWorkCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22850b0: lea    rax,[rip+0xbc0f78]        # 2e4602f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1040f>
    0x22850b7: ret
    */
    xp2::unimplemented(0x22850b0);
}

// XP2 pending 0x2285140
void BuildingGreatWorkCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::Building_GreatWorkReferenceCollection && greatWorkCollection) {
    /* XP2 assembly
    0x2285140: jmp    1ec6c50 <GameCore::Definition::Building::SetGreatWorkCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatWork>&&)@plt>
    */
    xp2::unimplemented(0x2285140);
}

} // namespace xp2::GameCore::Definition
