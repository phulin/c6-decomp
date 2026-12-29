#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Formation.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include <cassert>

int main() {
    GameCore::Unit::Commands::Request unit;
    assert(unit.eCommand == GameCore::UnitCommandTypes::NO_COMMAND);
    assert(!unit.pkParameters && !unit.bFromUser && unit.iFlags == 0);
    GameCore::City::Commands::Request city;
    assert(city.eCommand == GameCore::CityCommandTypes::NO_CITY_COMMAND);
    assert(!city.pkParameters && !city.bFromUser && city.iFlags == 0);

    using GameCore::Unit::Commands::EnterFormation;
    assert(!EnterFormation::GetParameters(unit.pkParameters));
    assert(!EnterFormation::EditParameters(unit.pkParameters));
    auto copy = unit;
    copy.iFlags = 7;
    copy.bFromUser = true;
    assert(unit.iFlags == 0 && !unit.bFromUser);
}
