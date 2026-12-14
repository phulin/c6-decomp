#include "xp2/GameCore/Definition/ImprovementYieldChangesPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2298630
const char * ImprovementYieldChangesPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2298630: lea    rax,[rip+0xbb7094]        # 2e4f6cb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x19aab>
    0x2298637: ret
    */
    xp2::unimplemented(0x2298630);
}

// XP2 pending 0x22986c0
void ImprovementYieldChangesPropertyBuilder::AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_YieldChangeReferenceCollection && yieldChanges) {
    /* XP2 assembly
    0x22986c0: jmp    1e59040 <GameCore::Definition::Improvement::SetYieldChanges(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_YieldChange>&&)@plt>
    */
    xp2::unimplemented(0x22986c0);
}

} // namespace xp2::GameCore::Definition
