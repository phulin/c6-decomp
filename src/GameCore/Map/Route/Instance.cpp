#include "GameCore/Map/Route/Instance.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantKeyedContainer.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Connections.hpp"

namespace GameCore::Map::Route {

// Linux XP2 RVA 0x2bcae80
Instance::Instance(GameCore::Map::Plot::Instance * pkOwner)
    : m_pkOwner(pkOwner) {}

} // namespace GameCore::Map::Route

namespace GameCore::Map {

// Linux XP2 RVA 0x2bcf310
Route::Connections Route::Instance::GetExplicitConnections() const {
    const auto* value = GetProperties().FindVariant(0x4aacad17u);
    if (value) return Route::Connections(static_cast<std::uint64_t>(*value));
    return Route::Connections();
}

// Linux XP2 RVA 0x2bcf360
const GameCore::Map::Route::Instance::PropertyMap & Route::Instance::GetProperties() const {
    return m_pkOwner->GetDynamicProperties(Properties::Route);
}

// Linux XP2 RVA 0x2bcf380
GameCore::Map::Route::Instance::PropertyMap & Route::Instance::EditProperties() {
    return m_pkOwner->EditDynamicProperties(Properties::Route);
}

} // namespace GameCore::Map
