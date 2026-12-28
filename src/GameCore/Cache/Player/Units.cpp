#include "GameCore/Cache/Game/Functions.hpp"
#include "auto/GameCore/Cache/Player/Instance.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/PlotCoordOperations.inl"
#include "auto/GameCore/Cache/Unit/Instance.inl"
#include "GameCore/Cache/Unit/EventStream/Command.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "Types/Vector.inl"
#include "GameCore/Cache/Player/Units.hpp"
#include "ReflectedIDContainer.inl"
#include "GameCore/Cache/Game/EventStream/GamePauseEntry.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/Unit/EventStream/Entry.hpp"
#include "GameCore/Cache/Unit/Instance.hpp"
#include "GameCore/Cache/UnitAbility/EventStream/Entry.hpp"
#include "GameCore/Cache/UnitArchaeology/EventStream/Entry.hpp"
#include "GameCore/Cache/UnitExperience/EventStream/Entry.hpp"
#include "GameCore/Cache/UnitGreatPerson/EventStream/Entry.hpp"
#include "GameCore/Cache/UnitRockBand/EventStream/Entry.hpp"
#include "GameCore/Cache/UnitTrade/EventStream/Entry.hpp"
#include "GameCore/Player/Units.hpp"
#include "au/GameCore/Cache/Player/Units.cpp.h"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x278a440
ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>::const_iterator Units::begin() const {
    return Begin();
}

// Linux XP2 RVA 0x278a450
ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>::const_iterator Units::end() const {
    return End();
}

// Linux XP2 RVA 0x278b050
ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>::const_iterator Units::Begin() const {
    return m_kUnits.Begin();
}

// Linux XP2 RVA 0x278b090
ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>::const_iterator Units::End() const {
    return m_kUnits.End();
}

// Linux XP2 RVA 0x27a9f10
const GameCore::Cache::Player::Instance * Units::GetParent() const {
    return m_pkParent;
}

// Linux XP2 RVA 0x27f31e0
Units::Units(GameCore::Cache::Player::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x27f32a0
void Units::Uninitialize() {
    m_kUnits.Clear();
}

// Linux XP2 RVA 0x27f3740
void Units::Update(const GameCore::Cache::UnitArchaeology::EventStream::Entry & kEventEntry, bool bUpdateChildObjects) {
    if (auto* unit = m_kUnits.Find(kEventEntry.m_id)) unit->Update(kEventEntry, bUpdateChildObjects);
}

// Linux XP2 RVA 0x27f3780
void Units::Update(const GameCore::Cache::UnitExperience::EventStream::Entry & kEventEntry, bool bUpdateChildObjects) {
    if (auto* unit = m_kUnits.Find(kEventEntry.m_id)) unit->Update(kEventEntry, bUpdateChildObjects);
}

// Linux XP2 RVA 0x27f37c0
void Units::Update(const GameCore::Cache::UnitGreatPerson::EventStream::Entry & kEventEntry, bool bUpdateChildObjects) {
    if (auto* unit = m_kUnits.Find(kEventEntry.m_id)) unit->Update(kEventEntry, bUpdateChildObjects);
}

// Linux XP2 RVA 0x27f3800
void Units::Update(const GameCore::Cache::UnitRockBand::EventStream::Entry & kEventEntry, bool bUpdateChildObjects) {
    if (auto* unit = m_kUnits.Find(kEventEntry.m_id)) unit->Update(kEventEntry, bUpdateChildObjects);
}

// Linux XP2 RVA 0x27f3840
void Units::Update(const GameCore::Cache::UnitTrade::EventStream::Entry & kEventEntry, bool bUpdateChildObjects) {
    if (auto* unit = m_kUnits.Find(kEventEntry.m_id)) unit->Update(kEventEntry, bUpdateChildObjects);
}

// Linux XP2 RVA 0x27f3880
void Units::Update(const GameCore::Cache::UnitAbility::EventStream::Entry & kEventEntry, bool bUpdateChildObjects) {
    if (auto* unit = m_kUnits.Find(kEventEntry.m_id)) unit->Update(kEventEntry, bUpdateChildObjects);
}

// Linux XP2 RVA 0x27f3b00
void Units::Remove(uint uiID) {
    m_kUnits.Remove(uiID);
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {


} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27f3960
GameCore::Cache::Unit::Instance * Units::Find(GameCore::IDType id) const {
    return m_kUnits.Find(id);
}

// Linux XP2 RVA 0x27a9e80
const GameCore::Cache::Player::Units::UnitList & Units::GetList() const {
    return m_kUnits;
}

// Linux XP2 RVA 0x27f3970
uint Units::GetUnitIDs(GameCore::Cache::Player::Units::UnitIDArray & kIDs) const {
    kIDs.clear();
    if (m_kUnits.Size()) {
        for (auto it = m_kUnits.Begin(); it != m_kUnits.End(); ++it)
            kIDs.push_back((*it).GetID());
    }
    return kIDs.size();
}

// Linux XP2 RVA 0x27f3a30
GameCore::Cache::Unit::Instance * Units::GetFirstReadyUnit() const {
    for (auto it = m_kUnits.Begin(); it != m_kUnits.End(); ++it)
        if ((*it).IsReadyToSelect()) return &*it;
    return nullptr;
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {
Units::~Units() = default;
}

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27f3ad0
GameCore::Cache::Unit::Instance * Units::GetNextExtractingArchaeologist() const {
    return Find(GameCore::Context::Globals::GetPlayer(m_pkParent->GetID()).GetUnits().GetNextExtractingArchaeologistID());
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27f3500
void Units::Update(const GameCore::Cache::Unit::EventStream::Entry & kEventEntry, bool bUpdateChildObjects) {
    if (kEventEntry.m_eCommand != static_cast<GameCore::Cache::Unit::EventStream::Command>(2)) {
        if (kEventEntry.m_eCommand != static_cast<GameCore::Cache::Unit::EventStream::Command>(1)) {
            if (kEventEntry.m_eCommand == static_cast<GameCore::Cache::Unit::EventStream::Command>(0)) {
                auto* addAt = m_kUnits.AddAt(kEventEntry.m_kConstants.m_id);
                addAt->Update(kEventEntry, bUpdateChildObjects);
                if (addAt->GetLocation().IsValid()) {
                    auto& units = GameCore::Cache::Context::EditMap().EditUnits();
                    if (kEventEntry.m_uiMapLayer != 0xffffffff) {
                        units.AddUnit(addAt->GetComponentID(), addAt->GetLocation(), kEventEntry.m_uiMapLayer);
                        return;
                    }
                    return;
                }
                return;
            }
            return;
        }
        auto* value = m_kUnits.Find(kEventEntry.m_kConstants.m_id);
        if (value && value->GetLocation().IsValid()) {
            auto& units2 = GameCore::Cache::Context::EditMap().EditUnits();
            units2.RemoveUnit(value->GetComponentID(), value->GetLocation(), 0xffffffff);
        }
        m_kUnits.Remove(kEventEntry.m_kConstants.m_id);
        return;
    }
    auto* value2 = m_kUnits.Find(kEventEntry.m_kConstants.m_id);
    if (value2) {
        auto location = value2->GetLocation();
        value2->Update(kEventEntry, bUpdateChildObjects);
        if (location != value2->GetLocation()) {
            auto& units3 = GameCore::Cache::Context::EditMap().EditUnits();
            const auto removeUnit = units3.RemoveUnit(value2->GetComponentID(), location, 0xffffffff);
            if (removeUnit != 0xffffffff) {
                units3.AddUnit(value2->GetComponentID(), value2->GetLocation(), removeUnit);
                return;
            }
            return;
        }
        return;
    }
}

} // namespace GameCore::Cache::Player
