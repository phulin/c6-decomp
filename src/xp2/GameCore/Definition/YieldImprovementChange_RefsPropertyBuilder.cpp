#include "xp2/GameCore/Definition/YieldImprovementChange_RefsPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2325840
const char * YieldImprovementChange_RefsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2325840: lea    rax,[rip+0xb336a3]        # 2e58eea <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x232ca>
    0x2325847: ret
    */
    xp2::unimplemented(0x2325840);
}

// XP2 pending 0x2325850
void YieldImprovementChange_RefsPropertyBuilder::AssignProperty(GameCore::Definition::Yield * yield, GameCore::Definition::Improvement_BonusYieldChangeReferenceCollection && improvementChange_Refs) {
    /* XP2 assembly
    0x2325850: jmp    1ef1fe0 <GameCore::Definition::Yield::SetImprovementChange_Refs(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange>&&)@plt>
    */
    xp2::unimplemented(0x2325850);
}

} // namespace xp2::GameCore::Definition
