#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/Feature/Volcano.hpp"
#include "GameCore/Map/Generator.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Landmass/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Terrain/LandmassContinentPair.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Random.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "RecycledIDContainer.hpp"

namespace GameCore::Map::Terrain {

// Linux XP2 RVA 0x2cce6d0
Builder::FeatureCheckOptions::CheckMultiTiled::CheckMultiTiled(GameCore::Map::Terrain::Builder::FeatureCheckOptions::CheckMultiTiled::Value value)
    : bValue(value) {}

// Linux XP2 RVA 0x2cce6e0
Builder::FeatureCheckOptions::IgnoreExistingFeature::IgnoreExistingFeature(GameCore::Map::Terrain::Builder::FeatureCheckOptions::IgnoreExistingFeature::Value value)
    : bValue(value) {}

} // namespace GameCore::Map::Terrain

namespace GameCore::Map::Terrain {

// Linux XP2 RVA 0x2cce660
GameCore::Map::Terrain::Builder::FeatureCheckOptions::IgnoreExistingFeature & Builder::FeatureCheckOptions::IgnoreExistingFeature::operator=(bool state) {
    bValue = Value(state);
    return *this;
}

// Linux XP2 RVA 0x2cce670
GameCore::Map::Terrain::Builder::FeatureCheckOptions::CheckMultiTiled & Builder::FeatureCheckOptions::CheckMultiTiled::operator=(bool state) {
    bValue = Value(state);
    return *this;
}

} // namespace GameCore::Map::Terrain
