#include "GameCore/Map/StartPositioner.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Generator.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/StartPosInfo.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x2d0e820
void StartPositioner::DivideContinentIntoRegions(GameCore::Map::StartRegion::Instance & region, bool major) {
    SubdivideRegion(region, major);
}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2d0cf00
StartPositioner::~StartPositioner() = default;

} // namespace GameCore::Map
