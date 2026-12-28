#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/PlayerTrade.hpp"
#include "GameCore/Cache/Player/Trade.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/PlayerTrade/Reflection/Variants1.hpp"
#include "au/GameCore/Exports/PlayerTrade.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c90bf0
PlayerTrade::PlayerTrade(GameCore::Player::Trade * pkTrade)
    : m_pkPlayerTrade(pkTrade), m_pkCachePlayerTrade(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c90c30
PlayerTrade::PlayerTrade(const GameCore::Cache::Player::Trade * pkTrade)
    : m_pkPlayerTrade(nullptr), m_pkCachePlayerTrade(pkTrade), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c90ce0
void PlayerTrade::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c90d80
unsigned int PlayerTrade::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c90d90
unsigned int PlayerTrade::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c90bd0
void PlayerTrade::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c90be0
void * PlayerTrade::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}


// Linux XP2 RVA 0x2c90c80
void * PlayerTrade::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IPlayerTrade1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IPlayerTrade1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {
PlayerTrade::~PlayerTrade() = default;
}

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c90d30
void PlayerTrade::FillCache(GameCore::PlayerTrade::Reflection::Variants1 * pkBuffer) {
    GameCore::Cache::Player::Trade::Fill(m_pkPlayerTrade, pkBuffer);
}

// Linux XP2 RVA 0x2c90cf0
int PlayerTrade::GetNumOutgoingRoutes() {
    if (m_pkPlayerTrade) return m_pkPlayerTrade->CountOutgoingRoutes();
    return m_pkCachePlayerTrade->GetNumOutgoingRoutes();
}

// Linux XP2 RVA 0x2c90d10
int PlayerTrade::GetOutgoingRouteCapacity() {
    if (m_pkPlayerTrade) return m_pkPlayerTrade->GetOutgoingRouteCapacity();
    return m_pkCachePlayerTrade->GetOutgoingRouteCapacity();
}

} // namespace GameCore::Exports
