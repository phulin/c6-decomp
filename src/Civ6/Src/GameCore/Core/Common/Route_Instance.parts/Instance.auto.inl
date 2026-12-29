#pragma once
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
namespace GameCore::Map::Route {
inline Instance::Instance(GameCore::Map::Plot::Instance * pkOwner)
    : m_pkOwner(pkOwner) {}
}
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Map_Route.h"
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
