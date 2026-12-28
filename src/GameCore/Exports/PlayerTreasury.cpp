#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/PlayerTreasury.hpp"
#include "GameCore/Cache/Player/Treasury.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/PlayerTreasury/Reflection/Variants1.hpp"
#include "au/GameCore/Exports/PlayerTreasury.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c90dd0
PlayerTreasury::PlayerTreasury(GameCore::Player::Treasury * pkTreasury)
    : m_pkPlayerTreasury(pkTreasury), m_pkCachePlayerTreasury(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c90e10
PlayerTreasury::PlayerTreasury(const GameCore::Cache::Player::Treasury * pkTreasury)
    : m_pkPlayerTreasury(nullptr), m_pkCachePlayerTreasury(pkTreasury), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c90ec0
void PlayerTreasury::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c910c0
unsigned int PlayerTreasury::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c910d0
unsigned int PlayerTreasury::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c90db0
void PlayerTreasury::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c90dc0
void * PlayerTreasury::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}


// Linux XP2 RVA 0x2c90e60
void * PlayerTreasury::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IPlayerTreasury1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IPlayerTreasury1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {
PlayerTreasury::~PlayerTreasury() = default;
}

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c91070
void PlayerTreasury::FillCache(GameCore::PlayerTreasury::Reflection::Variants1 * pkBuffer) const {
    GameCore::Cache::Player::Treasury::Fill(m_pkPlayerTreasury, pkBuffer);
}

// Linux XP2 RVA 0x2c90f70
int PlayerTreasury::GetBuildingMaintenance() const {
    if (m_pkPlayerTreasury) return m_pkPlayerTreasury->GetBuildingMaintenance();
    return m_pkCachePlayerTreasury->GetBuildingMaintenance();
}

// Linux XP2 RVA 0x2c90f90
int PlayerTreasury::GetDistrictMaintenance() const {
    if (m_pkPlayerTreasury) return m_pkPlayerTreasury->GetDistrictMaintenance();
    return m_pkCachePlayerTreasury->GetDistrictMaintenance();
}

// Linux XP2 RVA 0x2c90fb0
int PlayerTreasury::GetUnitMaintenance() const {
    if (m_pkPlayerTreasury) return m_pkPlayerTreasury->GetUnitMaintenance();
    return m_pkCachePlayerTreasury->GetUnitMaintenance();
}

// Linux XP2 RVA 0x2c90fd0
int PlayerTreasury::GetWMDMaintenance() const {
    if (m_pkPlayerTreasury) return m_pkPlayerTreasury->GetWMDMaintenance();
    return m_pkCachePlayerTreasury->GetWMDMaintenance();
}

} // namespace GameCore::Exports
