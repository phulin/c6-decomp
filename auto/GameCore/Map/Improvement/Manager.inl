#pragma once
#include "GameCore/Map/Improvement/Manager.hpp"
#include "Data/TypedVariantManager.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Functions.hpp"
namespace GameCore::Map::Improvement {
inline void Manager::Initialize() {
    GetPropertyValueManager()->RegisterKey("Improvement");
}
}
namespace GameCore::Map {
inline Data::TypedVariantManager * Improvement::Manager::GetPropertyValueManager() {
    return Map::GetInstance().GetPropertyValueManager();
}
}
