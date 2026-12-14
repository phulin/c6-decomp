#include "GameCore/Map/Improvement/Manager.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Instance.hpp"

namespace GameCore::Map::Improvement {

// Linux XP2 RVA 0x2a3e8e0
void Manager::Initialize() {
    GetPropertyValueManager()->RegisterKey("Improvement");
}

// Linux XP2 RVA 0x2a3e900
Data::TypedVariantManager* Manager::GetPropertyValueManager() {
    return Map::GetInstance().grid.GetPropertyValueManager();
}

} // namespace GameCore::Map::Improvement
