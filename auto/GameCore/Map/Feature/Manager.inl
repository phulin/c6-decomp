#pragma once
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Definition/Feature.inl"
#include "GameCore/Player/Manager.inl"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Map/River/Manager.hpp"
namespace GameCore::Map {
inline int Feature::Manager::GetDefaultEruptionDuration(GameCore::RandomEventSeverityTypes eSeverity) {
    if (eSeverity == static_cast<RandomEventSeverityTypes>(2)) return 3;
    return eSeverity == static_cast<RandomEventSeverityTypes>(1) ? 2 : 1;
}
}
