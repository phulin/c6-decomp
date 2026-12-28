#include "Lua/Table.hpp"
#include "Lua/Table.inl"
#include "GameCore/ResolutionTypes.hpp"
#include "GameCore/Functions.hpp"
#include "Types/Vector.hpp"
#include "Types/Functions.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/TurnSegmentTypes.hpp"
#include "String/BasicT.hpp"
#include "String/Functions.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "Platform/Functions.hpp"
#include "String/Encoding.hpp"
#include "auto/GameEffects/GreatPersonIndividualReference.inl"
#include "auto/GameCore/City/Districts.inl"
#include "auto/GameCore/City/Operations/Build.inl"
#include "GameCore/Cache/Lua/IWorldCongress.hpp"
#include "GameCore/Cache/Congress/Manager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "au/GameCore/Cache/Lua/IWorldCongress.cpp.h"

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
