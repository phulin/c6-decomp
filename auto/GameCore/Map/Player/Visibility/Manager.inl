#pragma once
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Rules/Diplomacy/Instance.hpp"
#include "GameCore/Rules/Units/Instance.hpp"
namespace GameCore::Map {
inline bool Player::Visibility::Manager::AreVisibilityUpdateMessagesDisabled() const {
    return m_bDisabledVisibilityUpdateMessages;
}
}
namespace GameCore::Map {
inline uint Player::Visibility::Manager::GetHiddenVisibilityLayerID(GameCore::HiddenVisibilityTypes eType) const {
    return m_aHiddenTypeToLayerID[static_cast<int>(eType)];
}
}
namespace GameCore::Map {
inline uint Player::Visibility::Manager::GetPlayerCount() const {
    return m_uiPlayerCount;
}
}
namespace GameCore::Map {
inline GameCore::Map::Player::Visibility::Instance & Player::Visibility::Manager::EditVisibilityByIndex(uint uiIndex) {
    return *m_aAllocatedPlayerVisibility[uiIndex];
}
}
