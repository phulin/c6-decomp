#pragma once
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.parts/Manager.inl"
#include "Reconstruction/inc/GameCore/Cache/Player/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Reconstruction/inc/GameCore/Cache/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceOwner.inl"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
namespace GameCore::Cache::Map::Player::Visibility {
inline void Manager::Destroy() {
    m_aAllocatedPlayerVisibility.clear();
    m_bIsInitialized = false;
}
}
namespace GameCore::Cache::Map::Player::Visibility {
inline bool Manager::IsValid(int iX, int iY) const {
    return unsigned(iX) < m_uiGridWidth && unsigned(iY) < m_uiGridHeight;
}
}
namespace GameCore::Cache::Map::Player::Visibility {
inline bool Manager::IsValid(uint uiPlotIndex) const {
    return uiPlotIndex < m_uiGridWidth * m_uiGridHeight;
}
}
namespace GameCore::Cache::Map::Player::Visibility {
inline bool Manager::IsValid(GameCore::PlotCoord kLocation) const {
    return unsigned(kLocation.x) < m_uiGridWidth && unsigned(kLocation.y) < m_uiGridHeight;
}
}
namespace GameCore::Cache::Map::Player::Visibility {
inline bool Manager::IsValid(GameCore::PlayerTypes ePlayer) const {
    return unsigned(ePlayer) < 64 && GetPlayerToIndex()[int(ePlayer)] != -1;
}
}
namespace GameCore::Cache::Map::Player::Visibility {
inline bool Manager::IsVisibleToAnyHuman(int iX, int iY) const {
    return IsVisibleToAnyHuman(iX + (iY * m_uiGridWidth));
}
}
namespace GameCore::Cache::Map::Player::Visibility {
inline bool Manager::IsVisibleToAnyPlayer(int iX, int iY) const {
    return IsVisibleToAnyPlayer(iX + (iY * m_uiGridWidth));
}
}
