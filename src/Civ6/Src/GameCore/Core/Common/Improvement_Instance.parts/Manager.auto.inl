#pragma once
#include "Civ6/Src/GameCore/Core/Common/Improvement_Instance.h"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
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
