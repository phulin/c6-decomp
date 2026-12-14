#include "xp2/GameCore/Definition/BuildingYieldDistrictCopyReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2286d10
const char * BuildingYieldDistrictCopyReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2286d10: lea    rax,[rip+0xbbfdb8]        # 2e46acf <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x10eaf>
    0x2286d17: ret
    */
    xp2::unimplemented(0x2286d10);
}

// XP2 pending 0x2286da0
void BuildingYieldDistrictCopyReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::Building_YieldDistrictCopyReferenceCollection && yieldDistrictCopyReference) {
    /* XP2 assembly
    0x2286da0: jmp    1ed83f0 <GameCore::Definition::Building::SetYieldDistrictCopyReference(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldDistrictCopy>&&)@plt>
    */
    xp2::unimplemented(0x2286da0);
}

} // namespace xp2::GameCore::Definition
