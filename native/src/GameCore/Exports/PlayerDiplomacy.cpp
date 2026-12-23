#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/PlayerDiplomacy.hpp"
#include "GameCore/Cache/Player/Diplomacy.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/PlayerDiplomacy/Reflection/Variants1.hpp"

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

} // namespace GameCore::Exports
