#pragma once
#include "GameCore/Unit/Operations/SpyZombify.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Player/Manager.hpp"
namespace GameCore::Unit::Operations {
inline void SpyZombify::Register() {
    Manager::Edit().Register(Create());
}
}
