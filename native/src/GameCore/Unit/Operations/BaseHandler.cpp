#include "GameCore/Context/Globals.hpp"
#include "GameCore/Lua/Args/Handle.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/SkipTurn.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Utilities/Queue.hpp"
#include "GameCore/Unit/Operations/BaseHandler.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/SharedParameters/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/ProcessingData.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "Localization/String.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2d95660
bool GameCore::Unit::Operations::BaseHandler::CanBeInterrupted() const {
    return true;
}

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d95600
BaseHandler::BaseHandler() = default;

} // namespace GameCore::Unit::Operations
