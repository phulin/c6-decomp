#include "xp2/GameCore/Definition/NamedLakeCivilizationNamedLakeReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229a060
const char * NamedLakeCivilizationNamedLakeReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229a060: lea    rax,[rip+0xbb7781]        # 2e517e8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1bbc8>
    0x229a067: ret
    */
    xp2::unimplemented(0x229a060);
}

// XP2 pending 0x229a0f0
void NamedLakeCivilizationNamedLakeReferencePropertyBuilder::AssignProperty(GameCore::Definition::NamedLakeCivilization * namedLakeCivilization, const GameCore::Definition::NamedLake * namedLakeReference) {
    /* XP2 assembly
    0x229a0f0: jmp    1e51300 <GameCore::Definition::NamedLakeCivilization::SetNamedLakeReference(GameCore::Definition::NamedLake const*)@plt>
    */
    xp2::unimplemented(0x229a0f0);
}

} // namespace xp2::GameCore::Definition
