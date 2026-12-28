#include "GameCore/Player/ComponentID.hpp"
#include "Types/Vector.inl"
#include "GameCore/Cache/Player/Districts.hpp"
#include "ReflectedIDContainer.inl"
#include "GameCore/Cache/District/EventStream/Entry.hpp"
#include "GameCore/Cache/District/Instance.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Player/Districts.hpp"
#include "au/GameCore/Cache/Player/Districts.cpp.h"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27d13d0
Districts::Districts(GameCore::Cache::Player::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x27d1490
void Districts::Uninitialize() {
    m_kDistricts.Clear();
}

// Linux XP2 RVA 0x2c8f5b0
ReflectedIDContainer<GameCore::Cache::District::Instance, 8, 16>::const_iterator Districts::Begin() const {
    return m_kDistricts.Begin();
}

// Linux XP2 RVA 0x2c8f5e0
ReflectedIDContainer<GameCore::Cache::District::Instance, 8, 16>::const_iterator Districts::End() const {
    return m_kDistricts.End();
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {


} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27d15f0
GameCore::Cache::District::Instance * Districts::Find(GameCore::IDType id) const {
    return m_kDistricts.Find(id);
}

// Linux XP2 RVA 0x27a38a0
const GameCore::Cache::Player::Districts::DistrictList & Districts::GetList() const {
    return m_kDistricts;
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {
Districts::~Districts() = default;
}
