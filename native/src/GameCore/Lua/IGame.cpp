#include "GameCore/Lua/IGame.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/Lua/IBarbarianTribes.hpp"
#include "GameCore/Lua/IGameDiplomacy.hpp"
#include "GameCore/Lua/IGameFalloutManager.hpp"
#include "GameCore/Lua/IGameGreatPeople.hpp"
#include "GameCore/Lua/IGameHeroesManager.hpp"
#include "GameCore/Lua/IGameReligion.hpp"
#include "GameCore/Lua/IQuestsManager.hpp"
#include "GameCore/Lua/ITradeManager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticVirtualInstance.inl"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "Lua/Details/Functions.hpp"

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

// Linux XP2 RVA 0x2cb5590
const char * IGame::GetInstanceName() { return "Game"; }

// Linux XP2 RVA 0x2cb2720
void IGame::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_unique<IGame>();
    RegisterMethods(L);
}

// Linux XP2 RVA 0x2cb3ba0
int32 IGame::lGetObjectFromComponentID(lua_State* L) {
    Player::ComponentID key;
    return ::Lua::Details::Get(L, &key, 1) && Utility::PushObject(L, key) ? 1 : 0;
}

} // namespace GameCore::Lua
