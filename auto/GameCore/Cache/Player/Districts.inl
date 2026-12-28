#pragma once
#include "GameCore/Cache/Player/Districts.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "auto/GameCore/Player/Districts.inl"
#include "auto/GameCore/District/Instance.inl"
#include "GameCore/Cache/Map/Instance.hpp"
#include "ReflectedIDContainer.inl"
#include "GameCore/Cache/District/Instance.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Player/Districts.hpp"
namespace GameCore::Cache::Player {
inline ReflectedIDContainer<GameCore::Cache::District::Instance, 8, 16>::const_iterator Districts::Begin() const {
    return m_kDistricts.Begin();
}
}
namespace GameCore::Cache::Player {
inline ReflectedIDContainer<GameCore::Cache::District::Instance, 8, 16>::const_iterator Districts::End() const {
    return m_kDistricts.End();
}
}
namespace GameCore::Cache::Player {
inline const GameCore::Cache::Player::Districts::DistrictList & Districts::GetList() const {
    return m_kDistricts;
}
}
