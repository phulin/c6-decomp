#pragma once
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Rules/Units/Instance.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
inline void GameCore::Unit::Upgrade::Manager::Uninitialize() {
}
namespace GameCore::Unit::Upgrade {
inline Game::Instance& Manager::EditParent() {
    return *static_cast<Game::Instance*>(m_pkParent);
}
}
