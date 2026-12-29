#include "auto/GameCore/Cache/Player/Cities.inl"
#include "GameCore/Map/IInstanceIsPlot.inl"
#include "GameCore/Map/IInstance.inl"
#include "auto/GameCore/Map/IInstance.inl"
#include "GameCore/Map/PlotDistance.inl"
#include "GameCore/Cache/Map/Functions.hpp"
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





// Linux XP2 RVA 0x27c8fe0
Cities::Cities(GameCore::Cache::Player::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x27c90a0
void Cities::Uninitialize() {
    m_kCities.Clear();
}













} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {


} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27c9300
GameCore::Cache::City::Instance * Cities::Find(GameCore::IDType id) const {
    return m_kCities.Find(id);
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

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27c9310
GameCore::Cache::City::Instance * Cities::GetCapitalCity() const {
    auto end = End();
    auto begin = Begin();
    while (begin != end) {
        if ((begin.operator->())->IsCapital()) return &(*begin);
        ++begin;
    }
    return nullptr;
}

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

// Linux XP2 RVA 0x27c90b0
void Cities::Update(const GameCore::Player::Cities * pkPlayerCities, bool bUpdateChildObjects, bool bSyncCheck) {
    for (int i2 = 0; i2 < m_kCities.GetLastIndex(); ++i2) {
        auto* atIndex = m_kCities.GetAtIndex(i2);
        if (atIndex) {
            const auto iD = atIndex->GetID();
            if (!pkPlayerCities->Find(iD)) m_kCities.Remove(iD);
        }
    }
    for (auto& pkPlayerCitie : *pkPlayerCities) {
        auto* addAt = m_kCities.AddAt(pkPlayerCitie.GetID());
        addAt->Update(&pkPlayerCitie, bUpdateChildObjects, bSyncCheck);
    }
}

// Linux XP2 RVA 0x27c9240
void Cities::Update(const GameCore::Cache::CityBuildings::EventStream::Entry & kEventEntry, bool bUpdateChildObjects) {
    auto* value = m_kCities.Find(kEventEntry.m_id);
    if (value) value->Update(kEventEntry, bUpdateChildObjects);
}

// Linux XP2 RVA 0x27c9280
void Cities::Update(const GameCore::Cache::CityBuildQueue::EventStream::Entry & kEventEntry, bool bUpdateChildObjects) {
    auto* value = m_kCities.Find(kEventEntry.m_id);
    if (value) value->Update(kEventEntry, bUpdateChildObjects);
}

// Linux XP2 RVA 0x27c92c0
void Cities::Update(const GameCore::Cache::CityCitizens::EventStream::Entry & kEventEntry, bool bUpdateChildObjects) {
    auto* value = m_kCities.Find(kEventEntry.m_id);
    if (value) value->Update(kEventEntry, bUpdateChildObjects);
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27c9460
const GameCore::Cache::City::Instance * Cities::FindClosest(const GameCore::PlotCoord kFromLocation, int * piDistance) const {
    const auto& map = GameCore::Cache::Map::GetInstance();
    if (map.IsPlot(kFromLocation)) {
        const GameCore::Cache::City::Instance* closest = nullptr;
        int closestDistance = 2147483647;
        for (auto it = Begin(); it != End(); ++it) {
            const auto& city = *it;
            const int distance = map.GetPlotDistance(kFromLocation, city.GetLocation());
            if (distance < closestDistance) {
                closestDistance = distance;
                closest = &city;
            }
        }
        if (piDistance) *piDistance = closestDistance;
        return closest;
    }
    if (piDistance) *piDistance = 2147483647;
    return nullptr;
}

// Linux XP2 RVA 0x27c9590
bool Cities::IsCityWithinRange(const GameCore::PlotCoord kFromLocation, int iRange) const {
    const auto& map = GameCore::Cache::Map::GetInstance();
    if (map.IsPlot(kFromLocation)) {
        for (auto it = Begin(); it != End(); ++it) {
            if (map.GetPlotDistance(kFromLocation, (*it).GetLocation()) <= iRange) return true;
        }
    }
    return false;
}

} // namespace GameCore::Cache::Player
