#include "xp2/GameCore/Definition/LeaderReligionCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2299770
const char * LeaderReligionCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2299770: lea    rax,[rip+0xbb73b4]        # 2e50b2b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1af0b>
    0x2299777: ret
    */
    xp2::unimplemented(0x2299770);
}

// XP2 pending 0x2299780
void LeaderReligionCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Leader * leader, GameCore::Definition::ReligionReferenceCollection && religionCollection) {
    /* XP2 assembly
    0x2299780: jmp    1e66ea0 <GameCore::Definition::Leader::SetReligionCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion>&&)@plt>
    */
    xp2::unimplemented(0x2299780);
}

} // namespace xp2::GameCore::Definition
