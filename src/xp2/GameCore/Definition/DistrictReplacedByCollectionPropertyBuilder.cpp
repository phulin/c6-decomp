#include "xp2/GameCore/Definition/DistrictReplacedByCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228f1a0
const char * DistrictReplacedByCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228f1a0: lea    rax,[rip+0xbbb6da]        # 2e4a881 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x14c61>
    0x228f1a7: ret
    */
    xp2::unimplemented(0x228f1a0);
}

// XP2 pending 0x228f230
void DistrictReplacedByCollectionPropertyBuilder::AssignProperty(GameCore::Definition::District * district, GameCore::Definition::DistrictReplaceReferenceCollection && replacedByCollection) {
    /* XP2 assembly
    0x228f230: jmp    1e93e30 <GameCore::Definition::District::SetReplacedByCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace>&&)@plt>
    */
    xp2::unimplemented(0x228f230);
}

} // namespace xp2::GameCore::Definition
