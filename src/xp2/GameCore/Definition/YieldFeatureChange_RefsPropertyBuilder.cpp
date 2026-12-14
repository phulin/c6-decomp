#include "xp2/GameCore/Definition/YieldFeatureChange_RefsPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2325810
const char * YieldFeatureChange_RefsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2325810: lea    rax,[rip+0xb33643]        # 2e58e5a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2323a>
    0x2325817: ret
    */
    xp2::unimplemented(0x2325810);
}

// XP2 pending 0x2325820
void YieldFeatureChange_RefsPropertyBuilder::AssignProperty(GameCore::Definition::Yield * yield, GameCore::Definition::Feature_YieldChangeReferenceCollection && featureChange_Refs) {
    /* XP2 assembly
    0x2325820: jmp    1e905f0 <GameCore::Definition::Yield::SetFeatureChange_Refs(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_YieldChange>&&)@plt>
    */
    xp2::unimplemented(0x2325820);
}

} // namespace xp2::GameCore::Definition
