#include "xp2/GameCore/Definition/RandomEvent_DamageRandomEventReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229d9a0
const char * RandomEvent_DamageRandomEventReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229d9a0: lea    rax,[rip+0xbb6653]        # 2e53ffa <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1e3da>
    0x229d9a7: ret
    */
    xp2::unimplemented(0x229d9a0);
}

// XP2 pending 0x229da20
void RandomEvent_DamageRandomEventReferencePropertyBuilder::AssignProperty(GameCore::Definition::RandomEvent_Damage * randomEvent_Damage, const GameCore::Definition::RandomEvent * randomEventReference) {
    /* XP2 assembly
    0x229da20: jmp    1ed36d0 <GameCore::Definition::RandomEvent_Damage::SetRandomEventReference(GameCore::Definition::RandomEvent const*)@plt>
    */
    xp2::unimplemented(0x229da20);
}

} // namespace xp2::GameCore::Definition
