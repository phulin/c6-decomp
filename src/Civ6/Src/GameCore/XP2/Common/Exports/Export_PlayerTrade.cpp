#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerTrade.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerTrade_Reflection.h"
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
