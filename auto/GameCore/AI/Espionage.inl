#pragma once
#include "GameCore/AI/Espionage.hpp"
#include "FAutoVariableAccess.inl"
#include "FAutoArchive.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/Instance.hpp"
namespace GameCore::AI {
inline FAutoArchive & Espionage::GetAutoArchive() {
    return m_syncArchive;
}
}
namespace GameCore::AI {
inline void Espionage::InitArchive() {
    m_syncArchive.SetID(m_player->IsParticipant()
        ? Player::ComponentID{m_player->GetID(), 0, Player::ComponentID::AI_ESPIONAGE}.GetBits()
        : UINT32_MAX);
}
}
namespace GameCore::AI {
inline void Espionage::OnSpyMissionCompleted(GameCore::AI::EspionageAct spyMission, GameCore::PlayerTypes player, GameCore::City::Instance * city, bool detected) {
    if (!detected || city->GetOwner() != m_player->GetID()) return;
    auto& count = m_spyMissionsAgainstMe.edit()[static_cast<unsigned>(spyMission)];
    count = int(unsigned(count) + 1u);
}
}
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Resolution.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "AutoVariable/Functions.hpp"
#include "c6elems.hpp"
#include "GameCore/AI/CivicAnalysis.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/PlotEvaluation.hpp"
#include "GameCore/AI/PolicyAnalysis.hpp"
#include "GameCore/AI/ResolutionAnalysis.hpp"
#include "GameCore/AI/RockBandAnalysis.hpp"
#include "GameCore/AI/TechTreeAnalysis.hpp"
#include "GameCore/Player/Operations/Request.hpp"
#include "GameCore/Unit/Sight/PlotEntry.hpp"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "FixedPointT.inl"
#include "GameCore/AI/AiEvent.hpp"
#include "GameCore/AI/CityKnowledge.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/EspionageCityAnalysis.inl"
#include "GameCore/AI/Functions.hpp"
#include "GameCore/AI/GameEffectAnalyzer.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/GlobalAi.inl"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/ValueHorizon.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Logging.inl"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Definition/UnitPromotion.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/EspionageResultTypes.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Commands/Promote.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Operations/SpyDisruptRocketry.hpp"
#include "GameCore/Unit/Operations/SpyGainSources.hpp"
#include "GameCore/Unit/Operations/SpyGreatWorkHeist.hpp"
#include "GameCore/Unit/Operations/SpyListeningPost.hpp"
#include "GameCore/Unit/Operations/SpyRecruitPartisans.hpp"
#include "GameCore/Unit/Operations/SpySabotageProduction.hpp"
#include "GameCore/Unit/Operations/SpySiphonFunds.hpp"
#include "GameCore/Unit/Operations/SpyStealTechBoost.hpp"
#include "GameCore/Unit/Operations/XP1/SpyFabricateScandal.hpp"
#include "GameCore/Unit/Operations/XP1/SpyFomentUnrest.hpp"
#include "GameCore/Unit/Operations/XP1/SpyNeutralizeGovernor.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/DatabaseUtility.hpp"
#include "String/BasicT.inl"
#include "Types/Vector.inl"
#include "GameCore/Definition/AiScoutUse.hpp"
#include "AutoVariableBodies.hpp"
namespace GameCore::AI {
inline void Espionage::NoteCapturedSpy(const GameCore::Player::CityID & cityId,
                                GameCore::PlayerTypes player) {
    bool haveCity = false;
    for (unsigned i = 0; i < m_citySpyMemoryCityId.get().size(); ++i) {
        if (m_citySpyMemoryCityId.get().at(i) == cityId) {
            m_citySpyMemoryCaptures.edit()[i] += 1;
            m_citySpyMemoryTurn.edit()[i] =
                GameCore::Game::GetInstance().GetCurrentGameTurn();
            haveCity = true;
        }
    }
    if (haveCity) return;
    m_citySpyMemoryCityId.edit().push_back(cityId);
    m_citySpyMemoryCaptures.edit().push_back(1);
    m_citySpyMemoryTurn.edit().push_back(
        GameCore::Game::GetInstance().GetCurrentGameTurn());
}
}
