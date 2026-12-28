#pragma once
#include "GameCore/Unit/Commands/Cancel.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Commands/PetTheDog.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Commands/XP2/NameUnit.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "Platform/Memory.hpp"
namespace GameCore::Unit::Commands {
inline GameCore::Unit::Commands::Cancel * Cancel::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Cancel.cpp",
        16, 51, 0) Cancel();
}
}
namespace GameCore::Unit::Commands {
inline Cancel::Cancel() {
    m_uiCommandTypeHash = Types::CANCEL;
}
}
namespace GameCore::Unit::Commands {
inline Request Cancel::MakeRequest() {
    Request request;
    request.eCommand = Manager::Get().GetHandlerIDFromHash(Types::CANCEL);
    return request;
}
}
