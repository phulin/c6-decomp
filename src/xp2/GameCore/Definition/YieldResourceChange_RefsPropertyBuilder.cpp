#include "xp2/GameCore/Definition/YieldResourceChange_RefsPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2325870
const char * YieldResourceChange_RefsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2325870: lea    rax,[rip+0xb3370c]        # 2e58f83 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x23363>
    0x2325877: ret
    */
    xp2::unimplemented(0x2325870);
}

// XP2 pending 0x2325880
void YieldResourceChange_RefsPropertyBuilder::AssignProperty(GameCore::Definition::Yield * yield, GameCore::Definition::Resource_YieldChangeReferenceCollection && resourceChange_Refs) {
    /* XP2 assembly
    0x2325880: jmp    1fa8d20 <GameCore::Definition::Yield::SetResourceChange_Refs(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_YieldChange>&&)@plt>
    */
    xp2::unimplemented(0x2325880);
}

} // namespace xp2::GameCore::Definition
