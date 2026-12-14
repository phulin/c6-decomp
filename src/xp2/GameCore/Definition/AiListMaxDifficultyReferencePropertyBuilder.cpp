#include "xp2/GameCore/Definition/AiListMaxDifficultyReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2282eb0
const char * AiListMaxDifficultyReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2282eb0: lea    rax,[rip+0xbc19bd]        # 2e44874 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xec54>
    0x2282eb7: ret
    */
    xp2::unimplemented(0x2282eb0);
}

// XP2 pending 0x2282f40
void AiListMaxDifficultyReferencePropertyBuilder::AssignProperty(GameCore::Definition::AiList * aiList, const GameCore::Definition::Difficulty * maxDifficultyReference) {
    /* XP2 assembly
    0x2282f40: jmp    1f47b90 <GameCore::Definition::AiList::SetMaxDifficultyReference(GameCore::Definition::Difficulty const*)@plt>
    */
    xp2::unimplemented(0x2282f40);
}

} // namespace xp2::GameCore::Definition
