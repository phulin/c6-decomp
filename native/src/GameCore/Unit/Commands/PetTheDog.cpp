#include "GameCore/Unit/Commands/PetTheDog.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d8df10
GameCore::Unit::Commands::PetTheDog * PetTheDog::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_PetTheDog.cpp",
        24, 51, 0) PetTheDog();
}

// Linux XP2 RVA 0x2d8de90
void PetTheDog::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d8df50
PetTheDog::PetTheDog() {
    m_uiCommandTypeHash = Types::PET_THE_DOG;
    m_eValidUnit = UnitTypes::NO_UNIT;
    m_bCheckedForCat = false;
    m_bCatEnabled = false;
}

} // namespace GameCore::Unit::Commands
