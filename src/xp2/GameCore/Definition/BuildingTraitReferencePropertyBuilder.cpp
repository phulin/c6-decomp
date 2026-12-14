#include "xp2/GameCore/Definition/BuildingTraitReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22862f0
const char * BuildingTraitReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22862f0: lea    rax,[rip+0xbc0436]        # 2e4672d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x10b0d>
    0x22862f7: ret
    */
    xp2::unimplemented(0x22862f0);
}

// XP2 pending 0x2286300
void BuildingTraitReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Trait * traitReference) {
    /* XP2 assembly
    0x2286300: jmp    1fb5330 <GameCore::Definition::Building::SetTraitReference(GameCore::Definition::Trait const*)@plt>
    */
    xp2::unimplemented(0x2286300);
}

} // namespace xp2::GameCore::Definition
