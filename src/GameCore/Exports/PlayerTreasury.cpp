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
