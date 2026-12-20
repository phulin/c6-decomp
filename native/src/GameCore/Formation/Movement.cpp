#include "GameCore/Formation/Movement.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Formation/MovementCost/Values.hpp"
#include "GameCore/Formation/MovementPathFinder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Pathfinder/ResultNodeArray.hpp"
#include "GameCore/Pathfinder/WorkingNode.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::Formation {

// Linux XP2 RVA 0x2945f30
Movement::~Movement() = default;

} // namespace GameCore::Formation

// Linux XP2 RVA 0x2947670
uint GameCore::Formation::Movement::GetMaxPathFinders() const { return m_uiMaxPathFinders; }

// Linux XP2 RVA 0x2947500
void GameCore::Formation::Movement::PathUninitialize(const void *, GameCore::Pathfinder::Instance *) {}

// Linux XP2 RVA 0x2945150
int GameCore::Formation::Movement::BreadthFirstPathDest(int, int, const void *, GameCore::Pathfinder::Instance *) { return 0; }

// Linux XP2 RVA 0x2949730
int GameCore::Formation::Movement::BreadthFirstPathHeuristic(int, int, int, int, GameCore::FixedPoint) { return 0; }

// Linux XP2 RVA 0x2949050
bool GameCore::Formation::Movement::ConsumesAllMoves(const GameCore::Formation::Instance *, const GameCore::Map::Plot::Instance *, const GameCore::Map::Plot::Instance *, const GameCore::Map::Plot::Instance *) { return false; }

// Linux XP2 RVA 0x2949840
bool GameCore::Formation::Movement::CostsOnlyOne(const GameCore::Formation::Instance *, const GameCore::Map::Plot::Instance *, const GameCore::Map::Plot::Instance *, const GameCore::Map::Plot::Instance *) { return false; }
