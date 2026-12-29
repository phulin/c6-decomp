#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Reconstruction/inc/Platform/Functions.hpp"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Context_Achievements.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGame.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IBarbarians.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGameDiplomacy.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IFalloutManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGameGreatPeople.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGameHeroesManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGameReligion.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IQuestsManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ITradeManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_StaticVirtualInstance.inl"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/Lua/Details/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/RegionEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelationship.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionCondemnFavor.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditReligion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditTreasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditEspionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Alive.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/FormationsAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/BoostSupportAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ErasAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/EspionageAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceResources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ScoringAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/ManagerAccess.inl"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashMap.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/CampLocation.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/UniqueUnitClaimData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelations.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/NuclearReactors.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGameHeroesManager.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.parts/Vertex.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cb27a0
void IGame::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lGetComponentID, "GetComponentID");
    RegisterMethod(L, lGetCurrentGameTurn, "GetCurrentGameTurn");
    RegisterMethod(L, lSetCurrentGameTurn, "SetCurrentGameTurn");
    RegisterMethod(L, lGetLocalPlayer, "GetLocalPlayer");
    RegisterMethod(L, lGetLocalObserver, "GetLocalObserver");
    RegisterMethod(L, lObserverCanSeePlayer, "ObserverCanSeePlayer");
    RegisterMethod(L, lGetTradeManager, "GetTradeManager");
    RegisterMethod(L, lGetGreatPeople, "GetGreatPeople");
    RegisterMethod(L, lGetQuestsManager, "GetQuestsManager");
    RegisterMethod(L, lGetBarbarianManager, "GetBarbarianManager");
    RegisterMethod(L, lGetFalloutManager, "GetFalloutManager");
    RegisterMethod(L, lGetHeroesManager, "GetHeroesManager");
    RegisterMethod(L, lGetRandomSeed, "GetRandomSeed");
    RegisterMethod(L, lSetRandomSeed, "SetRandomSeed");
    RegisterMethod(L, lGetRandNum, "GetRandNum");
    RegisterMethod(L, lIsAllowStrategicCommands, "IsAllowStrategicCommands");
    RegisterMethod(L, lIsAllowTacticalCommands, "IsAllowTacticalCommands");
    RegisterMethod(L, lGetPhaseName, "GetPhaseName");
    RegisterMethod(L, lGetCurrentTurnPhase, "GetCurrentTurnPhase");
    RegisterMethod(L, lGetCurrentTurnPhaseName, "GetCurrentTurnPhaseName");
    RegisterMethod(L, lGetCurrentTurnSegment, "GetCurrentTurnSegment");
    RegisterMethod(L, lGetCurrentTurnSegmentName, "GetCurrentTurnSegmentName");
    RegisterMethod(L, lGetReligion, "GetReligion");
    RegisterMethod(L, lGetGameDiplomacy, "GetGameDiplomacy");
    RegisterMethod(L, lRetirePlayer, "RetirePlayer");
    RegisterMethod(L, lIsVictoryEnabled, "IsVictoryEnabled");
    RegisterMethod(L, lIsDefeatEnabled, "IsDefeatEnabled");
    RegisterMethod(L, lGetDefeatRequirements, "GetDefeatRequirements");
    RegisterMethod(L, lGetVictoryRequirements, "GetVictoryRequirements");
    RegisterMethod(L, lGetWinningTeam, "GetWinningTeam");
    RegisterMethod(L, lGetVictoryProgressForTeam, "GetVictoryProgressForTeam");
    RegisterMethod(L, lSetWinningTeam, "SetWinningTeam");
    RegisterMethod(L, lGetPlayers, "GetPlayers");
    RegisterMethod(L, lWriteHistoryLog, "WriteHistoryLog");
    RegisterMethod(L, lAddWorldViewText, "AddWorldViewText");
    RegisterMethod(L, lGetProperty, "GetProperty");
    RegisterMethod(L, lSetProperty, "SetProperty");
    RegisterMethod(L, lGetProperties, "GetProperties");
    RegisterMethod(L, lGetObjectFromComponentID, "GetObjectFromComponentID");
    RegisterMethod(L, lUnlockAchievement, "UnlockAchievement");
}

// Linux XP2 RVA 0x2cb2720
void IGame::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_LUA("Lua_IGame.cpp"),
            57, 51, 0) IGame());
    }
    RegisterMethods(L);
}

// Linux XP2 RVA 0x2cb3ba0
int32 IGame::lGetObjectFromComponentID(lua_State* L) {
    Player::ComponentID key;
    int result = 1;
    if (!::Lua::Details::Get(L, &key, 1)) goto failed;
    if (!Utility::PushObject(L, key)) goto failed;
    return result;
failed:
    result = 0;
    return result;
}

// Linux XP2 RVA 0x2cb2790
Game::Instance* IGame::GetInstance(lua_State*, int) {
    return Context::Globals::GetGame();
}

// Linux XP2 RVA 0x2cb2b60
int32 IGame::lGetTradeManager(lua_State* L) {
    if (GetInstance(L, 1)) {
        ITradeManager::Push(L, &Trade::Manager::Edit());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb2b90
int32 IGame::lGetGreatPeople(lua_State* L) {
    if (GetInstance(L, 1)) {
        IGameGreatPeople::Push(L, &Game::GreatPeople::Edit());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb2bc0
int32 IGame::lGetQuestsManager(lua_State* L) {
    if (GetInstance(L, 1)) {
        IQuestsManager::Push(L, &Quests::Manager::Edit());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb2bf0
int32 IGame::lGetBarbarianManager(lua_State* L) {
    if (GetInstance(L, 1)) {
        IBarbarianTribes::Push(L, &Barbarian::Manager::Edit());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb2c20
int32 IGame::lGetFalloutManager(lua_State* L) {
    if (GetInstance(L, 1)) {
        IGameFalloutManager::Push(L, &Game::Fallout::Manager::Edit());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb2d10
int32 IGame::lGetReligion(lua_State* L) {
    if (GetInstance(L, 1)) {
        IGameReligion::Push(L, &Game::Religion::Edit());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb2d40
int32 IGame::lGetGameDiplomacy(lua_State* L) {
    if (GetInstance(L, 1)) {
        IGameDiplomacy::Push(L, &Game::DiplomaticRelations::Edit());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb2ce0
int32 IGame::lGetPhaseName(lua_State* L) {
    const auto* name = GetInstance(L, 1)->GetCurrentTurnPhaseName();
    if (name) {
        lua_pushstring(L, name);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb2b20
int32 IGame::lGetComponentID(lua_State* L) {
    ::Lua::Details::Push(L, GetInstance(L, 1)->GetComponentID());
    return 1;
}

// Linux XP2 RVA 0x2cb2c80
int32 IGame::lGetRandNum(lua_State* L) {
    auto* game = GetInstance(L, 1);
    const int limit = lua_tointeger(L, 1);
    const char* reason = lua_tostring(L, 2);
    lua_pushinteger(L, game && static_cast<unsigned int>(static_cast<unsigned short>(limit))
        ? game->GetRandNum(static_cast<unsigned short>(limit), reason) : 0);
    return 1;
}

// Linux XP2 RVA 0x2cb2d70
int32 IGame::lRetirePlayer(lua_State* L) {
    if (auto* game = GetInstance(L, 1)) {
        const auto player = PlayerTypes(lua_tointeger(L, 1));
        if (int(player) != -1) game->GetVictoryManager().RetirePlayer(player);
    }
    return 0;
}

// Linux XP2 RVA 0x2cb3210
int32 IGame::lSetWinningTeam(lua_State* L) {
    if (auto* game = GetInstance(L, 1)) {
        const auto team = TeamTypes(lua_tointeger(L, 1));
        const auto victory = VictoryTypes(lua_tointeger(L, 2));
        if (int(team) != -1) game->GetVictoryManager().SetWinningTeam(team, victory);
    }
    return 0;
}

// Linux XP2 RVA 0x2cb3a90
int32 IGame::lGetProperty(lua_State* L) {
    const auto& properties = GetInstance(L, 1)->GetDynamicProperties();
    const int top = lua_gettop(L);
    if (top >= 1) return Utility::GetProperty(L, top == 1 ? 1 : 2, properties);
    return 0;
}

// Linux XP2 RVA 0x2cb3ae0
int32 IGame::lSetProperty(lua_State* L) {
    auto& properties = GetInstance(L, 1)->EditDynamicProperties();
    const int top = lua_gettop(L);
    if (top < 2) return 0;
    uint key;
    const auto result = Utility::SetProperty(L, top == 2 ? 1 : 2, properties, &key);
    if (result == Utility::PropertyResult::Updated || result == Utility::PropertyResult::Removed)
        Reporting::Event::Send(0x4082a91eu, int(key));
    return 0;
}

// Linux XP2 RVA 0x2cb2dc0
int32 IGame::lIsVictoryEnabled(lua_State* L) {
    int type = -1;
    switch (lua_type(L, 1)) {
    case 3: type = lua_tointeger(L, 1); break;
    case 4: type = int(Utilities::MakeHash(lua_tostring(L, 1))); break;
    default: luaL_error(L, "Invalid argument type.  Expected number or string.");
    }
    auto& victory = GetInstance(L, 1)->GetVictoryManager();
    lua_pushboolean(L, victory.IsVictoryEnabled(VictoryTypes(type)));
    return 1;
}

// Linux XP2 RVA 0x2cb2e50
int32 IGame::lIsDefeatEnabled(lua_State* L) {
    int type = -1;
    switch (lua_type(L, 1)) {
    case 3: type = lua_tointeger(L, 1); break;
    case 4: type = int(Utilities::MakeHash(lua_tostring(L, 1))); break;
    default: luaL_error(L, "Invalid argument type.  Expected number or string.");
    }
    auto& victory = GetInstance(L, 1)->GetVictoryManager();
    lua_pushboolean(L, victory.IsDefeatEnabled(DefeatTypes(type)));
    return 1;
}

// Linux XP2 RVA 0x2cb2ee0
int32 IGame::lGetDefeatRequirements(lua_State* L) {
    const auto owner = PlayerTypes(luaL_checkinteger(L, 1));
    int typeValue = -1;
    switch (lua_type(L, 2)) {
    case 3: typeValue = lua_tointeger(L, 2); break;
    case 4: typeValue = int(Utilities::MakeHash(lua_tostring(L, 2))); break;
    default: luaL_error(L, "Invalid argument type.  Expected number or string.");
    }
    const auto type = DefeatTypes(typeValue);
    int value = -1;
    const auto set = GetInstance(L, 1)->GetVictoryManager().GetDefeatRequirements(type, owner);
    if (set) value = set->GetInstanceId();
    lua_pushinteger(L, value);
    return 1;
}

// Linux XP2 RVA 0x2cb2fc0
int32 IGame::lGetVictoryRequirements(lua_State* L) {
    const auto owner = TeamTypes(luaL_checkinteger(L, 1));
    int typeValue = -1;
    switch (lua_type(L, 2)) {
    case 3: typeValue = lua_tointeger(L, 2); break;
    case 4: typeValue = int(Utilities::MakeHash(lua_tostring(L, 2))); break;
    default: luaL_error(L, "Invalid argument type.  Expected number or string.");
    }
    const auto type = VictoryTypes(typeValue);
    int value = -1;
    const auto set = GetInstance(L, 1)->GetVictoryManager().GetVictoryRequirements(type, owner);
    if (set) value = set->GetInstanceId();
    lua_pushinteger(L, value);
    return 1;
}

// Linux XP2 RVA 0x2cb30a0
int32 IGame::lGetWinningTeam(lua_State* L) {
    const auto team = GetInstance(L, 1)->GetVictoryManager().GetWinningTeam();
    const auto type = GetInstance(L, 1)->GetVictoryManager().GetWinningVictoryType();
    if (int(team) != -1) {
        if (L->m_apistack.top + 2 > L->m_apistack.alloc_top)
            L->m_callStack.growApiStack(L, 2);
        lua_pushinteger(L, int(team));
        lua_pushinteger(L, int(type));
        return 2;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb3120
int32 IGame::lGetVictoryProgressForTeam(lua_State* L) {
    VictoryTypes eVictoryType;
    if (lua_isnumber(L, 1)) {
        eVictoryType = VictoryTypes(lua_tointeger(L, 1));
    } else if (lua_isstring(L, 1)) {
        eVictoryType = VictoryTypes(Utilities::MakeHash(lua_tostring(L, 1)));
    } else {
        luaL_error(L, "Invalid argument type.  Expected number or string.");
        eVictoryType = VictoryTypes(-1);
    }

    const TeamTypes iTeamType = TeamTypes(luaL_checkinteger(L, 2));
    int current = 0;
    int total = 0;
    const bool bResult = GetInstance(L, 1)->GetVictoryManager().GetVictoryProgress(
        iTeamType, eVictoryType, current, total);
    if (bResult) {

        lua_pushnumber(L, total ? static_cast<float>(current) / static_cast<float>(total) : 0.0f);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb3270
int32 IGame::lGetPlayers(lua_State* L) {
    bool bIncludeMajor;
    bool bIncludeMinor;
    bool bIncludeHuman;
    bool bIncludeNonHuman;
    bool bIncludeAlive;
    bool bIncludeDead;
    if (lua_istable(L, 1)) {
        int iIncludeMajor;
        int iIncludeMinor;
        int iIncludeHuman;
        int iIncludeNonHuman;
        int iIncludeAlive;
        int iIncludeDead;
        lua_getfield(L, 1, "Major");
        iIncludeMajor = lua_isboolean(L, -1) ? lua_toboolean(L, -1) : -1;

        lua_getfield(L, 1, "Minor");
        iIncludeMinor = lua_isboolean(L, -1) ? lua_toboolean(L, -1) : -1;

        lua_getfield(L, 1, "Human");
        iIncludeHuman = lua_isboolean(L, -1) ? lua_toboolean(L, -1) : -1;

        lua_getfield(L, 1, "Nonhuman");
        iIncludeNonHuman = lua_isboolean(L, -1) ? lua_toboolean(L, -1) : -1;

        lua_getfield(L, 1, "Alive");
        iIncludeAlive = lua_isboolean(L, -1) ? lua_toboolean(L, -1) : -1;

        lua_getfield(L, 1, "Dead");
        iIncludeDead = lua_isboolean(L, -1) ? lua_toboolean(L, -1) : -1;

        bIncludeMajor = (iIncludeMajor & iIncludeMinor) == -1 || iIncludeMajor == 1;
        bIncludeMinor = (iIncludeMajor & iIncludeMinor) == -1 || iIncludeMinor == 1;
        bIncludeHuman = (iIncludeHuman & iIncludeNonHuman) == -1 || iIncludeHuman == 1;
        bIncludeNonHuman = (iIncludeHuman & iIncludeNonHuman) == -1 || iIncludeNonHuman == 1;
        bIncludeAlive = (iIncludeAlive & iIncludeDead) == -1 || iIncludeAlive == 1;
        bIncludeDead = (iIncludeAlive & iIncludeDead) == -1 || iIncludeDead == 1;
    } else {
        bIncludeMajor = true;
        bIncludeMinor = true;
        bIncludeHuman = true;
        bIncludeNonHuman = true;
        bIncludeAlive = true;
        bIncludeDead = true;
    }

    Game::Instance* pGame = GetInstance(L, 1);
    lua_getglobal(L, "Players");
    lua_createtable(L, 0, 0);
    int i = 1;
    const auto& players = Player::Manager::GetInstance().GetWasEverAlive();
    for (Player::Instance* pkPlayer : players) {
        bool bInclude = pkPlayer->IsMajor() ? bIncludeMajor : bIncludeMinor;
        if (bInclude) bInclude = pkPlayer->IsHuman() ? bIncludeHuman : bIncludeNonHuman;
        if (bInclude) bInclude = pkPlayer->IsAlive() ? bIncludeAlive : bIncludeDead;
        if (bInclude) {
            lua_rawgeti(L, lua_gettop(L), int(pkPlayer->GetID()));
            lua_rawseti(L, lua_gettop(L), i);
            ++i;
        }
    }
    return 1;
}

// Linux XP2 RVA 0x2cb3b60
int32 IGame::lGetProperties(lua_State* L) {
    Game::Instance* pkInstance = GetInstance(L, 1);
    auto& properties = pkInstance->EditDynamicProperties();
    Context::Globals::GetScriptSystem()->PushDataVariantMap(L, properties, true);
    return 1;
}

// Linux XP2 RVA 0x2cb3bf0
int32 IGame::lUnlockAchievement(lua_State * L) {
    const auto value = luaL_checkinteger(L, 1);
    const auto value2 = luaL_checklstring(L, 2, nullptr);
    if (Platform::strcmp(value2, "DLC3_ACHIEVEMENT_10") == 0) {
        auto* context = GameCore::Context::Globals::EditContext();
        if (context) {
            auto* achievements = context->EditAchievements();
            if (achievements) {
                achievements->UnlockAchievement(static_cast<GameCore::PlayerTypes>(value), value2);
                return 0;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2cb35c0
int32 IGame::lWriteHistoryLog(lua_State * L) {
    return 0;
}

// Linux XP2 RVA 0x2cb2c50
int32 IGame::lGetHeroesManager(lua_State* L) {
    if (!GetInstance(L, 1)) return 0;
    IGameHeroesManager::Push(L, &Game::HeroesManager::Edit());
    return 1;
}

} // namespace GameCore::Lua
