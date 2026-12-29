#pragma once
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/ReflectedIDContainer.parts/ReflectedIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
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
