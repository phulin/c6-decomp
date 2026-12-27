#pragma once
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Cache/Context/Instance.hpp"
#include "GameCore/Cache/Game/Instance.hpp"
#include "GameCore/Cache/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Cache/Map/Player/Visibility/Manager.inl"
#include "GameCore/Map/IInstance.inl"
#include "GameCore/Cache/Map/Component/IInstance.hpp"
#include "GameCore/PlotCoord.hpp"
namespace GameCore::Cache::Map {
inline const GameCore::Cache::Map::Player::Visibility::Instance & Instance::GetPlayerVisibility(GameCore::PlayerTypes ePlayer) const {
    return m_kPlayerVisibility.GetVisibility(ePlayer);
}
}
namespace GameCore::Cache::Map {
inline GameCore::Cache::Map::Player::Visibility::Instance & Instance::EditPlayerVisibility(GameCore::PlayerTypes ePlayer) {
    return m_kPlayerVisibility.EditVisibility(ePlayer);
}
}
namespace GameCore::Cache::Map {
inline const GameCore::Cache::Map::Player::Visibility::Manager & Instance::GetPlayerVisibility() const {
    return m_kPlayerVisibility;
}
}
namespace GameCore::Cache::Map {
inline GameCore::Cache::Map::Player::Visibility::Manager & Instance::EditPlayerVisibility() {
    return m_kPlayerVisibility;
}
}
namespace GameCore::Cache::Map {
inline const GameCore::Cache::Map::Plot::Instance * Instance::GetPlotFromDeltaWithRangeCheck(GameCore::PlotCoord kLoc, int iDX, int iDY, int iRange) const {
    return static_cast<const Plot::Instance*>(GameCore::Map::IInstance::GetPlotFromDeltaWithRangeCheck(kLoc, iDX, iDY, iRange));
}
}
