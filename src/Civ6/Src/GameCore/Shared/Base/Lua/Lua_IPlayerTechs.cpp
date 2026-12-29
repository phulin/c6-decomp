#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerTechs.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.inl"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cdcc30
void IPlayerTechs::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lResearchQueue, 0, "lResearchQueue", 0);
    lua_setfield(L, t, "ResearchQueue");
    hks_pushnamedcclosure(L, lResearchQueueAux, 0, "lResearchQueueAux", 0);
    lua_setfield(L, t, "ResearchQueueAux");
    hks_pushnamedcclosure(L, lGetScienceYield, 0, "lGetScienceYield", 0);
    lua_setfield(L, t, "GetScienceYield");
    hks_pushnamedcclosure(L, lIsResearchingTech, 0, "lIsResearchingTech", 0);
    lua_setfield(L, t, "IsResearchingTech");
    hks_pushnamedcclosure(L, lGetResearchingTech, 0, "lGetResearchingTech", 0);
    lua_setfield(L, t, "GetResearchingTech");
    hks_pushnamedcclosure(L, lGetResearchCost, 0, "lGetResearchCost", 0);
    lua_setfield(L, t, "GetResearchCost");
    hks_pushnamedcclosure(L, lGetResearchProgress, 0, "lGetResearchProgress", 0);
    lua_setfield(L, t, "GetResearchProgress");
    hks_pushnamedcclosure(L, lGetTurnsLeft, 0, "lGetTurnsLeft", 0);
    lua_setfield(L, t, "GetTurnsLeft");
    hks_pushnamedcclosure(L, lGetTurnsToResearch, 0, "lGetTurnsToResearch", 0);
    lua_setfield(L, t, "GetTurnsToResearch");
    hks_pushnamedcclosure(L, lCanResearch, 0, "lCanResearch", 0);
    lua_setfield(L, t, "CanResearch");
    hks_pushnamedcclosure(L, lHasTech, 0, "lHasTech", 0);
    lua_setfield(L, t, "HasTech");
    hks_pushnamedcclosure(L, lSetTech, 0, "lSetTech", 0);
    lua_setfield(L, t, "SetTech");
    hks_pushnamedcclosure(L, lHasBoostBeenTriggered, 0, "lHasBoostBeenTriggered", 0);
    lua_setfield(L, t, "HasBoostBeenTriggered");
    hks_pushnamedcclosure(L, lTriggerBoost, 0, "lTriggerBoost", 0);
    lua_setfield(L, t, "TriggerBoost");
    hks_pushnamedcclosure(L, lReverseBoost, 0, "lReverseBoost", 0);
    lua_setfield(L, t, "ReverseBoost");
    hks_pushnamedcclosure(L, lSetResearchProgress, 0, "lSetResearchProgress", 0);
    lua_setfield(L, t, "SetResearchProgress");
    hks_pushnamedcclosure(L, lSetResearchingTech, 0, "lSetResearchingTech", 0);
    lua_setfield(L, t, "SetResearchingTech");
    hks_pushnamedcclosure(L, lChangeCurrentResearchProgress, 0, "lChangeCurrentResearchProgress", 0);
    lua_setfield(L, t, "ChangeCurrentResearchProgress");
}

// Linux XP2 RVA 0x2cdcf60
int32 IPlayerTechs::lResearchQueue(lua_State* L) {
    lua_createtable(L, 1, 0);
    hks_pushnamedcclosure(L, lResearchQueueAux, 1, "IPlayerTechs::lResearchQueueAux", 0);
    lua_pushvalue(L, 1);
    return 2;
}

// Linux XP2 RVA 0x2cdd100
int32 IPlayerTechs::lSetResearchingTech(lua_State* L) {
    Player::Techs* pkInstance = GetInstance(L, 1, true);
    if (lua_istable(L, 2)) {
        Utility::NumberOrHashArray kArray;
        Utility::GetNumberOrHashArray(L, 2, kArray);
        if (kArray.size()) {
            // XP2 passes its int-backed enum IDs straight to the queue constructor.
            Utilities::Queue<TechTypes, 4> kQueue(
                reinterpret_cast<const TechTypes*>(kArray.data()), kArray.size());
            Player::Techs::InsertMode eInsertMode = Player::Techs::EXCLUSIVE;
            if (lua_gettop(L) >= 3)
                eInsertMode = static_cast<Player::Techs::InsertMode>(lua_tointeger(L, 3));
            pkInstance->SetResearchingTech(kQueue, eInsertMode);
        }
    } else {
        TechTypes eTech = static_cast<TechTypes>(Utility::GetNumberOrHash(L, 2));
        Player::Techs::InsertMode eInsertMode = Player::Techs::EXCLUSIVE;
        if (lua_gettop(L) >= 3)
            eInsertMode = static_cast<Player::Techs::InsertMode>(lua_tointeger(L, 3));
        pkInstance->SetResearchingTech(eTech, eInsertMode);
    }
    lua_tointeger(L, 2);
    return 1;
}

// Linux XP2 RVA 0x2cdd080
int32 IPlayerTechs::lGetTurnsLeft(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetTurnsLeft());
    return 1;
}

// Linux XP2 RVA 0x2cdd0b0
int32 IPlayerTechs::lGetTurnsToResearch(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetTurnsLeft(TechTypes(lua_tointeger(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x2cdcfb0
int32 IPlayerTechs::lResearchQueueAux(lua_State* L) {
    auto* techs = GetInstance(L, 1, true);
    lua_pushvalue(L, -10003); // lua_upvalueindex(1)
    const int cursor = lua_gettop(L);
    lua_rawgeti(L, cursor, 1);
    const unsigned index = lua_type(L, -1) > 0 ? unsigned(lua_tointeger(L, -1)) + 1 : 0;
    const auto* tech = techs->GetResearchQueue().GetAt(index);
    lua_pop(L, 1);
    lua_pushinteger(L, int(index));
    lua_rawseti(L, cursor, 1);
    if (tech) {
        lua_pushinteger(L, int(*tech));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cdd240
void IPlayerTechs::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
