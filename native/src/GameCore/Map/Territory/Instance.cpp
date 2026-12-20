#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Map/Territory/Instance.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2ccf6f0
int GameCore::Map::Territory::Instance::GetID() const {
    return m_iID;
}

// Linux XP2 RVA 0x2ccf710
int GameCore::Map::Territory::Instance::GetPlotCount() const {
    return m_iPlotCount;
}

// Linux XP2 RVA 0x2ccf720
int GameCore::Map::Territory::Instance::GetRiverEdgeCount() const {
    return m_iRiverEdgeCount;
}

// Linux XP2 RVA 0x2ccf730
int GameCore::Map::Territory::Instance::GetTotalNaturalWonders() const {
    return m_iNaturalWonderCount;
}

// Linux XP2 RVA 0x2ccf740
bool GameCore::Map::Territory::Instance::IsLake() const {
    return m_bIsLake;
}

// Linux XP2 RVA 0x2ccf750
bool GameCore::Map::Territory::Instance::IsSea() const {
    return m_bIsSea;
}

// Linux XP2 RVA 0x2ccf760
int GameCore::Map::Territory::Instance::GetTotalFeatures() const {
    return m_iFeatureCount;
}

namespace GameCore::Map::Territory {

// Linux XP2 RVA 0x2d04280
void Instance::Uninitialize() { Reset(); }

// Linux XP2 RVA 0x2d044f0
int Instance::GetMaxLatitude() const {
    int top, bottom;
    GetTopAndBottomLatitudes(&top, &bottom);
    return std::max(top, bottom);
}

// Linux XP2 RVA 0x2d04510
int Instance::GetMinLatitude() const {
    int top, bottom;
    GetTopAndBottomLatitudes(&top, &bottom);
    return std::min(top, bottom);
}

} // namespace GameCore::Map::Territory

namespace GameCore::Map::Territory {

// Linux XP2 RVA 0x2d04130
Instance::Instance() = default;

// Linux XP2 RVA 0x2d04190
Instance::~Instance() = default;

} // namespace GameCore::Map::Territory
