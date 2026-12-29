#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Unit; }
namespace GameCore::Formation { class Instance; }
namespace GameCore::Map { class ComponentIDFixedVector; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Containers.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Unit {

class Placement {
public:
    struct Parameters;
private:
    enum PLACEMENT_RESULT { INVALID_LOCATION = 0, VALID_LOCATION = 1, VALID_ALTERNATE_LOCATION = 2, };
    enum PLACEMENT_OPTIONS { PLACEMENT_NO_OPTIONS = 0, PLACEMENT_VALIDATE_LOCATION = 1, PLACEMENT_ADJACENT_IS_MOVE = 2, PLACEMENT_MOVEMENT_IS_JUMP = 4, PLACEMENT_MOVEMENT_IS_CHILD = 8, };
    enum VALIDATE_OPTIONS { VALIDATE_NO_OPTIONS = 0, VALIDATE_ALLOW_ATTACK = 1, VALIDATE_ALLOW_DECLARE_WAR = 2, VALIDATE_IS_DESTINATION = 4, VALIDATE_IGNORE_STACKING = 8, VALIDATE_ALLOW_ALTERNATE = 16, VALIDATE_FIND_ALTERNATE = 32, VALIDATE_NO_DEFENSIBLE_DISTRICTS = 64, VALIDATE_LAND_SEA_FORMATION = 128, };
    enum class PLACEMENT_RANGES : int { NO_RANGE_LIMIT = 2147483647, };
    using TerritoryCheckFunc = std::function<bool (const GameCore::Map::Plot::Instance *, const GameCore::Unit::Instance *, const GameCore::Definition::Unit *)>;
public:
    struct Parameters {
        GameCore::PlotCoord m_kWhere;
        GameCore::DirectionTypes m_eFacingDirection;
        Parameters();
        Parameters(int, int, GameCore::DirectionTypes);
        Parameters(const GameCore::PlotCoord &, GameCore::DirectionTypes);
    };
    // XP2 declaration 0x2c41520
    static GameCore::Unit::Placement::PLACEMENT_RESULT Set(GameCore::Unit::Instance * pkInstance, const GameCore::PlotCoord & kWhere, uint ePlacementOptions, uint eValidateOptions);
    // XP2 declaration 0x2baa9e0
    static GameCore::Unit::Placement::PLACEMENT_RESULT Set(GameCore::Unit::Instance * pkInstance, int iX, int iY, uint ePlacementOptions, uint eValidateOptions);
    // XP2 declaration 0x2c42b10
    static GameCore::Unit::Placement::PLACEMENT_RESULT Set(GameCore::Formation::Instance * pkInstance, const GameCore::PlotCoord & kWhere, uint ePlacementOptions, uint eValidateOptions);
    // XP2 declaration 0x2c42bb0
    static void Remove(GameCore::Unit::Instance * pkInstance);
    // XP2 declaration 0x2c42d50
    static GameCore::Unit::Placement::PLACEMENT_RESULT Validate(const GameCore::Unit::Instance * pkInstance, bool bDeleteIfInvalid);
    // XP2 declaration 0x2c42d60
    static GameCore::Unit::Placement::PLACEMENT_RESULT ValidateRange(const GameCore::Unit::Instance * pkInstance, int iRange, bool bDeleteIfInvalid);
    // XP2 declaration 0x2c424c0
    static GameCore::Unit::Placement::PLACEMENT_RESULT IsValidLocation(const GameCore::Unit::Instance * pkInstance, const GameCore::PlotCoord & kLocation, uint eOptions, GameCore::PlotCoord * pkOutputLocation, int iRange, GameCore::Unit::Placement::TerritoryCheckFunc pCheckFunc);
    // XP2 declaration 0x2c43140
    static GameCore::Unit::Placement::PLACEMENT_RESULT IsValidLocation(const GameCore::Formation::Instance * pkInstance, const GameCore::PlotCoord & kWhere, uint eOptions, GameCore::PlotCoord * pkOuptLocation, int iRange, GameCore::Unit::Placement::TerritoryCheckFunc pCheckFunc);
    // XP2 declaration 0x2c42d70
    static const GameCore::Map::Plot::Instance * FindAlternateLocation(const GameCore::Unit::Instance * pkInstance, const GameCore::PlotCoord & kLocation, int iRange, bool bNotOriginalHex, GameCore::Unit::Placement::TerritoryCheckFunc pCheckFunc);
    // XP2 declaration 0x2c43290
    static bool CanShareLocation(const GameCore::Unit::Instance * pkUnit1, const GameCore::Unit::Instance * pkUnit2);
    // XP2 declaration 0x2c42ab0
    static void CompleteMovement(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2c438f0
    static void CompleteMovement(GameCore::Formation::Instance * pkInstance);
    // XP2 declaration 0x2c43960
    static void CompleteMovement(GameCore::Player::ComponentID kUnitID);
    // XP2 declaration 0x2c434b0
    static uint GetVisibleOpposingUnits(GameCore::PlayerTypes ePlayer, const GameCore::Map::ComponentIDFixedVector & kUnits, GameCore::Unit::ConstInstanceArray * pkOut);
    // XP2 declaration 0x2c435a0
    static uint GetVisibleOpposingUnits(GameCore::PlayerTypes ePlayer, const GameCore::Map::ComponentIDFixedVector & kUnits, GameCore::Unit::InstanceArray * pkOut);
    // XP2 declaration 0x2c432a0
    static uint GetFriendlyUnitsOfTypeCount(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::ComponentIDFixedVector & kUnits, bool bPretendEmbarked);
    // XP2 declaration 0x2c433f0
    static uint GetFriendlyUnitsOfTypeCount(const GameCore::Formation::Instance * pkFormation, const GameCore::Map::ComponentIDFixedVector & kUnits, bool bPretendEmbarked);
    // XP2 declaration 0x2c43240
    static bool AreUnitsOfSameType(const GameCore::Unit::Instance * pkUnit1, const GameCore::Unit::Instance * pkUnit2, bool bPretendEmbarked);
    // XP2 declaration 0x2c43690
    static bool HasVisibleEnemyUnit(const GameCore::Formation::Instance * pkFormation, const GameCore::Map::ComponentIDFixedVector & kUnits);
    // XP2 declaration 0x2c43730
    static bool HasVisibleEnemyUnit(GameCore::PlayerTypes ePlayer, const GameCore::Map::ComponentIDFixedVector & kUnits);
    // XP2 declaration 0x2c437b0
    static bool HasVisibleEnemyUnit(const GameCore::Formation::Instance * pkFormation, const GameCore::Map::ComponentIDFixedVector & kUnits, bool * bIsCombatUnit);
    // XP2 declaration 0x2c43870
    static bool HasVisibleEnemyUnit(GameCore::PlayerTypes ePlayer, const GameCore::Map::ComponentIDFixedVector & kUnits, bool * bIsCombatUnit);
};

} // namespace GameCore::Unit

#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"

#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Rules/Combat/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Players/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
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
