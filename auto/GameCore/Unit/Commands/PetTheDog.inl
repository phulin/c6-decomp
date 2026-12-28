#pragma once
#include "GameCore/Unit/Commands/PetTheDog.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/LayeredPlotCoord.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Reporting/Value.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Localization/Functions.hpp"
#include "Platform/Memory.hpp"
namespace GameCore::Unit::Commands {
inline GameCore::Unit::Commands::PetTheDog * PetTheDog::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_PetTheDog.cpp",
        24, 51, 0) PetTheDog();
}
}
namespace GameCore::Unit::Commands {
inline void PetTheDog::Register() {
    Manager{}.Edit().Register(Create());
}
}
namespace GameCore::Unit::Commands {
inline PetTheDog::PetTheDog() {
    m_uiCommandTypeHash = Types::PET_THE_DOG;
    m_eValidUnit = UnitTypes::NO_UNIT;
    m_bCheckedForCat = false;
    m_bCatEnabled = false;
}
}
namespace GameCore::Unit::Commands {
inline void PetTheDog::Start(GameCore::Unit::Instance* pkUnit,
                      const GameCore::Unit::Commands::Command& kCommand) {
    GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    if (GameCore::Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        GameCore::Reporting::Event::Send(0xb6b48d9cu,
                                         pkUnit->GetX(), pkUnit->GetY());
    }
    if (GameCore::Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit->GetLocation())) {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0x981a9186u, 0xe8cb814eu),
            GameCore::Reporting::Value(0xf0548bb7u, pkUnit->GetComponentID()),
            GameCore::Reporting::Value(0x6e3a8f43u,
                GameCore::Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit->GetLocation())));
    }
    BaseHandler::Start(pkUnit, kCommand);
}
}
