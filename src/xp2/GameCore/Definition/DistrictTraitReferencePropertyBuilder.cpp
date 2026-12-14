#include "xp2/GameCore/Definition/DistrictTraitReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228f930
const char * DistrictTraitReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228f930: lea    rax,[rip+0xbbb290]        # 2e4abc7 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x14fa7>
    0x228f937: ret
    */
    xp2::unimplemented(0x228f930);
}

// XP2 pending 0x228f940
void DistrictTraitReferencePropertyBuilder::AssignProperty(GameCore::Definition::District * district, const GameCore::Definition::Trait * traitReference) {
    /* XP2 assembly
    0x228f940: jmp    1efc910 <GameCore::Definition::District::SetTraitReference(GameCore::Definition::Trait const*)@plt>
    */
    xp2::unimplemented(0x228f940);
}

} // namespace xp2::GameCore::Definition
