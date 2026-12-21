#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Portal/AreaInstance.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Map::Route::Portal {

// Linux XP2 RVA 0x2bcf960
bool AreaInstance::AddSourceAt(int index) {
    if (!Instance::AddSourceAt(index)) return false;
    AttachAreas();
    return true;
}

} // namespace GameCore::Map::Route::Portal

namespace GameCore::Map {

// Linux XP2 RVA 0x2bd1100
const GameCore::Map::Route::Portal::AreaInstance::AreaArray & Route::Portal::AreaInstance::GetAreas() const {
    return m_kAreas;
}

} // namespace GameCore::Map

namespace GameCore::Map::Route::Portal {

// Linux XP2 RVA 0x2bcf980
void AreaInstance::AttachAreas() {
    const auto& map = Map::GetInstance();
    for (int index : m_aSourcePlots) {
        const auto* plot = map.GetPlot(index);
        if (!plot) continue;
        const auto* area = plot->GetArea();
        if (area->IsMountains() && !LinksArea(area)) AddArea(area);
    }
}

} // namespace GameCore::Map::Route::Portal
