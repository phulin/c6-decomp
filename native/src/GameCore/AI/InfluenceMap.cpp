#include "GameCore/Map/Instance.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/UnitInfluenceJob.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "Platform/CriticalSection.hpp"
#include "Platform/JobSet.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2140fe0
InfluenceMap::~InfluenceMap() {
    Uninitialize();
}

// Linux XP2 RVA 0x2141db0
int InfluenceMap::GetInfluence(const GameCore::PlotCoord & plot) const {
    return GetInfluence(Context::Globals::GetMap()->GetPlotIndex(plot));
}

} // namespace GameCore::AI
