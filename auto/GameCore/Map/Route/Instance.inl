#pragma once
#include "GameCore/Map/Route/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
namespace GameCore::Map::Route {
inline Instance::Instance(GameCore::Map::Plot::Instance * pkOwner)
    : m_pkOwner(pkOwner) {}
}
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantKeyedContainer.hpp"
#include "GameCore/Map/Route/Connections.hpp"
namespace GameCore::Map {
inline Route::Connections Route::Instance::GetExplicitConnections() const {
    const auto* value = GetProperties().FindVariant(0x4aacad17u);
    if (value) return Route::Connections(static_cast<std::uint64_t>(*value));
    return Route::Connections();
}
}
namespace GameCore::Map {
inline const GameCore::Map::Route::Instance::PropertyMap & Route::Instance::GetProperties() const {
    return m_pkOwner->GetDynamicProperties(GameCore::Map::Properties::Route);
}
}
namespace GameCore::Map {
inline GameCore::Map::Route::Instance::PropertyMap & Route::Instance::EditProperties() {
    return m_pkOwner->EditDynamicProperties(GameCore::Map::Properties::Route);
}
}
