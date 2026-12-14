#include "GameCore/Definition/HeroClassUnitCommand.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fee90
void HeroClassUnitCommand::SetHeroClassType(const char* heroClassType) {
    m_HeroClassType = heroClassType ? heroClassType : "";
    m_HeroClassTypeHash = heroClassType ? c6::initialization::MakeHash(heroClassType) : 0;
}

// Linux XP2 RVA 0x21feed0
void HeroClassUnitCommand::SetUnitCommandType(const char* unitCommandType) {
    m_UnitCommandType = unitCommandType ? unitCommandType : "";
    m_UnitCommandTypeHash = unitCommandType ? c6::initialization::MakeHash(unitCommandType) : 0;
}

// Linux XP2 RVA 0x2239e10
HeroClassUnitCommand::HeroClassUnitCommand() = default;

// Linux XP2 RVA 0x227d280
// Linux XP2 RVA 0x227d2b0
HeroClassUnitCommand::~HeroClassUnitCommand() = default;

// XP2 pending 0x231ca20
void HeroClassUnitCommand::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231ca20: ret
    */
    xp2::unimplemented(0x231ca20);
}

} // namespace GameCore::Definition
