#include "xp2/GameCore/Definition/ResolutionEffectsPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x231f4f0
const char * ResolutionEffectsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x231f4f0: lea    rax,[rip+0xb34c8d]        # 2e54184 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1e564>
    0x231f4f7: ret
    */
    xp2::unimplemented(0x231f4f0);
}

// XP2 pending 0x231f580
void ResolutionEffectsPropertyBuilder::AssignProperty(GameCore::Definition::Resolution * resolution, GameCore::Definition::ResolutionEffectReferenceCollection && effects) {
    /* XP2 assembly
    0x231f580: jmp    1f38950 <GameCore::Definition::Resolution::SetEffects(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ResolutionEffect>&&)@plt>
    */
    xp2::unimplemented(0x231f580);
}

} // namespace xp2::GameCore::Definition
