#include "GameCore/Player/Stats.hpp"
#include "GameAttribute.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Game/PlayerRandomDamageArray.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b7f0e0
Stats::~Stats() {
    Uninitialize();
}

// Linux XP2 RVA 0x2b83690
TrackedValue & Stats::ChangeDiplomaticVictoryPoints() {
    return m_iDiplomaticVictoryPoints.edit();
}

} // namespace GameCore::Player
