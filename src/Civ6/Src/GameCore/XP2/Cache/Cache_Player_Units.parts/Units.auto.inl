#pragma once
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/ReflectedIDContainer.parts/ReflectedIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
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
