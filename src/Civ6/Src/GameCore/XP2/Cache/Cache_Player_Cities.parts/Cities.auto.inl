#pragma once
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/ReflectedIDContainer.parts/ReflectedIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
namespace GameCore::Cache::Player {
inline ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::iterator Cities::begin() {
    return m_kCities.Begin();
}
}
namespace GameCore::Cache::Player {
inline ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::iterator Cities::end() {
    return m_kCities.End();
}
}
namespace GameCore::Cache::Player {
inline ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::const_iterator Cities::End() const {
    return m_kCities.End();
}
}
namespace GameCore::Cache::Player {
inline ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::const_iterator Cities::Begin() const {
    return m_kCities.Begin();
}
}
namespace GameCore::Cache::Player {
inline ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::const_iterator Cities::begin() const {
    return cbegin();
}
}
namespace GameCore::Cache::Player {
inline ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::const_iterator Cities::end() const {
    return cend();
}
}
namespace GameCore::Cache::Player {
inline ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::const_iterator Cities::cbegin() const {
    return Begin();
}
}
namespace GameCore::Cache::Player {
inline ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::const_iterator Cities::cend() const {
    return End();
}
}
namespace GameCore::Cache::Player {
inline const GameCore::Cache::Player::Cities::CityList & Cities::GetList() const {
    return m_kCities;
}
}
