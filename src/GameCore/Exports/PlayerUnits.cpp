#include "GameCore/Interfaces/IPlayerUnits1.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Functions.hpp"
#include "GameCore/Cache/Unit/Instance.hpp"
#include "GameCore/Player/Units.inl"
#include "GameCore/Functions.hpp"
#include "GameCore/IDType.hpp"
#include "GameCore/Exports/Unit.hpp"
#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/PlayerUnits.hpp"
#include "GameCore/Cache/Player/Units.hpp"
#include "GameCore/Interfaces/IUnit1.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Units.hpp"
#include "au/GameCore/Exports/PlayerUnits.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c91110
PlayerUnits::PlayerUnits(GameCore::Player::Units * pkPlayerUnits)
    : m_pkPlayerUnits(pkPlayerUnits), m_pkCachePlayerUnits(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c91150
PlayerUnits::PlayerUnits(const GameCore::Cache::Player::Units * pkPlayerUnits)
    : m_pkPlayerUnits(nullptr), m_pkCachePlayerUnits(pkPlayerUnits), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c91200
void PlayerUnits::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c91470
unsigned int PlayerUnits::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c91480
unsigned int PlayerUnits::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c910f0
void PlayerUnits::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c91100
void * PlayerUnits::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}


// Linux XP2 RVA 0x2c911a0
void * PlayerUnits::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IPlayerUnits1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IPlayerUnits1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {
PlayerUnits::~PlayerUnits() = default;
}

namespace GameCore::Exports {

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c91210
GameCore::Interfaces::IUnit1 * PlayerUnits::Find(GameCore::IDType id) const {
    if (m_pkPlayerUnits) {
        auto* value = m_pkPlayerUnits->Find(id);
        if (value) return new GameCore::Exports::Unit(value);
        return nullptr;
    }
    auto* value2 = m_pkCachePlayerUnits->Find(id);
    if (value2) return new GameCore::Exports::Unit(value2);
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c912a0
uint PlayerUnits::GetSize() const {
    if (m_pkPlayerUnits) return m_pkPlayerUnits->GetList().Size();
    return m_pkCachePlayerUnits->GetList().Size();
}

} // namespace GameCore::Exports
