#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/PlayerInfluence.hpp"
#include "GameCore/Cache/Player/Influence.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/PlayerInfluence/Reflection/Variants1.hpp"
#include "au/GameCore/Exports/PlayerInfluence.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8fc50
PlayerInfluence::PlayerInfluence(GameCore::Player::Influence * pkInfluence)
    : m_pkPlayerInfluence(pkInfluence), m_pkCachePlayerInfluence(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8fc90
PlayerInfluence::PlayerInfluence(const GameCore::Cache::Player::Influence * pkInfluence)
    : m_pkPlayerInfluence(nullptr), m_pkCachePlayerInfluence(pkInfluence), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8fd40
void PlayerInfluence::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c8ff00
unsigned int PlayerInfluence::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c8ff10
unsigned int PlayerInfluence::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8fc30
void PlayerInfluence::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c8fc40
void * PlayerInfluence::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}


// Linux XP2 RVA 0x2c8fce0
void * PlayerInfluence::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IPlayerInfluence1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IPlayerInfluence1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {
PlayerInfluence::~PlayerInfluence() = default;
}
