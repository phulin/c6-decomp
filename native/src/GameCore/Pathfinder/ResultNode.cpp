#include "GameCore/Pathfinder/ResultNode.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Lua/Args/Handle.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Pathfinder/WorkingNode.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/SkipTurn.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Utilities/Queue.hpp"

// Linux XP2 RVA 0x27b3af0
int GameCore::Pathfinder::ResultNode::GetTurns() const {
    return m_iData2;
}

namespace GameCore::Pathfinder {

// Linux XP2 RVA 0x26b17d0
ResultNode::ResultNode() { Clear(); }

} // namespace GameCore::Pathfinder
