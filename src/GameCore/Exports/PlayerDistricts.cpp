#include "GameCore/Interfaces/IPlayerDistricts1.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Cache/District/Instance.hpp"
#include "GameCore/Player/Districts.inl"
#include "GameCore/Functions.hpp"
#include "GameCore/IDType.hpp"
#include "GameCore/Exports/District.hpp"
#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/PlayerDistricts.hpp"
#include "GameCore/Cache/Player/Districts.hpp"
#include "GameCore/Interfaces/IDistrict1.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Districts.hpp"
#include "au/GameCore/Exports/PlayerDistricts.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8f200
PlayerDistricts::PlayerDistricts(GameCore::Player::Districts * pkPlayerDistricts)
    : m_pkPlayerDistricts(pkPlayerDistricts), m_pkCachePlayerDistricts(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8f240
PlayerDistricts::PlayerDistricts(const GameCore::Cache::Player::Districts * pkPlayerDistricts)
    : m_pkPlayerDistricts(nullptr), m_pkCachePlayerDistricts(pkPlayerDistricts), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8f2f0
void PlayerDistricts::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c8f560
unsigned int PlayerDistricts::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c8f570
unsigned int PlayerDistricts::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8f1e0
void PlayerDistricts::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c8f1f0
void * PlayerDistricts::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}


// Linux XP2 RVA 0x2c8f290
void * PlayerDistricts::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IPlayerDistricts1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IPlayerDistricts1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {
PlayerDistricts::~PlayerDistricts() = default;
}

namespace GameCore::Exports {

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8f330
GameCore::Interfaces::IDistrict1 * PlayerDistricts::Find(GameCore::IDType id) const {
    if (m_pkPlayerDistricts) {
        auto* value = m_pkPlayerDistricts->Find(id);
        if (value) return new GameCore::Exports::District(value);
        return nullptr;
    }
    auto* value2 = m_pkCachePlayerDistricts->Find(id);
    if (value2) return new GameCore::Exports::District(value2);
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8f300
uint PlayerDistricts::GetSize() const {
    if (m_pkPlayerDistricts) return m_pkPlayerDistricts->GetList().Size();
    return m_pkCachePlayerDistricts->GetList().Size();
}

} // namespace GameCore::Exports
