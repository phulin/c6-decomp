#include "FAutoVariableCopy.inl"
#include "Types/Vector.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/IndexList.inl"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/CityManager.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/Economic.hpp"
#include "GameCore/AI/FlavorManager.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Homeland.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Planning/Manager.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/Tactical.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definition/Continent.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Player/Congress.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "Serialization/Array.inl"
#include "Serialization/Enum.inl"
#include "Serialization/FieldStreams.inl"
#include "Serialization/Functions.hpp"
#include "au/Serialization/GameCore/Player/Instance.cpp.h"

namespace Serialization {

static const int CurrentVersion_Player_Instance = 47;

// Linux XP2 RVA 0x2b4ee00
OStream& operator<<(OStream& stream, const GameCore::Player::Instance& value) {
    stream << CurrentVersion_Player_Instance;
    stream << value.m_id;
    stream << value.m_kStartingValues.GetLocation();
    stream << value.m_iScore;
    stream << value.m_iModifiedPillageDistrict;
    stream << value.m_iModifiedPillageImprovement;
    stream << value.m_iUnitModifiedDistrictPercent;
    stream << value.m_iUnitModifiedProjectPercent;
    stream << value.m_iUnitModifiedWonderPercent;
    stream << value.m_iModifiedScoringScenario1;
    stream << value.m_iModifiedScoringScenario2;
    stream << value.m_iModifiedScoringScenario3;
    stream << value.m_iModifiedLevyTokens;
    stream << value.m_iGoldenAgeAddTradeRoute;
    stream << value.m_iFoundForeignContinentCityAddTradeRoute;
    stream << value.m_iIgnoreStrategicResourceLevied;
    stream << value.m_iHealingFromDispersal;
    stream << value.m_eEndTurnBlockingType;
    stream << value.m_bIsAlive;
    stream << value.m_bWasEverAlive;
    stream << value.m_bIsTurnActive;
    stream << value.m_bDynamicTurnsSimultaneousMode;
    stream << value.m_bCircumnavigatedWorld;
    stream << value.m_bMilitaryCombatAdjacency;
    stream << value.m_eHandicap;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_eMoveCapitalDistrict.get()),
                     GameCore::Definitions::GetDistrictDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_eMoveCapitalProject.get()),
                     GameCore::Definitions::GetProjectDefinitions());
    stream << value.m_iModifiedTiles;
    stream << value.GetFormations();
    stream << value.GetGoodyHut();
    stream << GameCore::Player::Bonuses::Get(value);
    stream << GameCore::Player::Congress::Get(value);
    stream << value.GetCities();
    stream << value.GetDiplomacy();
    stream << value.GetDistricts();
    stream << value.GetNameManager();
    stream << value.GetCulture();
    stream << value.GetEspionage();
    stream << value.GetReligion();
    stream << value.GetResources();
    stream << value.GetStats();
    stream << value.GetTechs();
    stream << value.GetTreasury();
    stream << value.GetUnits();
    stream << value.GetEras();
    stream << value.GetTrade();
    stream << value.GetGreatPeoplePoints();
    stream << value.GetInfluence();
    stream << value.GetQuests();
    stream << value.GetWMDs();
    stream << value.GetImprovements();
    stream << GameCore::Player::Governors::Get(value);
    stream << value.GetCulturalIdentity();
    stream << value.GetHeroes();

    if (value.m_bWasEverAlive.get()) {
        WriteIndexHashArray(stream, &value.m_abUnitsEncountered.get().front(),
                            GameCore::Definitions::GetUnitDefinitions());
        WriteIndexHashArray(stream, &value.m_abRevealedFeatures.get().front(),
                            GameCore::Definitions::GetFeatureDefinitions());
        WriteIndexHashArray(stream, &value.m_abRevealedContinents.get().front(),
                            GameCore::Definitions::GetContinentDefinitions());
        stream << *value.m_pkAiControlManager;
        stream << *value.m_pkInfluenceMap;
        stream << *value.m_pkUnitPlanningManager;
        stream << *value.m_pkCityAIManager;
        stream << *value.m_pkCultureAi;
        stream << *value.m_pkDiplomaticAi;
        stream << *value.m_pkEconomicAI;
        stream << GameCore::AI::Governors::Get(value);
        stream << *value.m_pkGrandStrategicAI;
        stream << *value.m_pkHomelandAI;
        stream << *value.m_pkMilitaryAI;
        stream << *value.m_pkResearchAI;
        stream << *value.m_pkTacticalAI;
        stream << *value.m_pkTargetingAI;
        stream << *value.m_pkBehaviorMonitor;

        stream << value.m_aPlayerAgendas.get().size();
        for (const auto& agenda : value.m_aPlayerAgendas.get()) {
            if (agenda == static_cast<GameCore::AgendaTypes>(-1)) {
                stream << static_cast<unsigned int>(-1);
            } else {
                WriteIndexToHash(stream, static_cast<unsigned int>(agenda),
                                 GameCore::Definitions::GetAgendaDefinitions());
            }
        }
        stream << value.m_aAgendaVisibilities;
        stream << value.m_aFoundForeignContinentCityAddUnitClass;
        stream << value.m_aDistrictAddNavalUnit;
        stream << value.m_aAllowedImprovements;
        stream << value.m_viSpecialAllowedProjects;
        stream << value.m_aChopBehaviors;
        stream << value.m_aPillageAdditionals;
        stream << value.m_aCO2GenerationReductions;
    }

    value.m_kProperties.get().Serialize(
        stream, Data::VariantSerializationOptions::SaveKeyNamesIndividually);
    stream << value.m_goodyHutReplacements;
    stream << value.m_aRandomEventsAvoided;
    stream << value.m_aTerrainWorkImpassable;
    stream << value.m_aRandomEventNoUnitDamage;
    stream << value.m_aRandomEventModifiedDamageOpposingPlayer;
    return stream;
}

// Linux XP2 RVA 0x2b4f490
IStream& operator>>(IStream& stream, GameCore::Player::Instance& value) {
    value.m_pkInfluenceMap->Initialize(&value);

    int iVersion;
    stream >> iVersion;
    stream >> value.m_id;
    stream >> value.m_kStartingValues.m_kLocation;
    stream >> value.m_iScore;
    ReadVersioned(stream, value.m_iModifiedPillageDistrict.edit(), iVersion, 7, 0);
    ReadVersioned(stream, value.m_iModifiedPillageImprovement.edit(), iVersion, 7, 0);
    if (iVersion <= 43) {
        value.m_iModifiedPillageDistrict.edit() =
            value.m_iModifiedPillageDistrict.edit() * 100 - 100;
        value.m_iModifiedPillageImprovement.edit() =
            value.m_iModifiedPillageImprovement.edit() * 100 - 100;
    }
    ReadVersioned(stream, value.m_iUnitModifiedDistrictPercent.edit(), iVersion, 8, 0);
    ReadVersioned(stream, value.m_iUnitModifiedProjectPercent.edit(), iVersion, 17, 0);
    ReadVersioned(stream, value.m_iUnitModifiedWonderPercent.edit(), iVersion, 8, 0);
    ReadVersioned(stream, value.m_iModifiedScoringScenario1.edit(), iVersion, 12, 0);
    ReadVersioned(stream, value.m_iModifiedScoringScenario2.edit(), iVersion, 12, 0);
    ReadVersioned(stream, value.m_iModifiedScoringScenario3.edit(), iVersion, 12, 0);
    ReadVersioned(stream, value.m_iModifiedLevyTokens.edit(), iVersion, 25, 0);
    if (iVersion >= 26 && iVersion <= 34) {
        int iPlayerFavor;
        stream >> iPlayerFavor;
    }
    ReadVersioned(stream, value.m_iGoldenAgeAddTradeRoute.edit(), iVersion, 27, 0);
    ReadVersioned(stream, value.m_iFoundForeignContinentCityAddTradeRoute.edit(), iVersion, 39, 0);
    if (iVersion == 34) {
        int iExtraFavorPerTurn;
        stream >> iExtraFavorPerTurn;
    }
    if (iVersion >= 28 && iVersion <= 34) {
        int iSuzerainFavorMultiplier;
        stream >> iSuzerainFavorMultiplier;
    }
    ReadVersioned(stream, value.m_iIgnoreStrategicResourceLevied.edit(), iVersion, 30, 0);
    ReadVersioned(stream, value.m_iHealingFromDispersal.edit(), iVersion, 45, 0);
    if (iVersion >= 32 && iVersion <= 34) {
        int iFavorTarget;
        int iFavorMember;
        stream >> iFavorTarget;
        stream >> iFavorMember;
    }
    if (iVersion >= 33 && iVersion <= 34) {
        int iFavorCost;
        stream >> iFavorCost;
    }
    stream >> value.m_eEndTurnBlockingType;
    stream >> value.m_bIsAlive;
    stream >> value.m_bWasEverAlive;
    stream >> value.m_bIsTurnActive;
    stream >> value.m_bDynamicTurnsSimultaneousMode;
    ReadVersioned(stream, value.m_bCircumnavigatedWorld.edit(), iVersion, 21, false);
    if (iVersion <= 19) {
        bool bFoundNewContinent;
        stream >> bFoundNewContinent;
    }
    stream >> value.m_bMilitaryCombatAdjacency;
    ReadVersioned(stream, value.m_eHandicap, iVersion, 4, GameCore::HandicapTypes(-1));
    value.m_eMoveCapitalDistrict = static_cast<GameCore::DistrictTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetDistrictDefinitions(),
                                 iVersion, 24, -1));
    value.m_eMoveCapitalProject = static_cast<GameCore::ProjectTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetProjectDefinitions(),
                                 iVersion, 31, -1));
    stream >> value.m_iModifiedTiles;

    GameCore::Player::Manager::GetInstance().InitializeLists();
    stream >> value.EditFormations();
    stream >> value.EditGoodyHut();
    ReadVersioned(stream, GameCore::Player::Bonuses::Edit(value), iVersion, 3,
                  GameCore::Player::Bonuses{});
    if (iVersion >= 36) stream >> GameCore::Player::Congress::Edit(value);
    stream >> value.EditCities();
    stream >> value.EditDiplomacy();
    stream >> value.EditDistricts();
    stream >> value.EditNameManager();
    stream >> value.EditCulture();
    ReadVersioned(stream, value.EditEspionage(), iVersion, 6,
                  GameCore::Player::Espionage{});
    stream >> value.EditReligion();
    stream >> value.EditResources();
    stream >> value.EditStats();
    stream >> value.EditTechs();
    stream >> value.EditTreasury();
    stream >> value.EditUnits();
    stream >> value.EditEras();
    stream >> value.EditTrade();
    stream >> value.EditGreatPeoplePoints();
    stream >> value.EditInfluence();
    stream >> value.EditQuests();
    if (iVersion > 4) stream >> value.EditWMDs();
    if (iVersion >= 14) stream >> value.EditImprovements();
    if (iVersion >= 15) stream >> GameCore::Player::Governors::Edit(value);
    if (iVersion >= 19) stream >> value.EditCulturalIdentity();
    if (iVersion >= 47) stream >> value.EditHeroes();

    if (value.m_bWasEverAlive.get()) {
        ReadIndexHashArray(stream, &value.m_abUnitsEncountered.edit().front(),
                           GameCore::Definitions::GetUnitDefinitions());
        if (iVersion >= 13) {
            ReadIndexHashArray(stream, &value.m_abRevealedFeatures.edit().front(),
                               GameCore::Definitions::GetFeatureDefinitions());
        }
        if (iVersion >= 20) {
            ReadIndexHashArray(stream, &value.m_abRevealedContinents.edit().front(),
                               GameCore::Definitions::GetContinentDefinitions());
        }
        stream >> *value.m_pkAiControlManager;
        if (iVersion >= 10) {
            stream >> *value.m_pkInfluenceMap;
        } else {
            value.m_pkInfluenceMap->UpdateInfluenceMap();
        }
        stream >> *value.m_pkUnitPlanningManager;
        if (iVersion <= 17) {
            GameCore::AI::FlavorManager dummyFlavorManager;
            stream >> dummyFlavorManager;
        }
        if (iVersion <= 1) value.m_pkCityAIManager->Initialize(&value);
        stream >> *value.m_pkCityAIManager;
        stream >> *value.m_pkCultureAi;
        stream >> *value.m_pkDiplomaticAi;
        stream >> *value.m_pkEconomicAI;
        if (iVersion >= 16) stream >> GameCore::AI::Governors::Edit(value);
        stream >> *value.m_pkGrandStrategicAI;
        stream >> *value.m_pkHomelandAI;
        stream >> *value.m_pkMilitaryAI;
        stream >> *value.m_pkResearchAI;
        stream >> *value.m_pkTacticalAI;
        stream >> *value.m_pkTargetingAI;
        stream >> *value.m_pkBehaviorMonitor;

        if (iVersion >= 9) {
            int agendaSize;
            stream >> agendaSize;
            value.m_aPlayerAgendas.edit().resize(
                agendaSize, static_cast<GameCore::AgendaTypes>(-1));
            for (int i = 0; i < agendaSize; ++i) {
                int agenda;
                stream >> agenda;
                if (agenda != -1) {
                    value.m_aPlayerAgendas.edit()[i] = static_cast<GameCore::AgendaTypes>(
                        HashToIndex(static_cast<unsigned int>(agenda),
                                    GameCore::Definitions::GetAgendaDefinitions()));
                    value.InitializeAgenda(value.m_aPlayerAgendas.edit()[i]);
                }
            }
        }
        ReadVersioned(stream, value.m_aAgendaVisibilities, iVersion, 22,
                      value.m_aAgendaVisibilities);
        ReadVersioned(stream, value.m_aFoundForeignContinentCityAddUnitClass, iVersion, 40,
                      value.m_aFoundForeignContinentCityAddUnitClass);
        ReadVersioned(stream, value.m_aDistrictAddNavalUnit, iVersion, 40,
                      value.m_aDistrictAddNavalUnit);
        if (iVersion >= 11) stream >> value.m_aAllowedImprovements;
        value.m_viSpecialAllowedProjects.edit().Reset(0);
        ReadVersioned(stream, value.m_viSpecialAllowedProjects.edit(), iVersion, 37,
                      value.m_viSpecialAllowedProjects.get());
        value.m_aChopBehaviors.edit().clear();
        ReadVersioned(stream, value.m_aChopBehaviors.edit(), iVersion, 41,
                      value.m_aChopBehaviors.get());
        value.m_aPillageAdditionals.edit().clear();
        ReadVersioned(stream, value.m_aPillageAdditionals.edit(), iVersion, 42,
                      value.m_aPillageAdditionals.get());
        value.m_aCO2GenerationReductions.edit().clear();
        value.m_aCO2GenerationReductions.edit().resize(4, 0);
        ReadVersioned(stream, value.m_aCO2GenerationReductions, iVersion, 43,
                      value.m_aCO2GenerationReductions);
    }

    value.m_kProperties.edit().Unserialize(stream, nullptr);
    value.m_goodyHutReplacements.edit().Initialize(GameCore::ImprovementTypes(-1));
    ReadVersioned(stream, value.m_goodyHutReplacements, iVersion, 46,
                  value.m_goodyHutReplacements);
    if (iVersion <= 45) {
        Types::Vector<GameCore::ImprovementTypes,
                      Types::LinearAlloc::Default<1, 0> > oldGoodyHutModifier;
        stream >> oldGoodyHutModifier;
        for (const auto& modify : oldGoodyHutModifier) {
            value.m_goodyHutReplacements.edit()[static_cast<int>(modify)] =
                GameCore::Types::GetIndex(static_cast<GameCore::ImprovementTypes>(
                    GameCore::Utilities::MakeHash("IMPROVEMENT_GOODY_HUT")));
        }
    }
    if (iVersion >= 23) stream >> value.m_aRandomEventsAvoided;
    ReadVersioned(stream, value.m_aTerrainWorkImpassable, iVersion, 29,
                  value.m_aTerrainWorkImpassable);
    ReadVersioned(stream, value.m_aRandomEventNoUnitDamage, iVersion, 38,
                  value.m_aRandomEventNoUnitDamage);
    ReadVersioned(stream, value.m_aRandomEventModifiedDamageOpposingPlayer, iVersion, 38,
                  value.m_aRandomEventModifiedDamageOpposingPlayer);
    value.InitializeListeners();
    return stream;
}

} // namespace Serialization
