#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"

namespace GameCore::Cache::Unit {

struct MovementNode : public GameCore::Pathfinder::ResultNode {
    short m_iPortalSource;
    short m_iPortalDestination;
    // XP2 declaration 0x2807cc0
    MovementNode();
    // XP2 declaration 0x2805f10
    void Copy(const GameCore::Pathfinder::ResultNode & kSrc);
    const GameCore::Cache::Unit::MovementNode * GetTurnDest(int) const;
};

} // namespace GameCore::Cache::Unit

namespace GameCore::Cache::Unit { struct MovementNode; }

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Cache::Unit {

class MovementNodeArray : public ::Types::Vector<GameCore::Cache::Unit::MovementNode, ::Types::LinearAlloc::Default<1, 0> > {
public:
    // XP2 declaration 0x2805f20
    const GameCore::Cache::Unit::MovementNode * GetTurnDest(int iTurn) const;
    MovementNodeArray();
};

} // namespace GameCore::Cache::Unit

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x27b3a90
 inline MovementNodeArray::MovementNodeArray() = default;

} // namespace GameCore::Cache::Unit

#include "Civ6/Src/GameCore/Core/Cache/Cache_Unit_PlotList.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_Movement_PlotList.h"

namespace GameCore::Cache::Unit {

struct MovementObstacles {
    GameCore::Cache::Unit::PlotList rivers;
};

} // namespace GameCore::Cache::Unit

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Cache::Unit {

using CombatTypesArray = ::Types::Vector<GameCore::CombatTypes, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::Cache::Unit

namespace Data { class TypedVariantMap; }
namespace GameCore::Cache::City { class Instance; }
namespace GameCore::Cache::Map::Plot { class Instance; }
namespace GameCore::Cache::Unit { class Instance; }
namespace GameCore::Cache::Unit { class MovementNodeArray; }
namespace GameCore::Cache::Unit { struct MovementObstacles; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore { struct PlotCoord; }
namespace Localization { class String; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Cache::Unit {

class Manager {
public:
    // XP2 declaration 0x2805fd0
    static const GameCore::Cache::Unit::Instance * GetUnit(const GameCore::Player::ComponentID & kUnitID);
    // XP2 declaration 0x2806020
    static bool CanStartOperation(const GameCore::Player::ComponentID & kUnit, GameCore::Unit::Operations::Types::TypeHash eOperation, const GameCore::Cache::Map::Plot::Instance * pkPlot, const ::Data::TypedVariantMap & kParameters, bool bIsExclusionTest, ::Data::TypedVariantMap * pkResults);
    // XP2 declaration 0x28061a0
    static void RequestOperation(const GameCore::Player::ComponentID & kUnit, GameCore::Unit::Operations::Types::TypeHash eOperation, const ::Data::TypedVariantMap & kParameters);
    // XP2 declaration 0x2806280
    static bool CanStartCommand(const GameCore::Player::ComponentID & kUnit, GameCore::Unit::Commands::Types::TypeHash eCommand, const ::Data::TypedVariantMap & kParameters, bool bIsExclusionTest, ::Data::TypedVariantMap * pkResults);
    // XP2 declaration 0x2806380
    static bool GetCommandResults(const GameCore::Player::ComponentID & kUnit, GameCore::Unit::Commands::Types::TypeHash eCommand, const ::Data::TypedVariantMap & kParameters, bool bIsExclusionTest, ::Data::TypedVariantMap * pkResults);
    // XP2 declaration 0x2806470
    static Localization::String GetCommandHelpText(GameCore::Unit::Commands::Types::TypeHash eCommand, GameCore::PlayerTypes ePlayer, GameCore::Cache::Unit::Instance * pkUnit);
    // XP2 declaration 0x2806550
    static void RequestCommand(const GameCore::Player::ComponentID & kUnit, GameCore::Unit::Commands::Types::TypeHash eCommand, const ::Data::TypedVariantMap & kParameters);
    // XP2 declaration 0x2806630
    static void RequestCommandImmediate(const GameCore::Player::ComponentID & kUnit, GameCore::Unit::Commands::Types::TypeHash eCommand, const ::Data::TypedVariantMap & kParameters);
    // XP2 declaration 0x2806730
    static void GetUnitAbilitySummaries(GameCore::UnitAbilityTypes eAbilityType, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & OutAbilitySummaries);
    // XP2 declaration 0x28068c0
    static const char * GetTypeName(GameCore::UnitTypes eType);
    // XP2 declaration 0x28068d0
    static int GetQueuedDestination(const GameCore::Player::ComponentID & kUnit);
    // XP2 declaration 0x28069e0
    static bool GetMoveToPath(const GameCore::Player::ComponentID & kUnit, uint nEndPlotID, GameCore::Cache::Unit::MovementNodeArray & movementNodes, GameCore::Cache::Unit::MovementObstacles & obstacles);
    // XP2 declaration 0x2806ee0
    static bool GetReachableZonesOfControl(const GameCore::Player::ComponentID & kUnit, GameCore::Cache::Unit::PlotList & hexList, bool bOnlyVisible);
    // XP2 declaration 0x2807220
    static bool GetReachableMovement(const GameCore::Player::ComponentID & kUnit, int iTurns, GameCore::Cache::Unit::PlotListWithTurns & hexList);
    // XP2 declaration 0x28073b0
    static bool GetReachableTargets(const GameCore::Player::ComponentID & kUnit, int iTurns, GameCore::Cache::Unit::PlotListWithTurns & hexList, const GameCore::Cache::Unit::CombatTypesArray * pkExcludeCombatTypes, const GameCore::Cache::Unit::CombatTypesArray * pkIncludeCombatTypes);
    // XP2 declaration 0x2807680
    static GameCore::FixedPoint GetResultProbability(GameCore::Rules::EspionageResultTypes eResult, GameCore::UnitOperationTypes eOperation, GameCore::Cache::Unit::Instance * pkUnit, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2807700
    static int GetTimeToComplete(GameCore::UnitOperationTypes eOperation, GameCore::Cache::Unit::Instance * pkUnit);
    // XP2 declaration 0x2807760
    static Localization::String GetOperationConfirmationText(GameCore::UnitOperationTypes eOperation, GameCore::Cache::Unit::Instance * pkUnit);
    // XP2 declaration 0x28077d0
    static Localization::String GetOperationDetailText(GameCore::UnitOperationTypes eOperation, GameCore::Cache::Unit::Instance * pkUnit, const GameCore::Cache::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2807890
    static int GetTravelTime(GameCore::Cache::Unit::Instance * pkUnit, GameCore::Cache::City::Instance * pkCity);
    // XP2 declaration 0x2807920
    static int GetEstablishInCityTime(GameCore::Cache::Unit::Instance * pkUnit, GameCore::Cache::City::Instance * pkCity);
};

} // namespace GameCore::Cache::Unit
