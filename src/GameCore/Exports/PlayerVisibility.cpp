#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/PlayerVisibility.hpp"
#include "GameCore/Cache/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "au/GameCore/Exports/PlayerVisibility.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c914e0
PlayerVisibility::PlayerVisibility(GameCore::Map::Player::Visibility::Instance * pkPlayerVisibility)
    : m_pkPlayerVisibility(pkPlayerVisibility), m_pkCachePlayerVisibility(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c91520
PlayerVisibility::PlayerVisibility(const GameCore::Cache::Map::Player::Visibility::Instance * pkPlayerVisibility)
    : m_pkPlayerVisibility(nullptr), m_pkCachePlayerVisibility(pkPlayerVisibility), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c915d0
void PlayerVisibility::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c91840
unsigned int PlayerVisibility::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c91850
unsigned int PlayerVisibility::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c914c0
void PlayerVisibility::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c914d0
void * PlayerVisibility::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}


// Linux XP2 RVA 0x2c91570
void * PlayerVisibility::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IPlayerVisibility1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IPlayerVisibility1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {
PlayerVisibility::~PlayerVisibility() = default;
}
