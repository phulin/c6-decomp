#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

#include <algorithm>
#include <utility>
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_Args_Handle.parts/Handle.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "au/GameCore/AI/VictorySupportFunctions.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_FAITH, YIELD_CULTURE, YIELD_SCIENCE;
extern PseudoYieldTypes PSEUDOYIELD_GPP_PROPHET;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x21d9db0
bool VictorySupportFunctions::MeetsCondition(uint conditionHash, const GameCore::Player::Instance & player, int threshold, const char * stringVal) {
    auto found = m_victoryConditionFunctions.find(conditionHash);
    if (found != m_victoryConditionFunctions.end())
        return m_victoryConditionFunctions[conditionHash](player, threshold, stringVal);
    return false;
}

// Linux XP2 RVA 0x21dba50
bool VictorySupportFunctions::IsOnIsland(const GameCore::Player::Instance & player, int threshold, const char *) {
    return player.GetGrandStrategicAI().IsOnIsland();
}

// Linux XP2 RVA 0x21dbca0
void VictorySupportFunctions::Uninitialize() {
    m_victoryConditionFunctions.clear();
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x21d9f10
void VictorySupportFunctions::Initialize() {
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Good Faith City"))] =
        // Linux XP2 RVA 0x21dc250
        [this](const GameCore::Player::Instance & player, int threshold, const char *) {
            return GoodYieldCity(player, threshold, GameCore::YIELD_FAITH);
        };
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Founded Religion"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::FoundedReligion);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Unconverted Cities"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::UnconvertedCities);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Good Culture City"))] =
        // Linux XP2 RVA 0x21dc350
        [this](const GameCore::Player::Instance & player, int threshold, const char *) {
            return GoodYieldCity(player, threshold, GameCore::YIELD_CULTURE);
        };
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Good Culture"))] =
        // Linux XP2 RVA 0x21dc450
        [this](const GameCore::Player::Instance & player, int threshold, const char *) {
            return GoodYieldEmpire(player, threshold, GameCore::YIELD_CULTURE);
        };
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Has Great Writer"))] =
        // Linux XP2 RVA 0x21dc550
        [this](const GameCore::Player::Instance & player, int threshold, const char *) {
            return HasGreatPerson(player, threshold,
                                  GameCore::Definitions::GetGreatPersonClassDefinitions().Find(
                                      GameCore::Utilities::MakeHash("GREAT_PERSON_CLASS_WRITER")));
        };
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Has Great Artist"))] =
        // Linux XP2 RVA 0x21dc680
        [this](const GameCore::Player::Instance & player, int threshold, const char *) {
            return HasGreatPerson(player, threshold,
                                  GameCore::Definitions::GetGreatPersonClassDefinitions().Find(
                                      GameCore::Utilities::MakeHash("GREAT_PERSON_CLASS_ARTIST")));
        };
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Has Great Musician"))] =
        // Linux XP2 RVA 0x21dc7b0
        [this](const GameCore::Player::Instance & player, int threshold, const char *) {
            return HasGreatPerson(player, threshold,
                                  GameCore::Definitions::GetGreatPersonClassDefinitions().Find(
                                      GameCore::Utilities::MakeHash("GREAT_PERSON_CLASS_MUSICIAN")));
        };
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Has Great Works"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::HasGreatWorks);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Tourists Taken"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::TouristsTaken);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Has Taken Capital"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::HasTakenCapital);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Has Opponents"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::HasOpponents);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Leads Military"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::AheadInMilitary);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Leads Score"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::AheadInScore);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Next Lower Score"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::LeadsNextPlaceInScore);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Good Tech City"))] =
        // Linux XP2 RVA 0x21dc8e0
        [this](const GameCore::Player::Instance & player, int threshold, const char *) {
            return GoodYieldCity(player, threshold, GameCore::YIELD_SCIENCE);
        };
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Is Ancient"))] =
        // Linux XP2 RVA 0x21dc9e0
        [this](const GameCore::Player::Instance & player, int threshold, const char *) {
            return IsInEra(player, threshold, GameCore::Utilities::MakeHash("ERA_ANCIENT"));
        };
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Is Classical"))] =
        // Linux XP2 RVA 0x21dcaf0
        [this](const GameCore::Player::Instance & player, int threshold, const char *) {
            return IsInEra(player, threshold, GameCore::Utilities::MakeHash("ERA_CLASSICAL"));
        };
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Is Medieval"))] =
        // Linux XP2 RVA 0x21dcc00
        [this](const GameCore::Player::Instance & player, int threshold, const char *) {
            return IsInEra(player, threshold, GameCore::Utilities::MakeHash("ERA_MEDIEVAL"));
        };
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Is Renaissance"))] =
        // Linux XP2 RVA 0x21dcd10
        [this](const GameCore::Player::Instance & player, int threshold, const char *) {
            return IsInEra(player, threshold, GameCore::Utilities::MakeHash("ERA_RENAISSANCE"));
        };
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Is Industrial"))] =
        // Linux XP2 RVA 0x21dce20
        [this](const GameCore::Player::Instance & player, int threshold, const char *) {
            return IsInEra(player, threshold, GameCore::Utilities::MakeHash("ERA_INDUSTRIAL"));
        };
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Is Modern"))] =
        // Linux XP2 RVA 0x21dcf30
        [this](const GameCore::Player::Instance & player, int threshold, const char *) {
            return IsInEra(player, threshold, GameCore::Utilities::MakeHash("ERA_MODERN"));
        };
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Is Atomic"))] =
        // Linux XP2 RVA 0x21dd040
        [this](const GameCore::Player::Instance & player, int threshold, const char *) {
            return IsInEra(player, threshold, GameCore::Utilities::MakeHash("ERA_ATOMIC"));
        };
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Is Information"))] =
        // Linux XP2 RVA 0x21dd150
        [this](const GameCore::Player::Instance & player, int threshold, const char *) {
            return IsInEra(player, threshold, GameCore::Utilities::MakeHash("ERA_INFORMATION"));
        };
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Has Science Wonders"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::HasScientificWonder);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Has Tech Lead"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::HasTechLead);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Finished Space Project"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::FinishedSpaceProject);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Lags Military"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::BehindInMilitary);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Has Diplomatic Victory Points"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::HasTakenCapital);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Leads Diplomatic Victory Points"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::HasTakenCapital);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Percentage Diplomatic Victory Points"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::HasTakenCapital);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Has Agenda"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::HasAgenda);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Has Settle Spot"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::CanSeeSettleSpot);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Fewer Cities"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::FewCities);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Cities Under Threat"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::FewCityUnderThreat);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Major Civ Wars"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::FewMajorWars);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Is In Dark Age"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::IsInDarkAge);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Call Lua Function"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::CallLuaFunction);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Is On Island"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::IsOnIsland);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Cannot Found Religion"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::CannotFoundReligion);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Handicap at or below"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::HandicapBelow);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Religion Destroyed"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::ReligionDestroyed);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Is Not Major"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::IsNotMajorCiv);
}

// Linux XP2 RVA 0x21db850
bool VictorySupportFunctions::FewCities(const GameCore::Player::Instance & player, int threshold, const char *) {
    return static_cast<int>(player.GetCities().GetCount()) <= threshold;
}

// Linux XP2 RVA 0x21dbb50
bool VictorySupportFunctions::HandicapBelow(const GameCore::Player::Instance & player, int threshold, const char *) {
    return static_cast<int>(player.GetHandicap()) <= threshold;
}

// Linux XP2 RVA 0x21dbc90
bool VictorySupportFunctions::IsNotMajorCiv(const GameCore::Player::Instance & player, int threshold, const char *) {
    return !player.IsMajor();
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x21daab0
bool VictorySupportFunctions::FoundedReligion(const GameCore::Player::Instance & player, int, const char *) {
    return player.GetReligion().HasCreatedReligion();
}

// Linux XP2 RVA 0x21db920
bool VictorySupportFunctions::FewMajorWars(const GameCore::Player::Instance & player, int threshold, const char *) {
    return player.GetDiplomacy().NumMajorCivWars() <= threshold;
}

// Linux XP2 RVA 0x21db940
bool VictorySupportFunctions::IsInDarkAge(const GameCore::Player::Instance & player, int, const char *) {
    return GameCore::Game::Eras::Get().HasDarkAge(player.GetID());
}

// Linux XP2 RVA 0x21db7f0
bool VictorySupportFunctions::CanSeeSettleSpot(const GameCore::Player::Instance & player, int threshold, const char *) {
    GameCore::PlotCoord bestSpot;
    return player.GetGrandStrategicAI().GetBestSettleLocation(bestSpot, GameCore::PlotCoord{}) >= threshold;
}

// Linux XP2 RVA 0x21dbf30
bool VictorySupportFunctions::IsInEra(const GameCore::Player::Instance & player, int, uint eraHash) {
    const auto * era = GameCore::Definitions::GetEraDefinitions().Find(eraHash);
    if (era && static_cast<int>(player.GetEra()) != -1) {
        const int currentChronology = GameCore::Definitions::GetEraDefinitions()
                                          .At(static_cast<uint32>(player.GetEra()))->GetChronologyIndex();
        const int requiredChronology = era->GetChronologyIndex();
        if (currentChronology >= requiredChronology) return true;
    }
    return false;
}

// Linux XP2 RVA 0x21dac90
bool VictorySupportFunctions::HasGreatWorks(const GameCore::Player::Instance & player, int threshold, const char *) {
    int numGreatWorks = 0;
    for (const auto & greatWork : GameCore::Game::Culture::Get().GetGreatWorks()) {
        if (greatWork.m_ePlayer == player.GetID()) ++numGreatWorks;
    }
    return numGreatWorks >= threshold;
}

// Linux XP2 RVA 0x21dad10
bool VictorySupportFunctions::TouristsTaken(const GameCore::Player::Instance & player, int threshold,
                                             const char *) {
    int touristsNeeded = 0;
    const auto & aliveMajors = GameCore::Player::Manager::GetInstance().GetAliveMajors();
    const auto aliveMajorsEnd = aliveMajors.end();
    auto aliveMajor = aliveMajors.begin();
    for (; aliveMajorsEnd != aliveMajor; ++aliveMajor) {
        if ((*aliveMajor)->GetID() != player.GetID()) {
            touristsNeeded = std::max(touristsNeeded, (*aliveMajor)->GetCulture().GetStaycationers());
        }
    }
    if (touristsNeeded <= 0) return false;
    const int touristsTo = player.GetCulture().GetTouristsTo();
    touristsNeeded = static_cast<int>(static_cast<float>(touristsNeeded * threshold) * 0.01f);
    if (touristsTo >= touristsNeeded) return true;
    return false;
}

// Linux XP2 RVA 0x21dadd0
bool VictorySupportFunctions::HasTakenCapital(const GameCore::Player::Instance & player, int threshold,
                                               const char *) {
    int numCapitalsTaken = 0;
    for (const auto & city : player.GetCities()) {
        if (city.IsOriginalCapital() && city.GetOriginalOwner() != player.GetID()) ++numCapitalsTaken;
    }
    return numCapitalsTaken >= threshold;
}

// Linux XP2 RVA 0x21daad0
bool VictorySupportFunctions::UnconvertedCities(const GameCore::Player::Instance & player, int threshold,
                                                 const char *) {
    int numNonreligiousCities = 0;
    const auto & knowledge = player.GetTargets().GetKnowledgeBase();
    for (const auto & cityKnowledge : knowledge.GetKnownCities()) {
        if (static_cast<int>(cityKnowledge.GetReligion()) <= 0) ++numNonreligiousCities;
    }
    return numNonreligiousCities >= threshold;
}

// Linux XP2 RVA 0x21db390
bool VictorySupportFunctions::HasScientificWonder(const GameCore::Player::Instance & player, int threshold,
                                                    const char *) {
    int numValidWonders = 0;
    for (auto* const& bldgDef : GameCore::Definitions::GetBuildingDefinitions()) {
        if (bldgDef->IsIsWonder()) {
            for (const auto& bldgYield : bldgDef->GetYieldChanges()) {
                if (bldgYield && bldgYield->GetYieldReference()->GetCollectionIndex() ==
                        static_cast<uint32>(GameCore::YIELD_SCIENCE)) {
                    for (const auto& city : player.GetCities()) {
                        if (city.GetBuildings().HasBuilding(
                                static_cast<GameCore::BuildingTypes>(bldgDef->GetCollectionIndex()))) {
                            ++numValidWonders;
                            break;
                        }
                    }
                    break;
                }
            }
        }
    }
    return numValidWonders >= threshold;
}

// Linux XP2 RVA 0x21db770
bool VictorySupportFunctions::HasAgenda(const GameCore::Player::Instance & player, int, const char * agendaName) {
    const auto * agendaDef = GameCore::Definitions::GetAgendaDefinitions().Find(agendaName);
    const GameCore::AgendaTypes agenda = agendaDef
        ? static_cast<GameCore::AgendaTypes>(agendaDef->GetCollectionIndex())
        : static_cast<GameCore::AgendaTypes>(-1);
    const auto & playerAgendas = player.GetAgendas();
    return std::find(playerAgendas.begin(), playerAgendas.end(), agenda) != playerAgendas.end();
}

// Linux XP2 RVA 0x21db5f0
bool VictorySupportFunctions::FinishedSpaceProject(const GameCore::Player::Instance & player, int threshold,
                                                    const char *) {
    int numCompleted = 0;
    const auto & playerStats = player.GetStats();
    for (const auto & project : GameCore::Definitions::GetProjectDefinitions()) {
        if (project->IsSpaceRace() &&
            playerStats.GetNumProjectsAdvanced(static_cast<GameCore::ProjectTypes>(project->GetCollectionIndex())) > 0)
            ++numCompleted;
    }
    return numCompleted >= threshold;
}

// Linux XP2 RVA 0x21db0b0
bool VictorySupportFunctions::LeadsNextPlaceInScore(const GameCore::Player::Instance & player, int threshold,
                                                     const char *) {
    const int numAliveMajors = GameCore::Player::Manager::GetInstance().GetAliveMajorsCount();
    const int score = player.GetScore();
    int ranking = numAliveMajors;
    const auto & aliveMajors = GameCore::Player::Manager::GetInstance().GetAliveMajors();
    int nextLowestScore = -1;
    for (const auto * aliveMajor : aliveMajors) {
        const int currentScore = aliveMajor->GetScore();
        if (currentScore < score) {
            --ranking;
            if (currentScore >= nextLowestScore || nextLowestScore < 0) nextLowestScore = currentScore;
        }
    }
    return nextLowestScore + threshold < score;
}

// Linux XP2 RVA 0x21dae90
bool VictorySupportFunctions::HasOpponents(const GameCore::Player::Instance & player, int threshold, const char *) {
    int numOpponents = 0;
    const auto & playerDiplomacy = player.GetDiplomacy();
    for (const GameCore::PlayerTypes & other : GameCore::Player::Manager::GetInstance().GetAliveMajorIDs()) {
        if (playerDiplomacy.HasDenounced(other) || playerDiplomacy.HasBeenDenouncedBy(other) ||
            playerDiplomacy.IsAtWarWith(other)) {
            ++numOpponents;
        }
    }
    return numOpponents >= threshold;
}

// Linux XP2 RVA 0x21db870
bool VictorySupportFunctions::FewCityUnderThreat(const GameCore::Player::Instance & player, int threshold,
                                                  const char *) {
    int numUnderThreat = 0;
    for (const auto & city : player.GetCities()) {
        if (city.GetCityBuildAI().IsUnderThreat()) {
            if (threshold <= numUnderThreat) return false;
            ++numUnderThreat;
        }
    }
    return true;
}

// Linux XP2 RVA 0x21daf30
bool VictorySupportFunctions::AheadInMilitary(const GameCore::Player::Instance & player, int threshold,
                                               const char *) {
    int numAliveMajors = GameCore::Player::Manager::GetInstance().GetAliveMajorsCount();
    int ranking = numAliveMajors;
    const int currentRanking = static_cast<int>(threshold * 0.01f * numAliveMajors + 0.5f);
    const int militaryScore = player.GetStats().GetMilitaryStrength(static_cast<GameCore::DomainTypes>(-1), true);
    for (const GameCore::Player::Instance * const & aliveMajor :
         GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
        if (aliveMajor->GetStats().GetMilitaryStrength(static_cast<GameCore::DomainTypes>(-1), true) > militaryScore &&
            --ranking <= currentRanking)
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x21db000
bool VictorySupportFunctions::AheadInScore(const GameCore::Player::Instance & player, int threshold, const char *) {
    int numAliveMajors = GameCore::Player::Manager::GetInstance().GetAliveMajorsCount();
    int ranking = numAliveMajors;
    const int currentRanking = static_cast<int>(threshold * 0.01f * numAliveMajors + 0.5f);
    const int score = player.GetScore();
    for (const auto * aliveMajor : GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
        if (aliveMajor->GetScore() > score && --ranking <= currentRanking) return true;
    }
    return false;
}

// Linux XP2 RVA 0x21db520
bool VictorySupportFunctions::HasTechLead(const GameCore::Player::Instance & player, int threshold,
                                           const char *) {
    int ranking = 0;
    const int currentRanking = static_cast<int>(threshold * 0.01f * GameCore::Player::Manager::GetInstance().GetAliveMajorsCount() + 0.5f);
    const int numTechs = player.GetStats().GetNumTechsResearched();
    for (const GameCore::Player::Instance * const & aliveMajor :
         GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
        if (aliveMajor->GetStats().GetNumTechsResearched() > numTechs) {
            if (ranking >= currentRanking) return false;
            ++ranking;
        }
    }
    return true;
}

// Linux XP2 RVA 0x21db680
bool VictorySupportFunctions::BehindInMilitary(const GameCore::Player::Instance & player, int threshold,
                                                const char *) {
    const int militaryScore = player.GetStats().GetMilitaryStrength(static_cast<GameCore::DomainTypes>(-1), true);
    int ranking = 1;
    const float rankingFraction = threshold * -0.01f + 1.0f;
    const int currentRanking = static_cast<int>(rankingFraction * GameCore::Player::Manager::GetInstance().GetAliveMajorsCount() + 0.5f);
    for (const GameCore::Player::Instance * const & aliveMajor :
         GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
        if (aliveMajor->GetStats().GetMilitaryStrength(static_cast<GameCore::DomainTypes>(-1), true) > militaryScore &&
            ++ranking >= currentRanking)
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x21dba70
bool VictorySupportFunctions::CannotFoundReligion(const GameCore::Player::Instance & player, int,
                                                   const char *) {
    if (player.GetReligion().HasCreatedReligion()) return false;
    const auto & greatPersonClasses = GameCore::Definitions::GetGreatPersonClassDefinitions();
    auto gpClass = greatPersonClasses.begin();
    const auto gpClassEnd = greatPersonClasses.end();
    for (; gpClass != gpClassEnd; ++gpClass) {
        if ((*gpClass)->GetPseudoYieldReference() &&
            (*gpClass)->GetPseudoYieldReference()->GetCollectionIndex() ==
                static_cast<uint32>(GameCore::PSEUDOYIELD_GPP_PROPHET)) {
            const auto & timeline = GameCore::Game::GreatPeople::Get();
            const GameCore::GreatPersonClassTypes prophetClass =
                static_cast<GameCore::GreatPersonClassTypes>((*gpClass)->GetCollectionIndex());
            return !timeline.IsClassAvailable(prophetClass) && timeline.CountPeopleReceivedByPlayer(prophetClass, player.GetID()) == 0;
        }
    }
    return true;
}

// Linux XP2 RVA 0x21dbb70
bool VictorySupportFunctions::ReligionDestroyed(const GameCore::Player::Instance & player, int,
                                                  const char *) {
    if (player.GetReligion().HasCreatedReligion()) {
        const GameCore::ReligionTypes foundedReligion = player.GetReligion().GetReligionTypeCreated();
        if (foundedReligion == GameCore::ReligionTypes::NO_RELIGION) return false;
        for (GameCore::Player::Instance * const & alivePlayer : GameCore::Player::Manager::GetInstance().GetAlive()) {
            for (const auto & city : alivePlayer->GetCities()) {
                if (city.GetReligion().GetMajorityReligion() == foundedReligion) return false;
            }
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x21dbcb0
bool VictorySupportFunctions::GoodYieldCity(const GameCore::Player::Instance & player, int threshold,
                                             GameCore::YieldTypes yield) {
    for (const auto & city : player.GetCities().GetList()) {
        if (city.GetCityBuildAI().YieldAdvantage(yield, false) >= GameCore::FixedPoint{threshold}) return true;
    }
    return false;
}

// Linux XP2 RVA 0x21dbd90
bool VictorySupportFunctions::GoodYieldEmpire(const GameCore::Player::Instance & player, int threshold,
                                               GameCore::YieldTypes yield) {
    const auto playerYield = player.GetStats().GetYield(yield, true);
    const auto & playerDiplomacy = player.GetDiplomacy();
    int ranking = 0;
    int numMajorsMet = 0;
    const auto & aliveMajors = GameCore::Player::Manager::GetInstance().GetAliveMajors();
    auto major = aliveMajors.begin();
    const auto majorEnd = aliveMajors.end();
    for (; major != majorEnd; ++major) {
        if ((*major)->GetID() == player.GetID()) {
            ++ranking;
            ++numMajorsMet;
        } else if (playerDiplomacy.HasMet((*major)->GetID())) {
            ++numMajorsMet;
            if ((*major)->GetStats().GetYield(yield, true) <= playerYield) ++ranking;
        }
    }
    const int neededRanking = numMajorsMet * threshold / 100;
    return ranking >= neededRanking;
}

// Linux XP2 RVA 0x21db970
bool VictorySupportFunctions::CallLuaFunction(const GameCore::Player::Instance& player, int threshold, const char* functionName) {
#ifndef C6_HEADLESS
    if (functionName) {
        GameCore::Lua::Args::Handle args;
        GameCore::Interfaces::IScriptSystem1* scriptSystem = GameCore::Context::Globals::GetScriptSystem();
        args->Push(static_cast<int>(player.GetID()));
        args->Push(threshold);
        bool result = false;
        if (GameCore::Lua::Utility::CallHook(scriptSystem, functionName, args.get(), result)) return result;
    }
#endif
    return false;
}

} // namespace GameCore::AI

namespace GameCore::AI {
VictorySupportFunctions::VictorySupportFunctions() = default;
}
