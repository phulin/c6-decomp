#pragma once
#include "GameCore/WorldBuilder/City/Serializer.hpp"
#include "GameCore/WorldBuilder/Map/Serializer.hpp"
#include "GameCore/WorldBuilder/Player/Serializer.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.inl"
namespace GameCore::WorldBuilder::City {
inline GameCore::City::Instance* Serializer::SerializedIDToCityInstance(int id) {
    if (id >= 0) return GameCore::City::CManager::EditCityAt(static_cast<uint>(id));
    return nullptr;
}
}
