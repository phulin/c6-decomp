#include "GameCore/Map/Plot/Instance.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariantKeyedContainer.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/Map/Feature/Instance.hpp"
#include "GameCore/Map/FeatureLayout.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Improvement/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Landmass/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Reflection/CityAttributes1.hpp"
#include "GameCore/Map/Reflection/RiverInfo1.hpp"
#include "GameCore/Map/Region/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Map/Route/Instance.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Rules/Yields/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Map::Plot {

// Linux XP2 RVA 0x2bca6d0
const GameCore::Map::Improvement::Instance Instance::GetImprovement() const {
    return Improvement::Instance(const_cast<Instance*>(this));
}

// Linux XP2 RVA 0x2bcaa30
GameCore::Map::Improvement::Instance Instance::EditImprovement() {
    return Improvement::Instance(this);
}

// Linux XP2 RVA 0x2bcaa50
const GameCore::Map::Route::Instance Instance::GetRoute() const {
    return Route::Instance(const_cast<Instance*>(this));
}

// Linux XP2 RVA 0x2bcaa70
GameCore::Map::Route::Instance Instance::EditRoute() {
    return Route::Instance(this);
}

} // namespace GameCore::Map::Plot

// Linux XP2 RVA 0x2002a50
const GameCore::Map::Region::Instance* GameCore::Map::Plot::Instance::GetRegion() const {
    return m_pkRegion;
}
