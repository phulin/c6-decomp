#include "xp2/GameCore/Definition/MapGreatPersonClassesReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2299880
const char * MapGreatPersonClassesReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2299880: lea    rax,[rip+0xbb75f5]        # 2e50e7c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1b25c>
    0x2299887: ret
    */
    xp2::unimplemented(0x2299880);
}

// XP2 pending 0x2299940
void MapGreatPersonClassesReferencePropertyBuilder::AssignProperty(GameCore::Definition::Map * map, GameCore::Definition::Map_GreatPersonClassReferenceCollection && greatPersonClassesReference) {
    /* XP2 assembly
    0x2299940: jmp    1e263d0 <GameCore::Definition::Map::SetGreatPersonClassesReference(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Map_GreatPersonClass>&&)@plt>
    */
    xp2::unimplemented(0x2299940);
}

} // namespace xp2::GameCore::Definition
