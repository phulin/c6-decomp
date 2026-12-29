#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
class GameAttribute;
namespace GameCore::AI { class ActionEvalVector; }
namespace GameCore::AI { struct AiTarget; }
namespace GameCore::AI { class ArmyKnowledge; }
namespace GameCore::AI { class BarbarianKnowledge; }
namespace GameCore::AI::BehaviorTree { class Blackboard; }
namespace GameCore::AI::BehaviorTree { struct DecisionState; }
namespace GameCore::AI::BehaviorTree { struct NodeDefinition; }
namespace GameCore::AI { class BeliefAnalysis; }
namespace GameCore::AI { class BoostManager; }
namespace GameCore::AI { class CityKnowledge; }
namespace GameCore::AI { class CityPlanner; }
namespace GameCore::AI { struct CityPlotReservationInfo; }
namespace GameCore::AI { struct CityReligionAnalysis; }
namespace GameCore::AI { struct CitySettleSiteEvaluation; }
namespace GameCore::AI { struct CitySiteEvaluation; }
namespace GameCore::AI { class CivKnowledge; }
namespace GameCore::AI { class CivicAnalysis; }
namespace GameCore::AI::Control { class Factory; }
namespace GameCore::AI::Control { class Handle; }
namespace GameCore::AI { class CultureAi_GreatWorks; }
namespace GameCore::AI { class DiplomaticActionHandler; }
namespace GameCore::AI { class DiplomaticState; }
namespace GameCore::AI { class EspionageCityAnalysis; }
namespace GameCore::AI { class EspionageManager; }
namespace GameCore::AI { struct GameModifierAnalysis; }
namespace GameCore::AI { class GovernorAnalysis; }
namespace GameCore::AI { class GovernorPromotionAnalysis; }
namespace GameCore::AI { class GreatWorkCollectionAnalysis; }
namespace GameCore::AI { class MayhemTracker; }
namespace GameCore::AI { class MoveList; }
namespace GameCore::AI::Operation { class Operation; }
namespace GameCore::AI::Operation { struct OperationDef; }
namespace GameCore::AI::Operation { struct OperationTarget; }
namespace GameCore::AI::Operation { class OperationTeam; }
namespace GameCore::AI::Planning { class Instance; }
namespace GameCore::AI { struct PlotEvaluation; }
namespace GameCore::AI { class PolicyAnalysis; }
namespace GameCore::AI { class ReligiousManager; }
namespace GameCore::AI { class ResolutionAnalysis; }
namespace GameCore::AI { class RockBandAnalysis; }
namespace GameCore::AI { class SiteEvaluationJob; }
namespace GameCore::AI { class StateVector; }
namespace GameCore::AI { class TargetList; }
namespace GameCore::AI { class TechTreeAnalysis; }
namespace GameCore::AI::Trade { class City; }
namespace GameCore::AI::Trade { class Player; }
namespace GameCore::AI { struct TradeItem; }
namespace GameCore::AI { class VictoryStrategy; }
namespace GameCore::AI { class WarKnowledge; }
namespace GameCore::Barbarian { class CampLocation; }
namespace GameCore::Barbarian { struct CampLocationEvaluation; }
namespace GameCore::Barbarian { class ClansManager; }
namespace GameCore::City { class BuildQueue; }
namespace GameCore::City { struct BuildingYieldModifier; }
namespace GameCore::City { class Buildings; }
namespace GameCore::City { class Citizens; }
namespace GameCore::City { class Combat; }
namespace GameCore::City::Commands { struct Request; }
namespace GameCore::City { class CulturalIdentity; }
namespace GameCore::City { class Culture; }
namespace GameCore::City { class Districts; }
namespace GameCore::City { struct DynamicAdjacencyBonus; }
namespace GameCore::City { struct FeatureAppealModifier; }
namespace GameCore::City { struct FeatureOverride; }
namespace GameCore::City { struct FreePowerSource; }
namespace GameCore::City { struct GeneratedPowerSource; }
namespace GameCore::City { class Gold; }
namespace GameCore::City { class Growth; }
namespace GameCore::City { struct HappinessModifiers; }
namespace GameCore::City { struct ImprovementValidTerrain; }
namespace GameCore::City::Operations { struct Operation; }
namespace GameCore::City::Operations { struct Request; }
namespace GameCore::City { struct PlayerIdentityPresence; }
namespace GameCore::City { class Power; }
namespace GameCore::City { class Religion; }
namespace GameCore::City { struct RequiredPowerSource; }
namespace GameCore::City { class Resources; }
namespace GameCore::City { struct TemporaryPowerSource; }
namespace GameCore::City { struct TerrainClassYieldImprovementModifiers; }
namespace GameCore::City { struct TerrainModifiers; }
namespace GameCore::City { class Trade; }
namespace GameCore::City { struct YieldChangeFromFeatures; }
namespace GameCore::City { struct YieldPerTerrainType; }
namespace GameCore::Congress { class Discussion; }
namespace GameCore::Congress { class Resolution; }
namespace GameCore::District { class AdjacencyBonusMirror; }
namespace GameCore::District { class AppealYieldChange; }
namespace GameCore::FreeCities { class Instance; }
namespace GameCore::Game { class ArchaeologicalRecord; }
namespace GameCore::Game { class CivicNode; }
namespace GameCore::Game::Climate { class CarbonSequestered; }
namespace GameCore::Game::Climate { class Drought; }
namespace GameCore::Game::Climate { class OneOff; }
namespace GameCore::Game::Climate { class ResourceConsumed; }
namespace GameCore::Game::Climate { class Storm; }
namespace GameCore::Game::Economic { struct PlayerCorporation; }
namespace GameCore::Game::Economic { struct PlayerIndustry; }
namespace GameCore::Game::Economic { struct ResourceMonopolySummary; }
namespace GameCore::Game::Fallout { class Instance; }
namespace GameCore::Game::Fallout { class Manager; }
namespace GameCore::Game::Gossip { struct Occurrence; }
namespace GameCore::Game::Gossip { class TurnVisibility; }
namespace GameCore::Game { class GreatWork; }
namespace GameCore::Game { struct GrievanceLogItem; }
namespace GameCore::Game::History { class Moment; }
namespace GameCore::Game { class ParkData; }
namespace GameCore::Game { class ReligionData; }
namespace GameCore::Game { class SecretSociety; }
namespace GameCore::Game { class TechNode; }
namespace GameCore::Governor { class Instance; }
namespace GameCore::Map::Feature { class FeatureYields; }
namespace GameCore::Map::Feature { struct Ice; }
namespace GameCore::Map::Feature { class NaturalWonderVolcano; }
namespace GameCore::Map::Feature { class Volcano; }
namespace GameCore::Map::Player::Visibility { class Manager; }
namespace GameCore::Map::Player::Visibility { struct PlayerTypeCount; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Map::River { class Instance; }
namespace GameCore::Map::Terrain { class CoastalLowland; }
namespace GameCore::Map::Terrain { class Desert; }
namespace GameCore::Map::Terrain { class MountainRange; }
namespace GameCore::Map::Terrain { class NamedTerritory; }
namespace GameCore::Map { class UnitContainer; }
namespace GameCore::ObjectPairing { class Manager; }
namespace GameCore::Operations { struct Node; }
namespace GameCore::Operations { struct Operation; }
namespace GameCore::Pathfinder { class ResultNode; }
namespace GameCore::Pathfinder { class ResultNodeArray; }
namespace GameCore::Player { struct AdditionalPillaging; }
namespace GameCore::Player { struct BannedDiploActionsSpecificCivilizations; }
namespace GameCore::Player { class BasePromotion; }
namespace GameCore::Player { struct BeliefYield; }
namespace GameCore::Player { class BuildingFavor; }
namespace GameCore::Player { struct CapturedSpy; }
namespace GameCore::Player { struct CasusBelliData; }
namespace GameCore::Player { struct ChopFeatureBehavior; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class CityResource; }
namespace GameCore::Player { struct CityWarWeariness; }
namespace GameCore::Player { struct CityWithSources; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore::Player { class Congress; }
namespace GameCore::Player { struct CounterSpyYieldAward; }
namespace GameCore::Player { class CultureBombTrigger; }
namespace GameCore::Player { struct DiploActionPrereqOverride; }
namespace GameCore::Player { struct DiploVisibilityAddition; }
namespace GameCore::Player { class DiplomacyBlackboard; }
namespace GameCore::Player { struct DiplomaticCombatModifier; }
namespace GameCore::Player { class DiplomaticModifierTracker; }
namespace GameCore::Player { struct DiplomaticMovementModifier; }
namespace GameCore::Player { struct DiplomaticYieldModifier; }
namespace GameCore::Player { struct DistrictAndBuildingsCreateUnitWithAbilityByClass; }
namespace GameCore::Player { struct DistrictCreateUnit; }
namespace GameCore::Player { struct DistrictCreateYield; }
namespace GameCore::Player { struct DistrictUnlockCivic; }
namespace GameCore::Player { struct DistrictUnlockTech; }
namespace GameCore::Player { struct FeatureUnlock; }
namespace GameCore::Player { class GovernmentSlot; }
namespace GameCore::Player { class GovernmentSlotReplacement; }
namespace GameCore::Player { class GovernmentTypeSlotModifier; }
namespace GameCore::Player { class Governors; }
namespace GameCore::Player { struct GreatPersonEarnedBoost; }
namespace GameCore::Player { class GreatWorkObjectTourismModifier; }
namespace GameCore::Player { class HeroClaimData; }
namespace GameCore::Player { class HeroDiscoveryWeightData; }
namespace GameCore::Player { struct IncursionData; }
namespace GameCore::Player { struct MessageData; }
namespace GameCore::Player { struct MissionHistoryRecord; }
namespace GameCore::Player { struct OffMapSpy; }
namespace GameCore::Player { struct OldPromiseData_Do_Not_Use; }
namespace GameCore::Player::Operations { struct Request; }
namespace GameCore::Player { class PolicyFavor; }
namespace GameCore::Player { struct PromiseData; }
namespace GameCore::Player { class ProposedPromotion; }
namespace GameCore::Player { class RandomPromotionSelection; }
namespace GameCore::Player { struct ReligionBuildingYieldModifier; }
namespace GameCore::Player { struct ResolutionEffectRefund; }
namespace GameCore::Player { struct TargetCitySpyYieldPercent; }
namespace GameCore::Player { class TourismIntoFavor; }
namespace GameCore::Player { class TourismLocation; }
namespace GameCore::Player { class TouristCount; }
namespace GameCore::Player { class TreeManagement; }
namespace GameCore::Player { struct YieldChangePerEarnedGreatPersonClassOnResourceType; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Quests { class QuestData; }
namespace GameCore { class Random; }
namespace GameCore::Trade { class Route; }
namespace GameCore::Trade { struct Vertex; }
namespace GameCore::Unit { class Archaeology; }
namespace GameCore::Unit { class AttackRangeModifiers; }
namespace GameCore::Unit { class CombatModifiers; }
namespace GameCore::Unit::Commands { struct Request; }
namespace GameCore::Unit { class Espionage; }
namespace GameCore::Unit { class Experience; }
namespace GameCore::Unit { class GreatPerson; }
namespace GameCore::Unit { class HealthModifiers; }
namespace GameCore::Unit { class HealthReligionModifiers; }
namespace GameCore::Unit { class Hero; }
namespace GameCore::Unit { class MovementModifiers; }
namespace GameCore::Unit::Operations { struct Node; }
namespace GameCore::Unit::Operations { class OperationQueue; }
namespace GameCore::Unit::Operations { struct Request; }
namespace GameCore::Unit { class Religion; }
namespace GameCore::Unit { class RockBand; }
namespace GameCore::Unit::Sight { class PlotEntry; }
namespace GameCore::Unit { class SightModifiers; }
namespace GameCore::Unit { class Trade; }
namespace GameEffects { class IModifierObject; }
struct HksObject;
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }
class TrackedValue;
struct lua_State;

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/BOOL.hpp"
#include "Reconstruction/inc/DWORD.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/GameCore_InternalTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Reconstruction/inc/HANDLE.hpp"
#include "CivTech/SDKSources/HavokScript/source/Platform/hksTypes.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/vm-types.h"
#include "Reconstruction/inc/LPVOID.hpp"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/SDKSources/HavokScript/source/Platform/hksTypes.h"

// XP2 declaration 0x2dcb9a0
BOOL DllMain(HANDLE hModule, DWORD ul_reason_for_call, LPVOID);
// XP2 declaration 0x2335000
bool HasNoOutstandingReferences(const std::vector<std::tuple<int, std::weak_ptr<GameEffects::IModifierObject> >, std::allocator<std::tuple<int, std::weak_ptr<GameEffects::IModifierObject> > > > & objects);
// XP2 declaration 0x28ead60
bool IsNullOrEmpty(const char * szString);
// XP2 declaration 0x233d5a0
void VerifyGameCoreThread_Impl();
// XP2 declaration 0x2775770
inline int hks_obj_isboolean(const HksObject * x);
// XP2 declaration 0x2d024b0
inline int hks_obj_isfunction(const HksObject * x);
// XP2 declaration 0x276ff20
inline int hks_obj_isnil(const HksObject * x);
// XP2 declaration 0x2773c20
inline int hks_obj_isstring(const HksObject * x);
// XP2 declaration 0x2775680
inline int hks_obj_istable(const HksObject * x);
// XP2 declaration 0x276efb0
inline void hks_obj_newboolean(int b, HksObject * ret);
// XP2 declaration 0x276db70
inline void hks_obj_newinteger(HksInteger n, HksObject * ret);
// XP2 declaration 0x2770340
inline void hks_obj_newlightuserdata(void * p, HksObject * ret);
// XP2 declaration 0x276db20
inline void hks_obj_newnil(HksObject * ret);
// XP2 declaration 0x2773d40
inline void hks_obj_newnumber(HksNumber n, HksObject * ret);
// XP2 declaration 0x276df50
inline void * hks_obj_touserdata(const HksObject * obj);
// XP2 declaration 0x276dd80
inline int hks_obj_type(const HksObject * obj);
// XP2 declaration 0x276dda0
inline void hksi_lua_getfield(lua_State * s, int index, const char * k);
// XP2 declaration 0x276fff0
inline void hksi_lua_getglobal(lua_State * s, const char * k);
// XP2 declaration 0x276dca0
inline int hksi_lua_gettop(lua_State * s);
// XP2 declaration 0x276d7a0
inline void hksi_lua_insert(lua_State * s, int index);
// XP2 declaration 0x27756a0
inline int hksi_lua_isboolean(lua_State * s, int index);
// XP2 declaration 0x2d023e0
inline int hksi_lua_isfunction(lua_State * s, int index);
// XP2 declaration 0x276fe50
inline int hksi_lua_isnil(lua_State * s, int index);
// XP2 declaration 0x2770860
inline int hksi_lua_isnumber(lua_State * s, int index);
// XP2 declaration 0x2773b50
inline int hksi_lua_isstring(lua_State * s, int index);
// XP2 declaration 0x27755b0
inline int hksi_lua_istable(lua_State * s, int index);
// XP2 declaration 0x2d024e0
inline int hksi_lua_next(lua_State * s, int index);
// XP2 declaration 0x279e840
inline size_t hksi_lua_objlen(lua_State * s, int index);
// XP2 declaration 0x276db30
inline void hksi_lua_pop(lua_State * s, int n);
// XP2 declaration 0x276ef80
inline void hksi_lua_pushboolean(lua_State * s, int b);
// XP2 declaration 0x276db40
inline void hksi_lua_pushinteger(lua_State * s, HksInteger n);
// XP2 declaration 0x2770310
inline void hksi_lua_pushlightuserdata(lua_State * s, void * p);
// XP2 declaration 0x276d900
inline void hksi_lua_pushlstring(lua_State * s, const char * str, size_t l);
// XP2 declaration 0x276d8d0
inline void hksi_lua_pushnil(lua_State * s);
// XP2 declaration 0x2773d10
inline void hksi_lua_pushnumber(lua_State * s, HksNumber n);
// XP2 declaration 0x276d760
inline void hksi_lua_pushstring(lua_State * s, const char * str);
// XP2 declaration 0x27701a0
inline void hksi_lua_pushvalue(lua_State * s, int index);
// XP2 declaration 0x2770260
inline void hksi_lua_rawget(lua_State * s, int index);
// XP2 declaration 0x278af90
inline void hksi_lua_rawgeti(lua_State * s, int index, int n);
// XP2 declaration 0x2770000
inline void hksi_lua_rawset(lua_State * s, int index);
// XP2 declaration 0x276db80
inline void hksi_lua_rawseti(lua_State * s, int index, int n);
// XP2 declaration 0x2770350
inline void hksi_lua_remove(lua_State * s, int index);
// XP2 declaration 0x276d700
inline void hksi_lua_setfield(lua_State * s, int index, const char * k);
// XP2 declaration 0x2770250
inline void hksi_lua_setglobal(lua_State * s, const char * k);
// XP2 declaration 0x27700c0
inline int hksi_lua_setmetatable(lua_State * s, int index);
// XP2 declaration 0x276d810
inline void hksi_lua_settable(lua_State * s, int index);
// XP2 declaration 0x276df80
inline void hksi_lua_settop(lua_State * s, int index);
// XP2 declaration 0x2773d50
inline int hksi_lua_toboolean(lua_State * s, int index);
// XP2 declaration 0x276e590
inline HksInteger hksi_lua_tointeger(lua_State * s, int index);
// XP2 declaration 0x27a19d0
inline HksNumber hksi_lua_tonumber(lua_State * s, int index);
// XP2 declaration 0x2773c40
inline const char * hksi_lua_tostring(lua_State * s, int index);
// XP2 declaration 0x276de80
inline void * hksi_lua_touserdata(lua_State * s, int index);
// XP2 declaration 0x276dcb0
inline int hksi_lua_type(lua_State * s, int index);
// XP2 declaration 0x276db10
inline hksSize hkss_stringLength(const char * str);
// XP2 declaration 0x276dc70
inline void lua_getfield(lua_State * s, int index, const char * k);
// XP2 declaration 0x276ff40
inline void lua_getglobal(lua_State * s, const char * k);
// XP2 declaration 0x276dc40
inline int lua_gettop(lua_State * s);
// XP2 declaration 0x27754b0
inline int lua_isboolean(lua_State * s, int index);
// XP2 declaration 0x2d023d0
inline int lua_isfunction(lua_State * s, int index);
// XP2 declaration 0x276f990
inline int lua_isnil(lua_State * s, int index);
// XP2 declaration 0x2770850
inline int lua_isnumber(lua_State * s, int index);
// XP2 declaration 0x2773810
inline int lua_isstring(lua_State * s, int index);
// XP2 declaration 0x27754a0
inline int lua_istable(lua_State * s, int index);
// XP2 declaration 0x2d024d0
inline int lua_next(lua_State * s, int index);
// XP2 declaration 0x279b5b0
inline size_t lua_objlen(lua_State * s, int index);
// XP2 declaration 0x276ff60
inline void lua_pop(lua_State * s, int n);
// XP2 declaration 0x276ef10
inline void lua_pushboolean(lua_State * s, int b);
// XP2 declaration 0x276d690
inline void lua_pushinteger(lua_State * s, HksInteger n);
// XP2 declaration 0x276ffc0
inline void lua_pushlightuserdata(lua_State * s, void * p);
// XP2 declaration 0x2cc9c50
inline void lua_pushlstring(lua_State * s, const char * str, size_t l);
// XP2 declaration 0x276ffe0
inline void lua_pushnil(lua_State * s);
// XP2 declaration 0x2773830
inline void lua_pushnumber(lua_State * s, HksNumber n);
// XP2 declaration 0x276e4b0
inline void lua_pushstring(lua_State * s, const char * str);
// XP2 declaration 0x276ff90
inline void lua_pushvalue(lua_State * s, int index);
// XP2 declaration 0x276ffb0
inline void lua_rawget(lua_State * s, int index);
// XP2 declaration 0x278a420
inline void lua_rawgeti(lua_State * s, int index, int n);
// XP2 declaration 0x276ff70
inline void lua_rawset(lua_State * s, int index);
// XP2 declaration 0x276d6b0
inline void lua_rawseti(lua_State * s, int index, int n);
// XP2 declaration 0x276ffd0
inline void lua_remove(lua_State * s, int index);
// XP2 declaration 0x276d550
inline void lua_setfield(lua_State * s, int index, const char * k);
// XP2 declaration 0x276ffa0
inline void lua_setglobal(lua_State * s, const char * k);
// XP2 declaration 0x276ff80
inline int lua_setmetatable(lua_State * s, int index);
// XP2 declaration 0x276dc90
inline void lua_settop(lua_State * s, int index);
// XP2 declaration 0x2773840
inline bool lua_toboolean(lua_State * s, int index);
// XP2 declaration 0x276e580
inline HksInteger lua_tointeger(lua_State * s, int index);
// XP2 declaration 0x27a19c0
inline HksNumber lua_tonumber(lua_State * s, int index);
// XP2 declaration 0x2773820
inline const char * lua_tostring(lua_State * s, int index);
// XP2 declaration 0x276dc80
inline void * lua_touserdata(lua_State * s, int index);
// XP2 declaration 0x276dc60
inline int lua_type(lua_State * s, int index);
// XP2 declaration 0x2c9b120
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::FixedPoint & readFrom);
// XP2 declaration 0x2d55690
AutoVariableString & operator<<(AutoVariableString & saveTo, const TrackedValue & readFrom);
// XP2 declaration 0x2d55640
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameAttribute & readFrom);
// XP2 declaration 0x233cc20
AutoVariableString & operator<<(AutoVariableString & saveTo, const ::Types::GUID & guid);
// XP2 declaration 0x2d342c0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::LocalizationString & readFrom);
// XP2 declaration 0x2d55a60
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::CivicTypes & readFrom);
// XP2 declaration 0x294bbd0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::FreeCities::Instance & readFrom);
// XP2 declaration 0x2a4ff90
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Operations::Node & readFrom);
// XP2 declaration 0x2a4ffe0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Operations::Operation & readFrom);
// XP2 declaration 0x2a53910
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Pathfinder::ResultNode & readFrom);
// XP2 declaration 0x2a53960
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Pathfinder::ResultNodeArray & readFrom);
// XP2 declaration 0x2d56160
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::YieldTypes & readFrom);
// XP2 declaration 0x2d55aa0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AgendaTypes & readFrom);
// XP2 declaration 0x2d55ae0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::BeliefTypes & readFrom);
// XP2 declaration 0x2d55860
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::DomainTypes & readFrom);
// XP2 declaration 0x2ab12c0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::GossipTypes & readFrom);
// XP2 declaration 0x2d55720
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::PlayerTypes & readFrom);
// XP2 declaration 0x2d55760
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::UnitAITypes & readFrom);
// XP2 declaration 0x2d55c60
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::MapSizeTypes & readFrom);
// XP2 declaration 0x2d560a0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::ProjectTypes & readFrom);
// XP2 declaration 0x2ab1280
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::PromiseTypes & readFrom);
// XP2 declaration 0x2d55d60
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::BuildingTypes & readFrom);
// XP2 declaration 0x2d55d20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::DistrictTypes & readFrom);
// XP2 declaration 0x2d55ea0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::GovernorTypes & readFrom);
// XP2 declaration 0x2d55e20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::HandicapTypes & readFrom);
// XP2 declaration 0x2d55fa0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::LoyaltyLevels & readFrom);
// XP2 declaration 0x2696e00
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::ObjectPairing::Manager & readFrom);
// XP2 declaration 0x2d55be0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::ReligionTypes & readFrom);
// XP2 declaration 0x2d55e60
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::ResourceTypes & readFrom);
// XP2 declaration 0x2d55ca0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::ContinentTypes & readFrom);
// XP2 declaration 0x2d557e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::DirectionTypes & readFrom);
// XP2 declaration 0x2d55de0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::GreatWorkTypes & readFrom);
// XP2 declaration 0x2d559e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::GovernmentTypes & readFrom);
// XP2 declaration 0x2d55b20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::BeliefYieldTypes & readFrom);
// XP2 declaration 0x2d55ce0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::ImprovementTypes & readFrom);
// XP2 declaration 0x2d56020
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::RandomEventTypes & readFrom);
// XP2 declaration 0x2d56220
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::UnitAbilityTypes & readFrom);
// XP2 declaration 0x2d55f20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::CityTransferTypes & readFrom);
// XP2 declaration 0x2d56060
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::TerrainClassTypes & readFrom);
// XP2 declaration 0x2d55820
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::UnitActivityTypes & readFrom);
// XP2 declaration 0x2d558a0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::UnitAutomateTypes & readFrom);
// XP2 declaration 0x2d55f60
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::CommemorationTypes & readFrom);
// XP2 declaration 0x2d560e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::DeforestationTypes & readFrom);
// XP2 declaration 0x2d55da0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::GreatWorkListIndex & readFrom);
// XP2 declaration 0x2d55fe0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::SecretSocietyTypes & readFrom);
// XP2 declaration 0x2d55a20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::GovernmentSlotTypes & readFrom);
// XP2 declaration 0x2d558e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::EndTurnBlockingTypes & readFrom);
// XP2 declaration 0x2d561e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::FreePowerSourceTypes & readFrom);
// XP2 declaration 0x2d55960
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::GreatPersonClassTypes & readFrom);
// XP2 declaration 0x2d557a0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::MilitaryFormationTypes & readFrom);
// XP2 declaration 0x2d561a0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::UnitPromotionClassTypes & readFrom);
// XP2 declaration 0x2d56120
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::DeforestationEffectTypes & readFrom);
// XP2 declaration 0x2d55b60
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::DiplomaticVisibilityTypes & readFrom);
// XP2 declaration 0x2d559a0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::GreatPersonIndividualTypes & readFrom);
// XP2 declaration 0x2d55ba0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::DiplomaticVisibilitySources & readFrom);
// XP2 declaration 0x21a8630
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::TargetList & readFrom);
// XP2 declaration 0x211ec70
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::CityPlanner & readFrom);
// XP2 declaration 0x2095360
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::StateVector & readFrom);
// XP2 declaration 0x26c4220
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::BehaviorTree::Blackboard & readFrom);
// XP2 declaration 0x26ec640
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::BehaviorTree::ACTION_STATE & readFrom);
// XP2 declaration 0x26ec690
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::BehaviorTree::DecisionState & readFrom);
// XP2 declaration 0x26ec6e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::BehaviorTree::NodeDefinition & readFrom);
// XP2 declaration 0x1fc97d0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::BoostManager & readFrom);
// XP2 declaration 0x1ffdb90
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::CivKnowledge & readFrom);
// XP2 declaration 0x1ffdde0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::WarKnowledge & readFrom);
// XP2 declaration 0x1ffd770
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::ArmyKnowledge & readFrom);
// XP2 declaration 0x1ffd980
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::CityKnowledge & readFrom);
// XP2 declaration 0x202a3b0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::CivicAnalysis & readFrom);
// XP2 declaration 0x20f4610
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::MayhemTracker & readFrom);
// XP2 declaration 0x2171f20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::BeliefAnalysis & readFrom);
// XP2 declaration 0x2192060
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::PlotEvaluation & readFrom);
// XP2 declaration 0x202a5a0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::PolicyAnalysis & readFrom);
// XP2 declaration 0x2095230
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::DiplomaticState & readFrom);
// XP2 declaration 0x21d85d0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::VictoryStrategy & readFrom);
// XP2 declaration 0x2084410
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::ActionEvalVector & readFrom);
// XP2 declaration 0x20b93d0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::EspionageManager & readFrom);
// XP2 declaration 0x21160e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::GovernorAnalysis & readFrom);
// XP2 declaration 0x21829d0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::ReligiousManager & readFrom);
// XP2 declaration 0x202a700
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::RockBandAnalysis & readFrom);
// XP2 declaration 0x2184020
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::TechTreeAnalysis & readFrom);
// XP2 declaration 0x20947d0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::DiplomaticActions & readFrom);
// XP2 declaration 0x21922a0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::SiteEvaluationJob & readFrom);
// XP2 declaration 0x1ffd8e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::BarbarianKnowledge & readFrom);
// XP2 declaration 0x211ee20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::BuildingPreference & readFrom);
// XP2 declaration 0x2191f50
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::CitySiteEvaluation & readFrom);
// XP2 declaration 0x202a650
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::ResolutionAnalysis & readFrom);
// XP2 declaration 0x2171ff0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::CityReligionAnalysis & readFrom);
// XP2 declaration 0x2053ef0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::CultureAi_GreatWorks & readFrom);
// XP2 declaration 0x20842a0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::DiplomaticPreference & readFrom);
// XP2 declaration 0x20e4050
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::GameModifierAnalysis & readFrom);
// XP2 declaration 0x20affa0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::EspionageCityAnalysis & readFrom);
// XP2 declaration 0x1fd3b60
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::CityPlotReservationInfo & source);
// XP2 declaration 0x20842e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::DiplomaticActionHandler & readFrom);
// XP2 declaration 0x211ed60
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::CitySettleSiteEvaluation & readFrom);
// XP2 declaration 0x21161c0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::GovernorPromotionAnalysis & readFrom);
// XP2 declaration 0x202a4f0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::GreatWorkCollectionAnalysis & readFrom);
// XP2 declaration 0x21b4890
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::Trade::City & readFrom);
// XP2 declaration 0x21b4960
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::Trade::Player & readFrom);
// XP2 declaration 0x2d55ee0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::Control::ControlPriority & readFrom);
// XP2 declaration 0x201d260
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::Control::Handle & readFrom);
// XP2 declaration 0x201c900
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::Control::Factory & readFrom);
// XP2 declaration 0x2018dc0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::Control::Contract::ContractProgress & readFrom);
// XP2 declaration 0x21a85f0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::AiTarget & readFrom);
// XP2 declaration 0x215a4e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::MoveList & readFrom);
// XP2 declaration 0x21b77d0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::Planning::Instance & readFrom);
// XP2 declaration 0x215cb70
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::Operation::OperationDef & readFrom);
// XP2 declaration 0x215cd00
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::Operation::OperationTeam & readFrom);
// XP2 declaration 0x215cc20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::Operation::OperationTarget & readFrom);
// XP2 declaration 0x215c920
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::Operation::Operation & readFrom);
// XP2 declaration 0x205d530
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::TradeItem & readFrom);
// XP2 declaration 0x2a4ebf0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Map::UnitContainer & readFrom);
// XP2 declaration 0x2bc8450
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Map::Plot::Instance & readFrom);
// XP2 declaration 0x2de97a0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Map::River::Instance & readFrom);
// XP2 declaration 0x2bba6b0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Map::Player::Visibility::PlayerTypeCount & readFrom);
// XP2 declaration 0x2bc13e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Map::Player::Visibility::Manager & readFrom);
// XP2 declaration 0x2bba7e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Map::Player::Visibility::Instance::Layer & readFrom);
// XP2 declaration 0x2bba6f0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Map::Player::Visibility::Instance & readFrom);
// XP2 declaration 0x2dd8490
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Map::Feature::FeatureYields & readFrom);
// XP2 declaration 0x2dd8580
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Map::Feature::NaturalWonderVolcano & readFrom);
// XP2 declaration 0x2dd84e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Map::Feature::Ice & readFrom);
// XP2 declaration 0x2dd8530
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Map::Feature::Volcano & readFrom);
// XP2 declaration 0x2df1530
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Map::Terrain::MountainRange & readFrom);
// XP2 declaration 0x2df1490
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Map::Terrain::CoastalLowland & readFrom);
// XP2 declaration 0x2df1580
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Map::Terrain::NamedTerritory & readFrom);
// XP2 declaration 0x2df14e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Map::Terrain::Desert & readFrom);
// XP2 declaration 0x285e250
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::BuildQueue & readFrom);
// XP2 declaration 0x2824210
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::Operations::Operation & readFrom);
// XP2 declaration 0x285e200
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::FeatureOverride & readFrom);
// XP2 declaration 0x28bfaf0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::FreePowerSource & readFrom);
// XP2 declaration 0x2877fd0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::CulturalIdentity & readFrom);
// XP2 declaration 0x2899420
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::TerrainModifiers & readFrom);
// XP2 declaration 0x28993d0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::HappinessModifiers & readFrom);
// XP2 declaration 0x28bfb90
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::RequiredPowerSource & readFrom);
// XP2 declaration 0x2899380
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::YieldPerTerrainType & readFrom);
// XP2 declaration 0x28bfbe0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::GeneratedPowerSource & readFrom);
// XP2 declaration 0x28bfb40
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::TemporaryPowerSource & readFrom);
// XP2 declaration 0x2868800
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::BuildingYieldModifier & readFrom);
// XP2 declaration 0x2899330
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::DynamicAdjacencyBonus & readFrom);
// XP2 declaration 0x288c2e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::FeatureAppealModifier & readFrom);
// XP2 declaration 0x2877f80
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::PlayerIdentityPresence & readFrom);
// XP2 declaration 0x2899470
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::ImprovementValidTerrain & readFrom);
// XP2 declaration 0x28688a0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::YieldChangeFromFeatures & readFrom);
// XP2 declaration 0x28994c0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::TerrainClassYieldImprovementModifiers & readFrom);
// XP2 declaration 0x2889120
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::Gold & readFrom);
// XP2 declaration 0x28bfaa0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::Power & readFrom);
// XP2 declaration 0x28c88c0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::Trade & readFrom);
// XP2 declaration 0x2872090
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::Combat & readFrom);
// XP2 declaration 0x288c330
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::Growth & readFrom);
// XP2 declaration 0x28825d0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::Culture & readFrom);
// XP2 declaration 0x286fdb0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::Citizens & readFrom);
// XP2 declaration 0x28c5120
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::Religion & readFrom);
// XP2 declaration 0x2868850
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::Buildings & readFrom);
// XP2 declaration 0x2886a50
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::Districts & readFrom);
// XP2 declaration 0x28c6d50
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::Resources & readFrom);
// XP2 declaration 0x29d33c0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::GreatPeople::TimelineEntry & readFrom);
// XP2 declaration 0x29d3460
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::GreatPeople::GuaranteeEntry & readFrom);
// XP2 declaration 0x29d3410
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::GreatPeople::RejectionEntry & readFrom);
// XP2 declaration 0x2a17540
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::ReligionData & readFrom);
// XP2 declaration 0x2dce460
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::SecretSociety & readFrom);
// XP2 declaration 0x29867e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::GrievanceLogItem & readFrom);
// XP2 declaration 0x29605c0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::ArchaeologicalRecord & readFrom);
// XP2 declaration 0x299adf0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Eras::PlayerScores & readFrom);
// XP2 declaration 0x299ae40
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Eras::PlayerChoices & readFrom);
// XP2 declaration 0x299ae90
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Eras::PlayerThresholds & readFrom);
// XP2 declaration 0x29b2cd0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Gossip::Occurrence & readFrom);
// XP2 declaration 0x29b2d20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Gossip::TurnVisibility & readFrom);
// XP2 declaration 0x29729a0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Climate::ResourceConsumed & readFrom);
// XP2 declaration 0x29729f0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Climate::CarbonSequestered & readFrom);
// XP2 declaration 0x2972a40
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Climate::Storm & readFrom);
// XP2 declaration 0x2972ae0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Climate::OneOff & readFrom);
// XP2 declaration 0x2972a90
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Climate::Drought & readFrom);
// XP2 declaration 0x29aa520
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Fallout::Manager & readFrom);
// XP2 declaration 0x29aa570
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Fallout::Instance & readFrom);
// XP2 declaration 0x29e10c0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::History::Moment & readFrom);
// XP2 declaration 0x264bdd0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Economic::PlayerIndustry & readFrom);
// XP2 declaration 0x264be20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Economic::PlayerCorporation & readFrom);
// XP2 declaration 0x264bd80
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Economic::ResourceMonopolySummary & readFrom);
// XP2 declaration 0x2a07440
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::ParkData & readFrom);
// XP2 declaration 0x2a2d6e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::TechNode & readFrom);
// XP2 declaration 0x2979820
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::CivicNode & readFrom);
// XP2 declaration 0x2979870
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::GreatWork & readFrom);
// XP2 declaration 0x2c18f30
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::Experience & readFrom);
// XP2 declaration 0x2da69e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::Operations::OperationQueue & readFrom);
// XP2 declaration 0x2da6990
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::Operations::Node & readFrom);
// XP2 declaration 0x2c12590
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::Archaeology & readFrom);
// XP2 declaration 0x2c1b1b0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::GreatPerson & readFrom);
// XP2 declaration 0x2c29cb0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::SightModifiers & readFrom);
// XP2 declaration 0x2c29b70
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::CombatModifiers & readFrom);
// XP2 declaration 0x2c29bc0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::HealthModifiers & readFrom);
// XP2 declaration 0x2c29c60
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::MovementModifiers & readFrom);
// XP2 declaration 0x2c29d00
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::AttackRangeModifiers & readFrom);
// XP2 declaration 0x2c29c10
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::HealthReligionModifiers & readFrom);
// XP2 declaration 0x2c1c120
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::Hero & readFrom);
// XP2 declaration 0x2c45940
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::Sight::PlotEntry & readFrom);
// XP2 declaration 0x2c488f0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::Trade & readFrom);
// XP2 declaration 0x2c44280
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::Religion & readFrom);
// XP2 declaration 0x2c45580
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::RockBand & readFrom);
// XP2 declaration 0x2c16750
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::Espionage & readFrom);
// XP2 declaration 0x2c11d50
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Trade::Route & readFrom);
// XP2 declaration 0x2bfc9c0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Trade::Vertex & readFrom);
// XP2 declaration 0x2b61790
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::BeliefYield & readFrom);
// XP2 declaration 0x2af3cf0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::CapturedSpy & readFrom);
// XP2 declaration 0x2d555a0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::ComponentID & readFrom);
// XP2 declaration 0x2ab13f0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::MessageData & readFrom);
// XP2 declaration 0x2a7d110
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::PolicyFavor & readFrom);
// XP2 declaration 0x2ab1350
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::PromiseData & readFrom);
// XP2 declaration 0x2b713f0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::CityResource & readFrom);
// XP2 declaration 0x2a7cf30
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::TouristCount & readFrom);
// XP2 declaration 0x2ba8890
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::BasePromotion & readFrom);
// XP2 declaration 0x2a7d160
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::BuildingFavor & readFrom);
// XP2 declaration 0x2a7d020
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::FeatureUnlock & readFrom);
// XP2 declaration 0x269e010
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::HeroClaimData & readFrom);
// XP2 declaration 0x2ab13a0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::IncursionData & readFrom);
// XP2 declaration 0x2ab14e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::CasusBelliData & readFrom);
// XP2 declaration 0x2a7ce40
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::GovernmentSlot & readFrom);
// XP2 declaration 0x2ba09f0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::TreeManagement & readFrom);
// XP2 declaration 0x2af3d90
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::CityWithSources & readFrom);
// XP2 declaration 0x2a7cf80
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::TourismLocation & readFrom);
// XP2 declaration 0x2ab1490
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::CityWarWeariness & readFrom);
// XP2 declaration 0x2a7d070
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::TourismIntoFavor & readFrom);
// XP2 declaration 0x2ba8840
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::ProposedPromotion & readFrom);
// XP2 declaration 0x2a7cfd0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::CultureBombTrigger & readFrom);
// XP2 declaration 0x2ae2e70
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DistrictCreateUnit & readFrom);
// XP2 declaration 0x2ae2f10
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DistrictUnlockTech & readFrom);
// XP2 declaration 0x2b32ed0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::AdditionalPillaging & readFrom);
// XP2 declaration 0x2b32e80
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::ChopFeatureBehavior & readFrom);
// XP2 declaration 0x2ada930
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DiplomacyBlackboard & readFrom);
// XP2 declaration 0x2ae2e20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DistrictCreateYield & readFrom);
// XP2 declaration 0x2ae2f60
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DistrictUnlockCivic & readFrom);
// XP2 declaration 0x2af3e30
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::CounterSpyYieldAward & readFrom);
// XP2 declaration 0x2af3de0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::MissionHistoryRecord & readFrom);
// XP2 declaration 0x2b138d0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::GreatPersonEarnedBoost & readFrom);
// XP2 declaration 0x2a671b0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::ResolutionEffectRefund & readFrom);
// XP2 declaration 0x2ab1440
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DiploVisibilityAddition & readFrom);
// XP2 declaration 0x2ab1530
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DiplomaticYieldModifier & readFrom);
// XP2 declaration 0x269dfc0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::HeroDiscoveryWeightData & readFrom);
// XP2 declaration 0x2ab15d0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DiplomaticCombatModifier & readFrom);
// XP2 declaration 0x2ba87f0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::RandomPromotionSelection & readFrom);
// XP2 declaration 0x2ab1620
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DiploActionPrereqOverride & readFrom);
// XP2 declaration 0x2adae10
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DiplomaticModifierTracker & readFrom);
// XP2 declaration 0x2a7ce90
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::GovernmentSlotReplacement & readFrom);
// XP2 declaration 0x2ab1300
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::OldPromiseData_Do_Not_Use & readFrom);
// XP2 declaration 0x2af3e80
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::TargetCitySpyYieldPercent & readFrom);
// XP2 declaration 0x2ab1580
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DiplomaticMovementModifier & readFrom);
// XP2 declaration 0x2a7cee0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::GovernmentTypeSlotModifier & readFrom);
// XP2 declaration 0x2b617e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::ReligionBuildingYieldModifier & readFrom);
// XP2 declaration 0x2a7d0c0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::GreatWorkObjectTourismModifier & readFrom);
// XP2 declaration 0x2ab1670
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::BannedDiploActionsSpecificCivilizations & readFrom);
// XP2 declaration 0x2ae2ec0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DistrictAndBuildingsCreateUnitWithAbilityByClass & readFrom);
// XP2 declaration 0x2b13880
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::YieldChangePerEarnedGreatPersonClassOnResourceType & readFrom);
// XP2 declaration 0x2d555f0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::CityID & readFrom);
// XP2 declaration 0x2a67160
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::Congress & readFrom);
// XP2 declaration 0x2b0ccc0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::Governors & readFrom);
// XP2 declaration 0x2af3d40
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::OffMapSpy & readFrom);
// XP2 declaration 0x2c9ab10
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Quests::QuestData & readFrom);
// XP2 declaration 0x2d48b60
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Random & readFrom);
// XP2 declaration 0x2c49c90
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Congress::Discussion & readFrom);
// XP2 declaration 0x2c49c60
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Congress::Resolution & readFrom);
// XP2 declaration 0x2920b50
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::District::AppealYieldChange & readFrom);
// XP2 declaration 0x2920b00
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::District::AdjacencyBonusMirror & readFrom);
// XP2 declaration 0x2d55920
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::EraTypes & readFrom);
// XP2 declaration 0x2a378b0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Governor::Instance & readFrom);
// XP2 declaration 0x28316d0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Barbarian::CampLocation & readFrom);
// XP2 declaration 0x263c860
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Barbarian::ClansManager & readFrom);
// XP2 declaration 0x282dcb0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Barbarian::CampLocationEvaluation & readFrom);
// XP2 declaration 0x2828a10
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Barbarian::Instance::ClanPlayerStats & readFrom);
// XP2 declaration 0x2825420
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Barbarian::Instance & readFrom);
// XP2 declaration 0x2d55560
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::PlotCoord & readFrom);
// XP2 declaration 0x2d55c20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::TechTypes & readFrom);
// XP2 declaration 0x2d556e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::UnitTypes & readFrom);
// XP2 declaration 0x233cb40
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameEffects::ModifierObjectReference & object);
// XP2 declaration 0x233ca50
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameEffects::ModifierDefinitionReference & definition);
// XP2 declaration 0x233ccb0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameEffects::ModifierObjectReferenceList & object);
// XP2 declaration 0x2d4e380
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const TrackedValue & readFrom);
// XP2 declaration 0x2d4e340
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameAttribute & readFrom);
// XP2 declaration 0x2d214d0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::City::Operations::Request & readFrom);
// XP2 declaration 0x2d20f80
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::City::Commands::Request & readFrom);
// XP2 declaration 0x2d28880
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Unit::Operations::Request & readFrom);
// XP2 declaration 0x2d28530
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Unit::Commands::Request & readFrom);
// XP2 declaration 0x2d26c10
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Player::Operations::Request & readFrom);
// XP2 declaration 0x2d4e3a0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, TrackedValue & writeTo);
// XP2 declaration 0x2d4e360
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameAttribute & writeTo);
// XP2 declaration 0x2d21530
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::City::Operations::Request & writeTo);
// XP2 declaration 0x2d20fc0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::City::Commands::Request & writeTo);
// XP2 declaration 0x2d288d0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Unit::Operations::Request & writeTo);
// XP2 declaration 0x2d28570
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Unit::Commands::Request & writeTo);
// XP2 declaration 0x2d26c50
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Player::Operations::Request & writeTo);
