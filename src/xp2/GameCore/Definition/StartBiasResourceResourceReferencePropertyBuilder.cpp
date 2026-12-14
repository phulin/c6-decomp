#include "xp2/GameCore/Definition/StartBiasResourceResourceReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2321000
const char * StartBiasResourceResourceReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2321000: lea    rax,[rip+0xb345a0]        # 2e555a7 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1f987>
    0x2321007: ret
    */
    xp2::unimplemented(0x2321000);
}

// XP2 pending 0x2321010
void StartBiasResourceResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartBiasResource * startBiasResource, const GameCore::Definition::Resource * resourceReference) {
    /* XP2 assembly
    0x2321010: jmp    1e6cc90 <GameCore::Definition::StartBiasResource::SetResourceReference(GameCore::Definition::Resource const*)@plt>
    */
    xp2::unimplemented(0x2321010);
}

} // namespace xp2::GameCore::Definition
