#pragma once
#include "GameEffects/Effects/DiplomacyThirdPartyWarmonger.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/Warning.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/DiplomacyConvertCity.hpp"
#include "GameEffects/Effects/DiplomacyCulturalId.hpp"
#include "GameEffects/Effects/DiplomacyTension.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
namespace GameEffects::Effects {
inline int DiplomacyThirdPartyWarmonger::GetTotalGrievancesAgainst(GameCore::PlayerTypes target,
                                                              GameCore::PlayerTypes skippedPlayer) {
    int grievances = 0;
    const auto & aliveMajors = GameCore::Context::Globals::GetGame()->GetPlayerManager().GetAliveMajors();
    auto player = aliveMajors.begin();
    const auto end = aliveMajors.end();
    for (; player != end; ++player) {
        if ((*player)->GetID() != target && (*player)->GetID() != skippedPlayer)
            grievances += (*player)->GetDiplomacy().GetGrievancesFromPlayer(target);
    }
    return grievances < 0 ? 0 : grievances;
}
}
