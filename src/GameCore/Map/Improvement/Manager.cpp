#include "GameCore/Map/Improvement/Manager.hpp"
#include "Data/TypedVariantManager.hpp"
#include "GameCore/Map/Instance.hpp"
#include "au/GameCore/Map/Improvement/Manager.cpp.h"

namespace GameCore::Map::Improvement {

// Linux XP2 RVA 0x2a3e8e0
void Manager::Initialize() {
    GetPropertyValueManager()->RegisterKey("Improvement");
}

} // namespace GameCore::Map::Improvement

#include "GameCore/Map/Functions.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x2a3e900
Data::TypedVariantManager * Improvement::Manager::GetPropertyValueManager() {
    return Map::GetInstance().GetPropertyValueManager();
}

} // namespace GameCore::Map
