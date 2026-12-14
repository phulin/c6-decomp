#include "xp2/GameCore/Definition/AiListMinDifficultyReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2282f70
const char * AiListMinDifficultyReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2282f70: lea    rax,[rip+0xbc1997]        # 2e4490e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xecee>
    0x2282f77: ret
    */
    xp2::unimplemented(0x2282f70);
}

// XP2 pending 0x2282f80
void AiListMinDifficultyReferencePropertyBuilder::AssignProperty(GameCore::Definition::AiList * aiList, const GameCore::Definition::Difficulty * minDifficultyReference) {
    /* XP2 assembly
    0x2282f80: jmp    1e35ed0 <GameCore::Definition::AiList::SetMinDifficultyReference(GameCore::Definition::Difficulty const*)@plt>
    */
    xp2::unimplemented(0x2282f80);
}

} // namespace xp2::GameCore::Definition
