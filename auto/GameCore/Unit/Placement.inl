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
#include "GameCore/PlotCoordXY.inl"
#include "FAutoVariableAccess.inl"
#include "FixedPointT.inl"
#include "FixedPointT.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/BuildingTypeArray.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/BuildingGrantFortification.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Event/UnitMoved.inl"
#include "GameCore/Reporting/Value.hpp"
#include "GameCore/Rules/Combat/Functions.hpp"
#include "GameCore/Rules/Placement/Functions.inl"
#include "GameCore/Rules/Players/Functions.hpp"
#include "GameCore/Unit/CInstance.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/MovementModifiers.hpp"
#include "GameCore/Unit/IInstance.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "GameCore/Unit/Sight/Manager.hpp"
#include "GameCore/UnitStateTypes.hpp"
#include "Types/Vector.inl"
inline GameCore::Unit::Placement::PLACEMENT_RESULT GameCore::Unit::Placement::Set(
    GameCore::Unit::Instance* unit, int x, int y, uint options, uint validation) {
    const GameCore::PlotCoord where(x, y);
    return Set(unit, where, options, validation);
}
inline bool GameCore::Unit::Placement::HasVisibleEnemyUnit(
    GameCore::PlayerTypes player, const GameCore::Map::ComponentIDFixedVector& units,
    bool* isCombatUnit) {
    if (isCombatUnit) *isCombatUnit = false;
    GameCore::Unit::ConstInstanceArray opposing;
    if (GetVisibleOpposingUnits(player, units, &opposing) &&
        GameCore::Rules::Combat::Get().HasEnemyUnit(player, opposing, isCombatUnit)) return true;
    return false;
}
