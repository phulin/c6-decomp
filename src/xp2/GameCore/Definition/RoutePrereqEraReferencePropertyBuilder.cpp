#include "xp2/GameCore/Definition/RoutePrereqEraReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x23205e0
const char * RoutePrereqEraReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23205e0: lea    rax,[rip+0xb34755]        # 2e54d3c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1f11c>
    0x23205e7: ret
    */
    xp2::unimplemented(0x23205e0);
}

// XP2 pending 0x2320600
void RoutePrereqEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::Route * route, const GameCore::Definition::Era * prereqEraReference) {
    /* XP2 assembly
    0x2320600: jmp    1efb5c0 <GameCore::Definition::Route::SetPrereqEraReference(GameCore::Definition::Era const*)@plt>
    */
    xp2::unimplemented(0x2320600);
}

} // namespace xp2::GameCore::Definition
