#include "xp2/GameCore/Definition/Building_GreatPersonPointGreatPersonClassReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2287620
const char * Building_GreatPersonPointGreatPersonClassReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2287620: lea    rax,[rip+0xbbfa4a]        # 2e47071 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x11451>
    0x2287627: ret
    */
    xp2::unimplemented(0x2287620);
}

// XP2 pending 0x2287680
void Building_GreatPersonPointGreatPersonClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_GreatPersonPoint * building_GreatPersonPoint, const GameCore::Definition::GreatPersonClass * greatPersonClassReference) {
    /* XP2 assembly
    0x2287680: jmp    1e47010 <GameCore::Definition::Building_GreatPersonPoint::SetGreatPersonClassReference(GameCore::Definition::GreatPersonClass const*)@plt>
    */
    xp2::unimplemented(0x2287680);
}

} // namespace xp2::GameCore::Definition
