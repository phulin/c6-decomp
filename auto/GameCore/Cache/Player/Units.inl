#pragma once
#include "GameCore/Cache/Player/Units.hpp"
#include "auto/GameCore/Cache/Player/Instance.inl"
#include "GameCore/Player/Instance.inl"
#include "auto/GameCore/Cache/Unit/Instance.inl"
#include "GameCore/Cache/Map/Instance.hpp"
#include "ReflectedIDContainer.inl"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/Unit/Instance.hpp"
#include "GameCore/Player/Units.hpp"
namespace GameCore::Cache::Player {
inline ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>::const_iterator Units::begin() const {
    return Begin();
}
}
namespace GameCore::Cache::Player {
inline ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>::const_iterator Units::end() const {
    return End();
}
}
namespace GameCore::Cache::Player {
inline ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>::const_iterator Units::Begin() const {
    return m_kUnits.Begin();
}
}
namespace GameCore::Cache::Player {
inline ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8, 16>::const_iterator Units::End() const {
    return m_kUnits.End();
}
}
namespace GameCore::Cache::Player {
inline const GameCore::Cache::Player::Instance * Units::GetParent() const {
    return m_pkParent;
}
}
namespace GameCore::Cache::Player {
inline void Units::Remove(uint uiID) {
    m_kUnits.Remove(uiID);
}
}
namespace GameCore::Cache::Player {
inline const GameCore::Cache::Player::Units::UnitList & Units::GetList() const {
    return m_kUnits;
}
}
namespace GameCore::Cache::Player {
inline uint Units::GetUnitIDs(GameCore::Cache::Player::Units::UnitIDArray & kIDs) const {
    kIDs.clear();
    if (m_kUnits.Size()) {
        for (auto it = m_kUnits.Begin(); it != m_kUnits.End(); ++it)
            kIDs.push_back((*it).GetID());
    }
    return kIDs.size();
}
}
