#include "xp2/GameCore/Definition/BuildingReplacesCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2285c20
const char * BuildingReplacesCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2285c20: lea    rax,[rip+0xbc08fb]        # 2e46522 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x10902>
    0x2285c27: ret
    */
    xp2::unimplemented(0x2285c20);
}

// XP2 pending 0x2285c30
void BuildingReplacesCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::BuildingReplaceReferenceCollection && replacesCollection) {
    /* XP2 assembly
    0x2285c30: jmp    1e26a20 <GameCore::Definition::Building::SetReplacesCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace>&&)@plt>
    */
    xp2::unimplemented(0x2285c30);
}

} // namespace xp2::GameCore::Definition
