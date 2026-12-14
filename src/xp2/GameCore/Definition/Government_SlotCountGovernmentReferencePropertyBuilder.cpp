#include "xp2/GameCore/Definition/Government_SlotCountGovernmentReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2294e20
const char * Government_SlotCountGovernmentReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2294e20: lea    rax,[rip+0xbb84c1]        # 2e4d2e8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x176c8>
    0x2294e27: ret
    */
    xp2::unimplemented(0x2294e20);
}

// XP2 pending 0x2294e50
void Government_SlotCountGovernmentReferencePropertyBuilder::AssignProperty(GameCore::Definition::Government_SlotCount * government_SlotCount, const GameCore::Definition::Government * governmentReference) {
    /* XP2 assembly
    0x2294e50: jmp    1e15770 <GameCore::Definition::Government_SlotCount::SetGovernmentReference(GameCore::Definition::Government const*)@plt>
    */
    xp2::unimplemented(0x2294e50);
}

} // namespace xp2::GameCore::Definition
