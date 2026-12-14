#include "xp2/GameCore/Definition/RouteValidBuildUnitsPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2320620
const char * RouteValidBuildUnitsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2320620: lea    rax,[rip+0xb3479b]        # 2e54dc2 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1f1a2>
    0x2320627: ret
    */
    xp2::unimplemented(0x2320620);
}

// XP2 pending 0x23206b0
void RouteValidBuildUnitsPropertyBuilder::AssignProperty(GameCore::Definition::Route * route, GameCore::Definition::Route_ValidBuildUnitReferenceCollection && validBuildUnits) {
    /* XP2 assembly
    0x23206b0: jmp    1e75900 <GameCore::Definition::Route::SetValidBuildUnits(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Route_ValidBuildUnit>&&)@plt>
    */
    xp2::unimplemented(0x23206b0);
}

} // namespace xp2::GameCore::Definition
