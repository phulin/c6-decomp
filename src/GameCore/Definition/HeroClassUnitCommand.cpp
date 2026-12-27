#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/HeroClassUnitCommand.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/HeroClassUnitCommand.cpp.h"









namespace GameCore::Definition {

// Linux XP2 RVA 0x21fee90
void HeroClassUnitCommand::SetHeroClassType(const char * heroClassType) {
    if (heroClassType) {
        m_HeroClassType = heroClassType;
        m_HeroClassTypeHash = GameCore::Utilities::MakeHash(heroClassType);
    } else {
        m_HeroClassType.Empty();
        m_HeroClassTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21feed0
void HeroClassUnitCommand::SetUnitCommandType(const char * unitCommandType) {
    if (unitCommandType) {
        m_UnitCommandType = unitCommandType;
        m_UnitCommandTypeHash = GameCore::Utilities::MakeHash(unitCommandType);
    } else {
        m_UnitCommandType.Empty();
        m_UnitCommandTypeHash = 0;
    }
}















} // namespace GameCore::Definition
