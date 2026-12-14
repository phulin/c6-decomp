#include "xp2/GameCore/Definition/HeroClassProgressionHeroClassReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2296ad0
const char * HeroClassProgressionHeroClassReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2296ad0: lea    rax,[rip+0xbb8129]        # 2e4ec00 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x18fe0>
    0x2296ad7: ret
    */
    xp2::unimplemented(0x2296ad0);
}

// XP2 pending 0x2296b60
void HeroClassProgressionHeroClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::HeroClassProgression * heroClassProgression, const GameCore::Definition::HeroClass * heroClassReference) {
    /* XP2 assembly
    0x2296b60: jmp    1f8b600 <GameCore::Definition::HeroClassProgression::SetHeroClassReference(GameCore::Definition::HeroClass const*)@plt>
    */
    xp2::unimplemented(0x2296b60);
}

} // namespace xp2::GameCore::Definition
