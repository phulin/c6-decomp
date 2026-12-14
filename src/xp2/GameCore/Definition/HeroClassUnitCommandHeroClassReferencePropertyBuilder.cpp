#include "xp2/GameCore/Definition/HeroClassUnitCommandHeroClassReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2296b80
const char * HeroClassUnitCommandHeroClassReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2296b80: lea    rax,[rip+0xbb811f]        # 2e4eca6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x19086>
    0x2296b87: ret
    */
    xp2::unimplemented(0x2296b80);
}

// XP2 pending 0x2296bc0
void HeroClassUnitCommandHeroClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::HeroClassUnitCommand * heroClassUnitCommand, const GameCore::Definition::HeroClass * heroClassReference) {
    /* XP2 assembly
    0x2296bc0: jmp    1fa5110 <GameCore::Definition::HeroClassUnitCommand::SetHeroClassReference(GameCore::Definition::HeroClass const*)@plt>
    */
    xp2::unimplemented(0x2296bc0);
}

} // namespace xp2::GameCore::Definition
