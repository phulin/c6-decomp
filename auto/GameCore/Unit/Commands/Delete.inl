#pragma once
#include "GameCore/Unit/Commands/Delete.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Rules/Combat/Functions.hpp"
#include "GameCore/Rules/Combat/Instance.hpp"
#include "GameCore/Unit/GreatPerson.hpp"
#include "GameCore/Unit/Manager.hpp"
namespace GameCore::Unit::Commands {
inline Delete* Delete::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_COMMANDS("Unit_Commands_Delete.cpp"),
        28, 51, 0) Delete();
}
}
namespace GameCore::Unit::Commands {
inline Delete::Delete() {
    m_uiCommandTypeHash = Types::DELETE;
}
}
