#pragma once
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Rules/Combat/Instance.hpp"
#include "GameCore/Rules/Diplomacy/Instance.hpp"
#include "GameCore/Rules/Improvements/Instance.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Rules/Players/Instance.hpp"
#include "GameCore/Rules/Units/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
inline GameCore::Unit::Placement::PLACEMENT_RESULT GameCore::Unit::Placement::ValidateRange(
    const GameCore::Unit::Instance*, int, bool) {
    return VALID_LOCATION;
}
inline bool GameCore::Unit::Placement::CanShareLocation(
    const GameCore::Unit::Instance* first, const GameCore::Unit::Instance* second) {
    return false;
}
inline GameCore::Unit::Placement::PLACEMENT_RESULT GameCore::Unit::Placement::Validate(
    const GameCore::Unit::Instance*, bool) {
    return VALID_LOCATION;
}
