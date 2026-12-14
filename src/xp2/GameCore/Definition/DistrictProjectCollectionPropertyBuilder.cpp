#include "xp2/GameCore/Definition/DistrictProjectCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228ee80
const char * DistrictProjectCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228ee80: lea    rax,[rip+0xbbb96b]        # 2e4a7f2 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x14bd2>
    0x228ee87: ret
    */
    xp2::unimplemented(0x228ee80);
}

// XP2 pending 0x228eec0
void DistrictProjectCollectionPropertyBuilder::AssignProperty(GameCore::Definition::District * district, GameCore::Definition::ProjectReferenceCollection && projectCollection) {
    /* XP2 assembly
    0x228eec0: jmp    1f70ce0 <GameCore::Definition::District::SetProjectCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>&&)@plt>
    */
    xp2::unimplemented(0x228eec0);
}

} // namespace xp2::GameCore::Definition
