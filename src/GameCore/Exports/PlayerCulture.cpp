#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/PlayerCulture.hpp"
#include "GameCore/Cache/Player/Culture.hpp"
#include "GameCore/HashID.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/PlayerCulture/Reflection/Variants1.hpp"
#include "au/GameCore/Exports/PlayerCulture.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8e200
PlayerCulture::PlayerCulture(GameCore::Player::Culture * pkCulture)
    : m_pkPlayerCulture(pkCulture), m_pkCachePlayerCulture(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8e240
PlayerCulture::PlayerCulture(const GameCore::Cache::Player::Culture * pkCulture)
    : m_pkPlayerCulture(nullptr), m_pkCachePlayerCulture(pkCulture), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8e2f0
void PlayerCulture::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c8ec50
unsigned int PlayerCulture::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c8ec60
unsigned int PlayerCulture::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8e1e0
void PlayerCulture::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c8e1f0
void * PlayerCulture::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}


// Linux XP2 RVA 0x2c8e290
void * PlayerCulture::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IPlayerCulture1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IPlayerCulture1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {
PlayerCulture::~PlayerCulture() = default;
}
