#include "GameCore/Map/IInstance.hpp"
#include "Data/TypedVariantManager.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Map/Area/Container.hpp"
#include "GameCore/Map/CityContainer.hpp"
#include "GameCore/Map/Component/IInstance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Landmass/Container.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Region/Container.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/PlotYieldData.hpp"
#include "HEXVec_i.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2a44510
void GameCore::Map::IInstance::RegisterComponents() {
}

namespace GameCore::Map {

// Linux XP2 RVA 0x2799070
bool IInstance::IsPlot(uint index) const {
    return index < GetPlotCount();
}

// Linux XP2 RVA 0x2a44690
int IInstance::GetMaxPlotDistance() const {
    const auto x = IsWrapX() ? GetGridWidth() / 2 : GetGridWidth() - 1;
    const auto y = IsWrapY() ? GetGridHeight() / 2 : GetGridHeight() - 1;
    return std::max(1, GetPlotDistance(0, 0, x, y));
}

// Linux XP2 RVA 0x2a459a0
::Data::TypedVariantManager * IInstance::GetPropertyValueManager() const {
    return Data::TypedVariantManager::GetDefault();
}

} // namespace GameCore::Map

// Linux XP2 RVA 0x2036a60
int GameCore::Map::IInstance::GetPlotCount() const {
    return m_kConstants.m_iGridSize;
}
