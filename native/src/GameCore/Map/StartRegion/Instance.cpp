#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Generator.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/StartPositioner.hpp"
#include "GameCore/Map/StartRegion/Instance.hpp"

// Linux XP2 RVA 0x2d03e40
unsigned int GameCore::Map::StartRegion::Instance::GetFertility() const {
    return m_uiFertility;
}

// Linux XP2 RVA 0x2d03e50
void GameCore::Map::StartRegion::Instance::SetFertility(unsigned int uiFertility) {
    this->m_uiFertility = uiFertility;
}

// Linux XP2 RVA 0x2d12ef0
void GameCore::Map::StartRegion::Instance::SetUsed(bool bNewValue) {
    this->m_bUsed = bNewValue;
}

// Linux XP2 RVA 0x2d130a0
void GameCore::Map::StartRegion::Instance::SetChoppedNorthEdge(bool bNewValue) {
    this->m_bChoppedNorth = bNewValue;
}

// Linux XP2 RVA 0x2d130b0
void GameCore::Map::StartRegion::Instance::SetChoppedSouthEdge(bool bNewValue) {
    this->m_bChoppedSouth = bNewValue;
}

// Linux XP2 RVA 0x2d130c0
void GameCore::Map::StartRegion::Instance::SetChoppedEastEdge(bool bNewValue) {
    this->m_bChoppedEast = bNewValue;
}

// Linux XP2 RVA 0x2d130d0
void GameCore::Map::StartRegion::Instance::SetChoppedWestEdge(bool bNewValue) {
    this->m_bChoppedWest = bNewValue;
}

// Linux XP2 RVA 0x2d13150
bool GameCore::Map::StartRegion::Instance::WasChoppedNorthEdge() const {
    return m_bChoppedNorth;
}

// Linux XP2 RVA 0x2d13160
bool GameCore::Map::StartRegion::Instance::WasChoppedSouthEdge() const {
    return m_bChoppedSouth;
}

// Linux XP2 RVA 0x2d13170
bool GameCore::Map::StartRegion::Instance::WasChoppedEastEdge() const {
    return m_bChoppedEast;
}

// Linux XP2 RVA 0x2d13180
bool GameCore::Map::StartRegion::Instance::WasChoppedWestEdge() const {
    return m_bChoppedWest;
}

namespace GameCore::Map::StartRegion {

// Linux XP2 RVA 0x2d03de0
Instance::~Instance() = default;

} // namespace GameCore::Map::StartRegion
