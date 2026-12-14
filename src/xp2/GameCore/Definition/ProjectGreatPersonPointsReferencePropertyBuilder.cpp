#include "xp2/GameCore/Definition/ProjectGreatPersonPointsReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229af80
const char * ProjectGreatPersonPointsReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229af80: lea    rax,[rip+0xbb7724]        # 2e526ab <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1ca8b>
    0x229af87: ret
    */
    xp2::unimplemented(0x229af80);
}

// XP2 pending 0x229b010
void ProjectGreatPersonPointsReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project * project, GameCore::Definition::Project_GreatPersonPointReferenceCollection && greatPersonPointsReference) {
    /* XP2 assembly
    0x229b010: jmp    1e9baa0 <GameCore::Definition::Project::SetGreatPersonPointsReference(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_GreatPersonPoint>&&)@plt>
    */
    xp2::unimplemented(0x229b010);
}

} // namespace xp2::GameCore::Definition
