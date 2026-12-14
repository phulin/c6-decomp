#include "GameCore/Definition/HeroClassUnitCommand.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fee90
void HeroClassUnitCommand::SetHeroClassType(const char* heroClassType) {
    m_HeroClassType = heroClassType ? heroClassType : "";
    m_HeroClassTypeHash = heroClassType ? GameCore::Utilities::MakeHash(heroClassType) : 0;
}

// Linux XP2 RVA 0x21feed0
void HeroClassUnitCommand::SetUnitCommandType(const char* unitCommandType) {
    m_UnitCommandType = unitCommandType ? unitCommandType : "";
    m_UnitCommandTypeHash = unitCommandType ? GameCore::Utilities::MakeHash(unitCommandType) : 0;
}

// Linux XP2 RVA 0x2239e10
HeroClassUnitCommand::HeroClassUnitCommand() = default;

// Linux XP2 RVA 0x227d280
// Linux XP2 RVA 0x227d2b0
HeroClassUnitCommand::~HeroClassUnitCommand() = default;

// Linux XP2 RVA 0x231ca20
void HeroClassUnitCommand::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
