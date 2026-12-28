#pragma once
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Definition/UnitCommandCollection.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Phase/Processor.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Commands/BaseHandler.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Platform/Memory.hpp"
inline void GameCore::Unit::Commands::Manager::Reset() {
}
inline void GameCore::Unit::Commands::Manager::RegisterCommands() {
}
namespace GameCore::Unit::Commands {
inline Manager* Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.cpp",
        30, 51, 0) Manager();
}
}
