#include "GameCore/Trade/Movement.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Pathfinder/ResultNodeArray.hpp"
#include "GameCore/Pathfinder/WorkingNode.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Trade/MovementPathFinder.hpp"

// Linux XP2 RVA 0x2c10230
uint GameCore::Trade::Movement::GetMaxPathFinders() const {
    return m_uiMaxPathFinders;
}
