#include "xp2/GameCore/Definition/DistrictReplacesCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228f520
const char * DistrictReplacesCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228f520: lea    rax,[rip+0xbbb3f7]        # 2e4a91e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x14cfe>
    0x228f527: ret
    */
    xp2::unimplemented(0x228f520);
}

// XP2 pending 0x228f530
void DistrictReplacesCollectionPropertyBuilder::AssignProperty(GameCore::Definition::District * district, GameCore::Definition::DistrictReplaceReferenceCollection && replacesCollection) {
    /* XP2 assembly
    0x228f530: jmp    1e553a0 <GameCore::Definition::District::SetReplacesCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace>&&)@plt>
    */
    xp2::unimplemented(0x228f530);
}

} // namespace xp2::GameCore::Definition
