#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/PlayerTechs.hpp"
#include "GameCore/Cache/Player/Techs.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/PlayerTechs/Reflection/Variants1.hpp"
#include "au/GameCore/Exports/PlayerTechs.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c905f0
PlayerTechs::PlayerTechs(GameCore::Player::Techs * pkTechs)
    : m_pkPlayerTechs(pkTechs), m_pkCachePlayerTechs(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c90630
PlayerTechs::PlayerTechs(const GameCore::Cache::Player::Techs * pkTechs)
    : m_pkPlayerTechs(nullptr), m_pkCachePlayerTechs(pkTechs), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c906e0
void PlayerTechs::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c90b90
unsigned int PlayerTechs::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c90ba0
unsigned int PlayerTechs::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c905d0
void PlayerTechs::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c905e0
void * PlayerTechs::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}


// Linux XP2 RVA 0x2c90680
void * PlayerTechs::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IPlayerTechs1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IPlayerTechs1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {
PlayerTechs::~PlayerTechs() = default;
}
