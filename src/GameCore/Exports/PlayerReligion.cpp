#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/PlayerReligion.hpp"
#include "GameCore/Cache/Player/Religion.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/PlayerReligion/Reflection/Variants1.hpp"
#include "au/GameCore/Exports/PlayerReligion.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8ff50
PlayerReligion::PlayerReligion(GameCore::Player::Religion * pkReligion)
    : m_pkPlayerReligion(pkReligion), m_pkCachePlayerReligion(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8ff90
PlayerReligion::PlayerReligion(const GameCore::Cache::Player::Religion * pkReligion)
    : m_pkPlayerReligion(nullptr), m_pkCachePlayerReligion(pkReligion), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c90040
void PlayerReligion::Destroy() {
    DecrementReference();
}





} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8ff30
void PlayerReligion::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c8ff40
void * PlayerReligion::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}


// Linux XP2 RVA 0x2c8ffe0
void * PlayerReligion::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IPlayerReligion1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IPlayerReligion1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

}
