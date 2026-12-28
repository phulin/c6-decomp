#pragma once
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Context/Instance.hpp"
#include "GameCore/Cache/Game/Instance.hpp"
namespace GameCore::Cache::Context {
inline bool IsInitialized() { return HasInstance() && GetInstance().IsInitialized(); }
}
