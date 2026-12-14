#include "xp2/GameCore/Definition/StartBiasResourceCivilizationReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2320fd0
const char * StartBiasResourceCivilizationReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2320fd0: lea    rax,[rip+0xb34525]        # 2e554fc <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1f8dc>
    0x2320fd7: ret
    */
    xp2::unimplemented(0x2320fd0);
}

// XP2 pending 0x2320fe0
void StartBiasResourceCivilizationReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartBiasResource * startBiasResource, const GameCore::Definition::Civilization * civilizationReference) {
    /* XP2 assembly
    0x2320fe0: jmp    1ea96f0 <GameCore::Definition::StartBiasResource::SetCivilizationReference(GameCore::Definition::Civilization const*)@plt>
    */
    xp2::unimplemented(0x2320fe0);
}

} // namespace xp2::GameCore::Definition
