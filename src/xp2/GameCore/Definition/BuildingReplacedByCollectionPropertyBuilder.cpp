#include "xp2/GameCore/Definition/BuildingReplacedByCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22858a0
const char * BuildingReplacedByCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22858a0: lea    rax,[rip+0xbc0bde]        # 2e46485 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x10865>
    0x22858a7: ret
    */
    xp2::unimplemented(0x22858a0);
}

// XP2 pending 0x2285930
void BuildingReplacedByCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::BuildingReplaceReferenceCollection && replacedByCollection) {
    /* XP2 assembly
    0x2285930: jmp    1ed7e40 <GameCore::Definition::Building::SetReplacedByCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace>&&)@plt>
    */
    xp2::unimplemented(0x2285930);
}

} // namespace xp2::GameCore::Definition
