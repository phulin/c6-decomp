#include "xp2/GameCore/Definition/BuildingYieldChangesPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2286990
const char * BuildingYieldChangesPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2286990: lea    rax,[rip+0xbc009e]        # 2e46a35 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x10e15>
    0x2286997: ret
    */
    xp2::unimplemented(0x2286990);
}

// XP2 pending 0x2286a20
void BuildingYieldChangesPropertyBuilder::AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::Building_YieldChangeReferenceCollection && yieldChanges) {
    /* XP2 assembly
    0x2286a20: jmp    1e6fbc0 <GameCore::Definition::Building::SetYieldChanges(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldChange>&&)@plt>
    */
    xp2::unimplemented(0x2286a20);
}

} // namespace xp2::GameCore::Definition
