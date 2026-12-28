#pragma once
#include "GameCore/Cache/Map/Player/Visibility/Manager.hpp"
#include "auto/GameCore/Cache/Player/Instance.inl"
#include "GameCore/Cache/Map/Player/Visibility/Manager.inl"
#include "GameCore/Cache/Player/Functions.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/Map/Functions.hpp"
#include "GameCore/Cache/Unit/InstanceOwner.inl"
#include "GameCore/Functions.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Cache/Player/Manager.hpp"
#include "GameCore/Cache/Unit/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/PlotCoord.hpp"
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
