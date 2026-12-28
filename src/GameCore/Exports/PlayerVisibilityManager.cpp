#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/PlayerVisibilityManager.hpp"
#include "GameCore/Cache/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Interfaces/IPlayerVisibility1.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "au/GameCore/Exports/PlayerVisibilityManager.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c91970
PlayerVisibilityManager::PlayerVisibilityManager(GameCore::Map::Player::Visibility::Manager * pkPlayerVisibilityManager)
    : m_pkPlayerVisibilityManager(pkPlayerVisibilityManager), m_pkCachePlayerVisibilityManager(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c919b0
PlayerVisibilityManager::PlayerVisibilityManager(const GameCore::Cache::Map::Player::Visibility::Manager * pkPlayerVisibilityManager)
    : m_pkPlayerVisibilityManager(nullptr), m_pkCachePlayerVisibilityManager(pkPlayerVisibilityManager), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c91a60
void PlayerVisibilityManager::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c91e70
unsigned int PlayerVisibilityManager::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c91e80
unsigned int PlayerVisibilityManager::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c91950
void PlayerVisibilityManager::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c91960
void * PlayerVisibilityManager::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}


// Linux XP2 RVA 0x2c91a00
void * PlayerVisibilityManager::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IPlayerVisibilityManager1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IPlayerVisibilityManager1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {
PlayerVisibilityManager::~PlayerVisibilityManager() = default;
}
