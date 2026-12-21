#include "GameCore/Unit/Operations/Node.hpp"
#include "AutoVariableString.hpp"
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

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da30b0
Node::Node() : iPushTurn(0) {}

} // namespace GameCore::Unit::Operations
