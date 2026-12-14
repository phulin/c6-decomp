#include "xp2/GameCore/Definition/HeroClassDiscoveryMinEraReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2296a40
const char * HeroClassDiscoveryMinEraReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2296a40: lea    rax,[rip+0xbb8098]        # 2e4eadf <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x18ebf>
    0x2296a47: ret
    */
    xp2::unimplemented(0x2296a40);
}

// XP2 pending 0x2296a80
void HeroClassDiscoveryMinEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::HeroClass * heroClass, const GameCore::Definition::Era * discoveryMinEraReference) {
    /* XP2 assembly
    0x2296a80: jmp    1f6b250 <GameCore::Definition::HeroClass::SetDiscoveryMinEraReference(GameCore::Definition::Era const*)@plt>
    */
    xp2::unimplemented(0x2296a80);
}

} // namespace xp2::GameCore::Definition
