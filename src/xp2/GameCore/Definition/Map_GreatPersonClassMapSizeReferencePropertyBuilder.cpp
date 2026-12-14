#include "xp2/GameCore/Definition/Map_GreatPersonClassMapSizeReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2299c80
const char * Map_GreatPersonClassMapSizeReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2299c80: lea    rax,[rip+0xbb7345]        # 2e50fcc <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1b3ac>
    0x2299c87: ret
    */
    xp2::unimplemented(0x2299c80);
}

// XP2 pending 0x2299ce0
void Map_GreatPersonClassMapSizeReferencePropertyBuilder::AssignProperty(GameCore::Definition::Map_GreatPersonClass * map_GreatPersonClass, const GameCore::Definition::Map * mapSizeReference) {
    /* XP2 assembly
    0x2299ce0: jmp    1e3b400 <GameCore::Definition::Map_GreatPersonClass::SetMapSizeReference(GameCore::Definition::Map const*)@plt>
    */
    xp2::unimplemented(0x2299ce0);
}

} // namespace xp2::GameCore::Definition
