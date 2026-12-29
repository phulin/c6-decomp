#include "CivTech/Libs/Lua/Lua_Types.h"
#include "CivTech/Libs/Lua/Lua_Types.parts/Table.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Reconstruction/inc/Platform/Functions.hpp"
#include "CivTech/Libs/String/Common/String_Encoding.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.parts/GreatPersonIndividualReference.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Lua_IWorldCongress.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_World_Congress.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Lua_IWorldCongress.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27b60c0
void IWorldCongress::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetResolutions, 0, "lGetResolutions", 0);
    lua_setfield(L, t, "GetResolutions");
    hks_pushnamedcclosure(L, lGetVotesandFavorCost, 0, "lGetVotesandFavorCost", 0);
    lua_setfield(L, t, "GetVotesandFavorCost");
    hks_pushnamedcclosure(L, lGetMeetingStatus, 0, "lGetMeetingStatus", 0);
    lua_setfield(L, t, "GetMeetingStatus");
    hks_pushnamedcclosure(L, lGetProposals, 0, "lGetProposals", 0);
    lua_setfield(L, t, "GetProposals");
    hks_pushnamedcclosure(L, lGetEmergencies, 0, "lGetEmergencies", 0);
    lua_setfield(L, t, "GetEmergencies");
    hks_pushnamedcclosure(L, lIsInSession, 0, "lIsInSession", 0);
    lua_setfield(L, t, "IsInSession");
    hks_pushnamedcclosure(L, lGetReview, 0, "lGetReview", 0);
    lua_setfield(L, t, "GetReview");
    hks_pushnamedcclosure(L, lGetTurnsUntilSpecialSessionAllowed, 0, "lGetTurnsUntilSpecialSessionAllowed", 0);
    lua_setfield(L, t, "GetTurnsUntilSpecialSessionAllowed");
    hks_pushnamedcclosure(L, lGetPreviousVotesOnResolution, 0, "lGetPreviousVotesOnResolution", 0);
    lua_setfield(L, t, "GetPreviousVotesOnResolution");
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27b9ec0
int32 IWorldCongress::lGetTurnsUntilSpecialSessionAllowed(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    if (instance) {
        lua_pushinteger(L, instance->GetTurnsUntilSpecialMeeting());
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x27b8b20
int32 IWorldCongress::lIsInSession(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    if (instance) {
        lua_pushboolean(L, instance->IsInSession());
        return 1;
    }
    return 0;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27b6fa0
int32 IWorldCongress::lGetMeetingStatus(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    if (instance) {
        auto turnPercentage = instance->GetTurnPercentage();
        const auto turnsUntilMeeting = instance->GetTurnsUntilMeeting();
        auto create = ::Lua::Table::Create(L, 2, 0);
        create["Percentage"] = turnPercentage.AsInt();
        create["TurnsLeft"] = turnsUntilMeeting;
        create.Push();
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x27b9f00
int32 IWorldCongress::lGetPreviousVotesOnResolution(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto value = lua_tointeger(L, 2);
    if (instance) {
        auto singleReviewItem = instance->GetSingleReviewItem(static_cast<GameCore::ResolutionTypes>(value));
        if (singleReviewItem.ePlayer.size() != 0) {
            auto resolutionSummary = instance->GetResolutionSummary(static_cast<GameCore::ResolutionTypes>(value), true);
            if (resolutionSummary.size() == 5) {
                auto create = ::Lua::Table::Create(L, 0, 9);
                create["Type"] = static_cast<GameCore::ResolutionTypes>(value);
                create["ChosenOption"] = resolutionSummary[0].c_str();
                create["TargetType"] = instance->GetResolutionTypeString(static_cast<GameCore::ResolutionTypes>(value));
                create["RejectedOption"] = resolutionSummary[1].c_str();
                create["ChosenLabel"] = resolutionSummary[2].c_str();
                create["RejectedLabel"] = resolutionSummary[3].c_str();
                create["ChosenThing"] = resolutionSummary[4].c_str();
                create["Winner"] = instance->GetResolutionWinningPlayer(static_cast<GameCore::ResolutionTypes>(value));
                auto create2 = ::Lua::Table::Create(L, 0, singleReviewItem.ePlayer.size());
                for (int i2 = 0; i2 < singleReviewItem.ePlayer.size(); ++i2) {
                    auto create3 = ::Lua::Table::Create(L, 6, 0);
                    create3["PlayerID"] = singleReviewItem.ePlayer[i2];
                    create3["Votes"] = singleReviewItem.NumVotes[i2];
                    create3["OptionChosen"] = singleReviewItem.OptionChosen[i2];
                    create3["OptionChosenLabel"] = singleReviewItem.OptionChosenLabel[i2].c_str();
                    create3["OptionChosenDescription"] = singleReviewItem.OptionChosenDescription[i2].c_str();
                    create3["ResolutionTarget"] = singleReviewItem.ResolutionTarget[i2].c_str();
                    create2[i2] = create3;
                }
                create["PlayerSelections"] = create2;
                create.Push();
                return 1;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27b6e20
int32 IWorldCongress::lGetVotesandFavorCost(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto value = lua_tointeger(L, 2);
    if (instance) {
        ::Types::Vector<int, ::Types::LinearAlloc::Default<1u, 0u> > vector;
        const auto maxVotesandFavorArray = instance->GetMaxVotesandFavorArray(static_cast<GameCore::PlayerTypes>(value), vector);
        auto create = ::Lua::Table::Create(L, vector.size(), 1);
        create["MaxVotes"] = maxVotesandFavorArray;
        for (int i2 = 0; i2 < vector.size(); ++i2) {
            create[i2] = vector[i2];
        }
        create.Push();
        return 1;
    }
    return 0;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27b6260
int32 IWorldCongress::lGetResolutions(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto player = static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2));
    if (!instance) return 0;
    ::Types::Vector<GameCore::ResolutionTypes, ::Types::LinearAlloc::Default<1u, 0u>> resolutions;
    const auto stage = instance->GetResolutions(resolutions, player);
    auto table = ::Lua::Table::Create(L, resolutions.size(), 1);
    table["Stage"] = static_cast<unsigned int>(stage);
    for (uint i = 0; i < resolutions.size(); ++i) {
        if (stage == static_cast<GameCore::TurnSegmentTypes>(-1255512453)) {
            auto entry = ::Lua::Table::Create(L, 0, 5);
            const auto targets = instance->GetPossibleResolutionTargetsForUI(player, resolutions[i]);
            auto targetTable = ::Lua::Table::Create(L, targets.size(), 0);
            int k = 1;
            for (auto& target : targets) targetTable[k++] = target.c_str();
            entry["PossibleTargets"] = targetTable;
            ::Types::Vector<GameCore::PlayerTypes, ::Types::LinearAlloc::Default<1u, 0u>> favored;
            ::Types::Vector<GameCore::PlayerTypes, ::Types::LinearAlloc::Default<1u, 0u>> disfavored;
            instance->GetResolutionFavored(resolutions[i], favored, disfavored);
            auto favoredTable = ::Lua::Table::Create(L, favored.size(), 0);
            k = 1;
            for (auto id : favored) favoredTable[k++] = id;
            entry["FavoredPlayerIDs"] = favoredTable;
            auto disfavoredTable = ::Lua::Table::Create(L, disfavored.size(), 0);
            k = 1;
            for (auto id : disfavored) disfavoredTable[k++] = id;
            entry["DisfavoredPlayerIDs"] = disfavoredTable;
            entry["TargetType"] = instance->GetResolutionTypeString(resolutions[i]);
            entry["Type"] = resolutions[i];
            table[i + 1] = entry;
        } else {
            auto entry = ::Lua::Table::Create(L, 0, 9);
            const auto resolution = resolutions[i];
            const auto summary = instance->GetResolutionSummary(resolution, false);
            if (summary.size() != 5) return 0;
            entry["Type"] = resolution;
            entry["TargetType"] = instance->GetResolutionTypeString(resolution);
            entry["ChosenOption"] = summary[0].c_str();
            entry["RejectedOption"] = summary[1].c_str();
            entry["ChosenLabel"] = summary[2].c_str();
            entry["RejectedLabel"] = summary[3].c_str();
            entry["ChosenThing"] = summary[4].c_str();
            entry["Winner"] = instance->GetResolutionWinningPlayer(resolution);
            entry["IsNew"] = instance->AreResolutionsNew();
            table[i + 1] = entry;
        }
    }
    table.Push();
    return 1;
}

} // namespace GameCore::Cache::Lua
