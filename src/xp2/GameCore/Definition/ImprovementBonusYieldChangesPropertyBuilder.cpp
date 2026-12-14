#include "xp2/GameCore/Definition/ImprovementBonusYieldChangesPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2297010
const char * ImprovementBonusYieldChangesPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2297010: lea    rax,[rip+0xbb7e81]        # 2e4ee98 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x19278>
    0x2297017: ret
    */
    xp2::unimplemented(0x2297010);
}

// XP2 pending 0x22970a0
void ImprovementBonusYieldChangesPropertyBuilder::AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_BonusYieldChangeReferenceCollection && bonusYieldChanges) {
    /* XP2 assembly
    0x22970a0: jmp    1e05ba0 <GameCore::Definition::Improvement::SetBonusYieldChanges(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange>&&)@plt>
    */
    xp2::unimplemented(0x22970a0);
}

} // namespace xp2::GameCore::Definition
