#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerInfluence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/LinearBlock.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cda4b0
void IPlayerInfluence::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lCanGiveInfluence, 0, "lCanGiveInfluence", 0);
    lua_setfield(L, t, "CanGiveInfluence");
    hks_pushnamedcclosure(L, lGiveFreeTokenToPlayer, 0, "lGiveFreeTokenToPlayer", 0);
    lua_setfield(L, t, "GiveFreeTokenToPlayer");
    hks_pushnamedcclosure(L, lGetPointsEarned, 0, "lGetPointsEarned", 0);
    lua_setfield(L, t, "GetPointsEarned");
    hks_pushnamedcclosure(L, lGetPointsPerTurn, 0, "lGetPointsPerTurn", 0);
    lua_setfield(L, t, "GetPointsPerTurn");
    hks_pushnamedcclosure(L, lGetPointsThreshold, 0, "lGetPointsThreshold", 0);
    lua_setfield(L, t, "GetPointsThreshold");
    hks_pushnamedcclosure(L, lGetTokensPerThreshold, 0, "lGetTokensPerThreshold", 0);
    lua_setfield(L, t, "GetTokensPerThreshold");
    hks_pushnamedcclosure(L, lGetTokensToGive, 0, "lGetTokensToGive", 0);
    lua_setfield(L, t, "GetTokensToGive");
    hks_pushnamedcclosure(L, lChangeTokensToGive, 0, "lChangeTokensToGive", 0);
    lua_setfield(L, t, "ChangeTokensToGive");
    hks_pushnamedcclosure(L, lCanReceiveInfluence, 0, "lCanReceiveInfluence", 0);
    lua_setfield(L, t, "CanReceiveInfluence");
    hks_pushnamedcclosure(L, lGetSuzerain, 0, "lGetSuzerain", 0);
    lua_setfield(L, t, "GetSuzerain");
    hks_pushnamedcclosure(L, lGetTokensReceived, 0, "lGetTokensReceived", 0);
    lua_setfield(L, t, "GetTokensReceived");
    hks_pushnamedcclosure(L, lGetMostTokensReceived, 0, "lGetMostTokensReceived", 0);
    lua_setfield(L, t, "GetMostTokensReceived");
}

// Linux XP2 RVA 0x2cda6d0
int32 IPlayerInfluence::lGiveFreeTokenToPlayer(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    instance->GiveFreeTokenToPlayer(static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2)));
    return 0;
}

// Linux XP2 RVA 0x2cda710
void IPlayerInfluence::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
