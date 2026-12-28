#include "auto/GameCore/Player/Districts.inl"
#include "auto/GameCore/District/Instance.inl"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Cache/District/EventStream/Command.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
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

namespace GameCore::Cache::Player {

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27d14a0
void Districts::Update(const GameCore::Player::Districts * pkPlayerDistricts, bool bUpdateChildObjects, bool bSyncCheck) {
    auto end = pkPlayerDistricts->End();
    auto begin = pkPlayerDistricts->Begin();
    while (begin != end) {
        auto& value = *begin;
        auto* addAt = m_kDistricts.AddAt(value.GetID());
        addAt->Update(&value, bUpdateChildObjects, bSyncCheck);
        ++begin;
    }
}

// Linux XP2 RVA 0x27d1560
void Districts::Update(const GameCore::Cache::District::EventStream::Entry & kEventEntry, bool bUpdateChildObjects) {
    if (kEventEntry.m_eCommand != static_cast<GameCore::Cache::District::EventStream::Command>(2)) {
        if (kEventEntry.m_eCommand != static_cast<GameCore::Cache::District::EventStream::Command>(1)) {
            if (kEventEntry.m_eCommand == static_cast<GameCore::Cache::District::EventStream::Command>(0)) {
                m_kDistricts.AddAt(kEventEntry.m_kConstants.m_id)->Update(kEventEntry, bUpdateChildObjects);
                GameCore::Cache::Context::EditMap().Update(kEventEntry);
                return;
            }
            return;
        }
        m_kDistricts.Remove(kEventEntry.m_kConstants.m_id);
        GameCore::Cache::Context::EditMap().Update(kEventEntry);
        return;
    }
    auto* value = m_kDistricts.Find(kEventEntry.m_kConstants.m_id);
    if (!value) {
        auto* addAt = m_kDistricts.AddAt(kEventEntry.m_kConstants.m_id);
        if (addAt) {
            addAt->Update(kEventEntry, bUpdateChildObjects);
            GameCore::Cache::Context::EditMap().Update(kEventEntry);
            return;
        }
        return;
    }
    value->Update(kEventEntry, bUpdateChildObjects);
    GameCore::Cache::Context::EditMap().Update(kEventEntry);
}

} // namespace GameCore::Cache::Player
