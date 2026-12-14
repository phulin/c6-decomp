#include "xp2/GameCore/Definition/GreatWorkGreatPersonReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22964a0
const char * GreatWorkGreatPersonReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22964a0: lea    rax,[rip+0xbb7fd8]        # 2e4e47f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1885f>
    0x22964a7: ret
    */
    xp2::unimplemented(0x22964a0);
}

// XP2 pending 0x22964b0
void GreatWorkGreatPersonReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatWork * greatWork, const GameCore::Definition::GreatPersonIndividual * greatPersonReference) {
    /* XP2 assembly
    0x22964b0: jmp    1ec23a0 <GameCore::Definition::GreatWork::SetGreatPersonReference(GameCore::Definition::GreatPersonIndividual const*)@plt>
    */
    xp2::unimplemented(0x22964b0);
}

} // namespace xp2::GameCore::Definition
