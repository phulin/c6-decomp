#include "xp2/GameCore/Definition/ExcludedDistrictTraitReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2292850
const char * ExcludedDistrictTraitReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2292850: lea    rax,[rip+0xbb96ec]        # 2e4bf43 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x16323>
    0x2292857: ret
    */
    xp2::unimplemented(0x2292850);
}

// XP2 pending 0x2292880
void ExcludedDistrictTraitReferencePropertyBuilder::AssignProperty(GameCore::Definition::ExcludedDistrict * excludedDistrict, const GameCore::Definition::Trait * traitReference) {
    /* XP2 assembly
    0x2292880: jmp    1f92420 <GameCore::Definition::ExcludedDistrict::SetTraitReference(GameCore::Definition::Trait const*)@plt>
    */
    xp2::unimplemented(0x2292880);
}

} // namespace xp2::GameCore::Definition
