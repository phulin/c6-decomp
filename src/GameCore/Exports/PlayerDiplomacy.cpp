#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/PlayerDiplomacy.hpp"
#include "GameCore/Cache/Player/Diplomacy.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.inl"
#include "GameCore/PlayerDiplomacy/Reflection/Variants1.hpp"
#include "Platform/Functions.hpp"
#include "Platform/Math.inl"
#include "au/GameCore/Exports/PlayerDiplomacy.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8eca0
PlayerDiplomacy::PlayerDiplomacy(GameCore::Player::Diplomacy * pkDiplomacy)
    : m_pkPlayerDiplomacy(pkDiplomacy), m_pkCachePlayerDiplomacy(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8ecf0
PlayerDiplomacy::PlayerDiplomacy(const GameCore::Cache::Player::Diplomacy * pkDiplomacy)
    : m_pkPlayerDiplomacy(nullptr), m_pkCachePlayerDiplomacy(pkDiplomacy), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8edd0
void PlayerDiplomacy::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c8f190
unsigned int PlayerDiplomacy::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c8f1c0
unsigned int PlayerDiplomacy::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    operator delete(this);
    return 0;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8ec80
void PlayerDiplomacy::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c8ec90
void * PlayerDiplomacy::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c8ed40
void * PlayerDiplomacy::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IPlayerDiplomacy1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IPlayerDiplomacy1*>(this);
    }
    if (guidInterface == Interfaces::IPlayerDiplomacy2::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IPlayerDiplomacy2*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c8ee40
int PlayerDiplomacy::GetMinAllianceLevel() const {
    if (m_pkPlayerDiplomacy) {
        int lowest = 0;
        const auto player = m_pkPlayerDiplomacy->GetPlayer().GetID();
        for (auto* const& other : GameCore::Context::Globals::GetPlayerManager().GetAliveMajors()) {
            if (!other || other->GetID() == player) continue;
            const int level = m_pkPlayerDiplomacy->GetAllianceLevelWithPlayer(other->GetID());
            if (level == 0) continue;
            lowest = lowest == 0 ? level : Platform::Min(lowest, level);
        }
        return lowest;
    }
    return 0;
}

// Linux XP2 RVA 0x2c8ef30
int PlayerDiplomacy::GetMaxAllianceLevel() const {
    if (m_pkPlayerDiplomacy) {
        int highest = 0;
        const auto player = m_pkPlayerDiplomacy->GetPlayer().GetID();
        for (auto* const& other : GameCore::Context::Globals::GetPlayerManager().GetAliveMajors()) {
            if (!other || other->GetID() == player) continue;
            const int level = m_pkPlayerDiplomacy->GetAllianceLevelWithPlayer(other->GetID());
            if (level == 0) continue;
            highest = highest == 0 ? level : Platform::Max(highest, level);
        }
        return highest;
    }
    return 0;
}

// Linux XP2 RVA 0x2c8f020
float PlayerDiplomacy::GetAverageAllianceLevel() const {
    if (m_pkPlayerDiplomacy) {
        float alliances = 0.0f;
        int total = 0;
        const auto player = m_pkPlayerDiplomacy->GetPlayer().GetID();
        for (auto* const& other : GameCore::Context::Globals::GetPlayerManager().GetAliveMajors()) {
            if (!other || other->GetID() == player) continue;
            const int level = m_pkPlayerDiplomacy->GetAllianceLevelWithPlayer(other->GetID());
            if (level != 0) alliances += 1.0f;
            total += level;
        }
        return alliances == 0.0f ? 0.0f : total / alliances;
    }
    return 0.0f;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8ee30
void PlayerDiplomacy::FillCache(GameCore::PlayerDiplomacy::Reflection::Variants1 * pkBuffer) {
    GameCore::Cache::Player::Diplomacy::Fill(m_pkPlayerDiplomacy, pkBuffer);
}

// Linux XP2 RVA 0x2c8edf0
bool PlayerDiplomacy::IsAtWarWith(GameCore::PlayerTypes ePlayer) const {
    if (m_pkPlayerDiplomacy) return m_pkPlayerDiplomacy->IsAtWarWith(ePlayer);
    return m_pkCachePlayerDiplomacy->IsAtWarWith(ePlayer);
}

// Linux XP2 RVA 0x2c8ee10
bool PlayerDiplomacy::IsEnforcingBorders(GameCore::PlayerTypes ePlayer) const {
    if (m_pkPlayerDiplomacy) return m_pkPlayerDiplomacy->IsEnforcingBorders(ePlayer);
    return m_pkCachePlayerDiplomacy->IsEnforcingBorders(ePlayer);
}

} // namespace GameCore::Exports
