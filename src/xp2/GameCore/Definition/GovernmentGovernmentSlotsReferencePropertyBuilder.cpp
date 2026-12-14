#include "xp2/GameCore/Definition/GovernmentGovernmentSlotsReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22949a0
const char * GovernmentGovernmentSlotsReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22949a0: lea    rax,[rip+0xbb8655]        # 2e4cffc <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x173dc>
    0x22949a7: ret
    */
    xp2::unimplemented(0x22949a0);
}

// XP2 pending 0x2294a50
void GovernmentGovernmentSlotsReferencePropertyBuilder::AssignProperty(GameCore::Definition::Government * government, GameCore::Definition::Government_SlotCountReferenceCollection && governmentSlotsReference) {
    /* XP2 assembly
    0x2294a50: jmp    1fb4910 <GameCore::Definition::Government::SetGovernmentSlotsReference(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government_SlotCount>&&)@plt>
    */
    xp2::unimplemented(0x2294a50);
}

} // namespace xp2::GameCore::Definition
