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

// Linux XP2 RVA 0x27c91c0
void Cities::Update(const GameCore::Cache::City::EventStream::Entry & kEventEntry, bool bUpdateChildObjects) {
    using Command = City::EventStream::Command;
    const auto& common = kEventEntry.m_kCommon;
    const auto& id = common.m_kValues.m_kConstants.m_id;
    switch (common.m_eCommand) {
    case Command::CREATE:
        m_kCities.AddAt(id)->Update(kEventEntry, bUpdateChildObjects);
        break;
    case Command::UPDATE:
        if (auto* city = m_kCities.Find(id)) city->Update(kEventEntry, bUpdateChildObjects);
        break;
    case Command::DESTROY:
        m_kCities.Remove(id);
        break;
    default:
        return;
    }
    Context::EditMap().Update(kEventEntry);
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {
Cities::~Cities() = default;
}
