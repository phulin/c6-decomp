#pragma once
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
inline void GameCore::Unit::Manager::Uninitialize() {
}
namespace GameCore::Unit {
inline Manager::Manager() = default;
}
namespace GameCore::Unit {
inline Manager::~Manager() = default;
}
