#include "auto/GameCore/Cache/City/Instance.inl"
#include "auto/GameCore/Player/Cities.inl"
#include "GameCore/City/IInstanceID.inl"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Cache/City/EventStream/Command.hpp"
#include "GameCore/IndexList.inl"
#include "GameCore/Utilities/Queue.inl"
#include "Types/Vector.inl"
#include "GameAttribute.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "ReflectedIDContainer.inl"
#include "GameCore/Cache/Player/Cities.hpp"
#include "GameCore/Cache/City/EventStream/Entry.hpp"
#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/Cache/CityBuildQueue/EventStream/Entry.hpp"
#include "GameCore/Cache/CityBuildings/EventStream/Entry.hpp"
#include "GameCore/Cache/CityCitizens/EventStream/Entry.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/PlotCoord.hpp"
#include "au/GameCore/Cache/Player/Cities.cpp.h"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27c6dc0
ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::iterator Cities::begin() {
    return m_kCities.Begin();
}

// Linux XP2 RVA 0x27c6dd0
ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::iterator Cities::end() {
    return m_kCities.End();
}

// Linux XP2 RVA 0x27c8fe0
Cities::Cities(GameCore::Cache::Player::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x27c90a0
void Cities::Uninitialize() {
    m_kCities.Clear();
}

// Linux XP2 RVA 0x27c9980
ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::const_iterator Cities::End() const {
    return m_kCities.End();
}

// Linux XP2 RVA 0x27c9990
ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::const_iterator Cities::Begin() const {
    return m_kCities.Begin();
}

// Linux XP2 RVA 0x2c8d780
ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::const_iterator Cities::begin() const {
    return cbegin();
}

// Linux XP2 RVA 0x2c8d790
ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::const_iterator Cities::end() const {
    return cend();
}

// Linux XP2 RVA 0x2c8d7c0
ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::const_iterator Cities::cbegin() const {
    return Begin();
}

// Linux XP2 RVA 0x2c8d7d0
ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::const_iterator Cities::cend() const {
    return End();
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {


} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27c9300
GameCore::Cache::City::Instance * Cities::Find(GameCore::IDType id) const {
    return m_kCities.Find(id);
}

// Linux XP2 RVA 0x279f270
const GameCore::Cache::Player::Cities::CityList & Cities::GetList() const {
    return m_kCities;
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {
Cities::~Cities() = default;
}

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27c9420
GameCore::Cache::City::Instance * Cities::GetFirstRangedAttackCity() const {
    const auto firstRangedAttackCityID = GameCore::Context::Globals::GetPlayer(m_pkParent->GetID()).GetCities().GetFirstRangedAttackCityID();
    if (firstRangedAttackCityID != static_cast<GameCore::IDType>(-1)) return Find(firstRangedAttackCityID);
    return nullptr;
}

// Linux XP2 RVA 0x27c93a0
GameCore::Cache::City::Instance * Cities::GetNextCapturedCity() const {
    const auto nextCapturedCityID = GameCore::Context::Globals::GetPlayer(m_pkParent->GetID()).GetCities().GetNextCapturedCityID();
    if (nextCapturedCityID != static_cast<GameCore::IDType>(-1)) return Find(nextCapturedCityID);
    return nullptr;
}

// Linux XP2 RVA 0x27c93e0
GameCore::Cache::City::Instance * Cities::GetNextRebelledCity() const {
    const auto nextRebelledCityID = GameCore::Context::Globals::GetPlayer(m_pkParent->GetID()).GetCities().GetNextRebelledCityID();
    if (nextRebelledCityID != static_cast<GameCore::IDType>(-1)) return Find(nextRebelledCityID);
    return nullptr;
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27c91c0
void Cities::Update(const GameCore::Cache::City::EventStream::Entry & kEventEntry, bool bUpdateChildObjects) {
    if (kEventEntry.m_kCommon.m_eCommand != static_cast<GameCore::Cache::City::EventStream::Command>(3)) {
        if (kEventEntry.m_kCommon.m_eCommand != static_cast<GameCore::Cache::City::EventStream::Command>(2)) {
            if (kEventEntry.m_kCommon.m_eCommand == static_cast<GameCore::Cache::City::EventStream::Command>(1)) {
                m_kCities.AddAt(kEventEntry.m_kCommon.m_kValues.m_kConstants.m_id)->Update(kEventEntry, bUpdateChildObjects);
                GameCore::Cache::Context::EditMap().Update(kEventEntry);
                return;
            }
            return;
        }
        m_kCities.Remove(kEventEntry.m_kCommon.m_kValues.m_kConstants.m_id);
        GameCore::Cache::Context::EditMap().Update(kEventEntry);
        return;
    }
    auto* value = m_kCities.Find(kEventEntry.m_kCommon.m_kValues.m_kConstants.m_id);
    if (value) value->Update(kEventEntry, bUpdateChildObjects);
    GameCore::Cache::Context::EditMap().Update(kEventEntry);
}

// Linux XP2 RVA 0x27c9240
void Cities::Update(const GameCore::Cache::CityBuildings::EventStream::Entry & kEventEntry, bool bUpdateChildObjects) {
    auto* value = m_kCities.Find(kEventEntry.m_id);
    if (value) {
        value->Update(kEventEntry, bUpdateChildObjects);
        return;
    }
}

// Linux XP2 RVA 0x27c9280
void Cities::Update(const GameCore::Cache::CityBuildQueue::EventStream::Entry & kEventEntry, bool bUpdateChildObjects) {
    auto* value = m_kCities.Find(kEventEntry.m_id);
    if (value) {
        value->Update(kEventEntry, bUpdateChildObjects);
        return;
    }
}

// Linux XP2 RVA 0x27c92c0
void Cities::Update(const GameCore::Cache::CityCitizens::EventStream::Entry & kEventEntry, bool bUpdateChildObjects) {
    auto* value = m_kCities.Find(kEventEntry.m_id);
    if (value) {
        value->Update(kEventEntry, bUpdateChildObjects);
        return;
    }
}

} // namespace GameCore::Cache::Player
