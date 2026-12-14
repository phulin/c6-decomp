#include "xp2/GameCore/Definition/TechnologyPrereqPrereqTechReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2322780
const char * TechnologyPrereqPrereqTechReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2322780: lea    rax,[rip+0xb343fa]        # 2e56b81 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x20f61>
    0x2322787: ret
    */
    xp2::unimplemented(0x2322780);
}

// XP2 pending 0x2322790
void TechnologyPrereqPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::TechnologyPrereq * technologyPrereq, const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x2322790: jmp    1f330d0 <GameCore::Definition::TechnologyPrereq::SetPrereqTechReference(GameCore::Definition::Technology const*)@plt>
    */
    xp2::unimplemented(0x2322790);
}

} // namespace xp2::GameCore::Definition
