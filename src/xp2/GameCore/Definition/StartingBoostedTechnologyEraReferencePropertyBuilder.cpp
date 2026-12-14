#include "xp2/GameCore/Definition/StartingBoostedTechnologyEraReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2321150
const char * StartingBoostedTechnologyEraReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2321150: lea    rax,[rip+0xb34887]        # 2e559de <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1fdbe>
    0x2321157: ret
    */
    xp2::unimplemented(0x2321150);
}

// XP2 pending 0x2321160
void StartingBoostedTechnologyEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingBoostedTechnology * startingBoostedTechnology, const GameCore::Definition::Era * eraReference) {
    /* XP2 assembly
    0x2321160: jmp    1e3bfa0 <GameCore::Definition::StartingBoostedTechnology::SetEraReference(GameCore::Definition::Era const*)@plt>
    */
    xp2::unimplemented(0x2321160);
}

} // namespace xp2::GameCore::Definition
