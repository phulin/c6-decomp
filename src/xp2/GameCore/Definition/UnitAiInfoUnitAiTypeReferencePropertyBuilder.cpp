#include "xp2/GameCore/Definition/UnitAiInfoUnitAiTypeReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2324d20
const char * UnitAiInfoUnitAiTypeReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2324d20: lea    rax,[rip+0xb33508]        # 2e5822f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2260f>
    0x2324d27: ret
    */
    xp2::unimplemented(0x2324d20);
}

// XP2 pending 0x2324d80
void UnitAiInfoUnitAiTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitAiInfo * unitAiInfo, const GameCore::Definition::UnitAiType * unitAiTypeReference) {
    /* XP2 assembly
    0x2324d80: jmp    1f084c0 <GameCore::Definition::UnitAiInfo::SetUnitAiTypeReference(GameCore::Definition::UnitAiType const*)@plt>
    */
    xp2::unimplemented(0x2324d80);
}

} // namespace xp2::GameCore::Definition
