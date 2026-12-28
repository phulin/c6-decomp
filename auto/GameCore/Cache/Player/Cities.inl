#pragma once
#include "GameCore/Cache/Player/Cities.hpp"
#include "auto/GameCore/Cache/City/Instance.inl"
#include "auto/GameCore/Player/Cities.inl"
#include "ReflectedIDContainer.inl"
#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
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
