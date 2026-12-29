#pragma once
#include "Reconstruction/inc/GameEffects/Requirements/Victory/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ScoringAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Scoring.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
namespace GameEffects::Requirements::Victory {
inline int GetScoreForTeam(TeamScoreVec& scores, GameCore::TeamTypes team) {
    int result = -1;
    for (auto it = scores.begin(); it != scores.end(); ++it) {
        const auto* members = std::get<0>(*it);
        const auto currentTeam = GameCore::Context::Globals::GetPlayerManager().GetListTeamID(members);
        if (currentTeam == team) {
            result = std::get<1>(*it);
            break;
        }
    }
    return result;
}
}
namespace GameEffects::Requirements::Victory {
inline bool ContainsTeam(TeamScoreVec& scores, GameCore::TeamTypes team) {
    return std::any_of(scores.begin(), scores.end(),
        // Linux XP2 RVA 0x240a150
        [team](const TeamScoreVec::value_type& row) {
            const auto* members = std::get<0>(row);
            return GameCore::Context::Globals::GetPlayerManager().GetListTeamID(members) == team;
        });
}
}
