#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Congress/Resolution.hpp"
#include "GameCore/Context/Achievements.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Policy_XP1.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Resolution.hpp"
#include "GameCore/Definition/ResolutionEffect.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
#include "GameCore/Emergency/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Diplomacy/Deal/Item/ActionTypes.hpp"
#include "GameCore/Game/CapabilityTypes/Types.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Trade/Route.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "RecycledIDContainer.inl"
#include "Types/Vector.inl"
#include <cstring>

namespace Platform {
int strcmp(const char*, const char*);
}

namespace GameCore {
extern YieldTypes YIELD_GOLD;
}

// Achievements for diplomacy, government, research, trade and governors.
namespace GameCore::Context {

// Linux XP2 RVA 0x28f0dc0
void Achievements::OnPlayerDefeated(PlayerTypes player, DefeatTypes) {
    if (!CanUnlockAchievements() || !m_bCometStrike) return;
    auto survivor = PlayerTypes::NO_PLAYER;
    for (const auto& configuration : Globals::GetConfiguration()->GetPlayers()) {
        if (configuration.GetID() == player || !configuration.IsAlive() || !configuration.IsMajor()) continue;
        if (survivor != PlayerTypes::NO_PLAYER) return;
        survivor = configuration.GetID();
    }
    if (survivor != PlayerTypes::NO_PLAYER) UnlockAchievement(survivor, "STK1_ACHIEVEMENT_06");
}

// Linux XP2 RVA 0x28f1940
void Achievements::OnTradingPostChanged(const City::Instance&, PlayerTypes ePlayer, bool) {
    if (!CanUnlockAchievements()) return;
    const auto& player = Globals::GetPlayer(ePlayer);
    int posts = 0;
    for (const auto id : Globals::GetPlayerManager().GetAliveMajorIDs()) {
        if (id == ePlayer) continue;
        const auto civilizationType = Globals::GetPlayer(id).GetCivilizationType();
        const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
        if (civilization && (Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_BRAZIL") == 0 ||
                             Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_INDIA") == 0 ||
                             Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_JAPAN") == 0)) {
            posts += player.GetTrade().HasTradingPostInOpponentCity(id, false);
        }
    }
    if (posts == 3) UnlockAchievement(ePlayer, "STK6_ACHIEVEMENT_02");
}

// Linux XP2 RVA 0x28f8680
void Achievements::OnCivicBoostTriggered(Player::Instance* pkPlayer, CivicTypes) {
    if (!CanUnlockAchievements()) return;
    const auto player = static_cast<int>(pkPlayer->GetID());
    const int turn = Globals::GetGame()->GetCurrentGameTurn();
    if (m_aiTurnLastCivicBoost[player] < turn) {
        m_aiNumCivicBoostsThisTurn[player] = 1;
        m_aiTurnLastCivicBoost[player] = turn;
    } else {
        ++m_aiNumCivicBoostsThisTurn[player];
    }
    if (m_aiNumCivicBoostsThisTurn[player] >= 5) {
        UnlockAchievement(static_cast<PlayerTypes>(player), "NEW_ACHIEVEMENT_4_6");
    }
}

// Linux XP2 RVA 0x28f8740
void Achievements::OnTechBoostTriggered(Player::Instance* pkPlayer, TechTypes eTech) {
    if (!CanUnlockAchievements()) return;
    const auto player = static_cast<int>(pkPlayer->GetID());
    const int turn = Globals::GetGame()->GetCurrentGameTurn();
    if (m_aiTurnLastTechBoost[player] < turn) {
        m_aiNumTechBoostsThisTurn[player] = 1;
        m_aiTurnLastTechBoost[player] = turn;
    } else {
        ++m_aiNumTechBoostsThisTurn[player];
    }
    if (m_aiNumTechBoostsThisTurn[player] >= 5) {
        UnlockAchievement(static_cast<PlayerTypes>(player), "NEW_ACHIEVEMENT_4_5");
    }
    if (pkPlayer->GetID() != Globals::GetLocalPlayer()) return;
    const auto civilizationType = pkPlayer->GetCivilizationType();
    const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
    if (civilization && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_BABYLON_STK") == 0) {
        const auto* technology = Definitions::GetTechnologyDefinitions().Find(static_cast<uint>(eTech));
        if (!technology) return;
        const auto* technologyEra = technology->GetEraReference();
        if (!technologyEra) return;
        const auto* playerEra = Definitions::GetEraDefinitions().Find(static_cast<uint>(pkPlayer->GetEra()));
        if (playerEra && playerEra->GetChronologyIndex() > technologyEra->GetChronologyIndex()) {
            if (m_iPlayerTechBoostsPastCurrentEra++ >= 4) UnlockAchievement(pkPlayer->GetID(), "STK4_ACHIEVEMENT_02");
        }
    }
}

// Linux XP2 RVA 0x28f8900
void Achievements::OnInquisitionLaunched(PlayerTypes ePlayer, ReligionTypes) {
    if (!CanUnlockAchievements()) return;
    const auto civilizationType = Globals::GetPlayer(ePlayer).GetCivilizationType();
    const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
    if (civilization && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_SPAIN") == 0) {
        UnlockAchievement(ePlayer, "NEW_ACHIEVEMENT_3_21");
    }
}

// Linux XP2 RVA 0x28f8970
void Achievements::OnSpyGreatWorkHeist(PlayerTypes ePlayer, City::Instance*, bool bDetected) {
    if (!CanUnlockAchievements()) return;
    if (!bDetected) UnlockAchievement(ePlayer, "NEW_ACHIEVEMENT_4_10");
}

// Linux XP2 RVA 0x28f89b0
void Achievements::OnSpyNeutralizeGovernor(PlayerTypes ePlayer, City::Instance*, bool) {
    if (!CanUnlockAchievements()) return;
    if (IsRegularGame()) UnlockAchievement(ePlayer, "RAF_ACHIEVEMENT_26");
}

// Linux XP2 RVA 0x28f9130
void Achievements::OnPlayerGaveInfluenceToken(Player::Instance* pPlayer, Player::Instance* pPlayerMinor, int) {
    if (!CanUnlockAchievements()) return;
    if (pPlayerMinor->GetInfluence().GetSuzerain() == pPlayer->GetID()) {
        UnlockAchievement(pPlayer->GetID(), "NEW_ACHIEVEMENT_4_23");
    }
}

// Linux XP2 RVA 0x28f9190
void Achievements::OnGovernmentEnacted(Player::Instance* pPlayer, GovernmentTypes) {
    if (!CanUnlockAchievements()) return;
    UnlockAchievement(pPlayer->GetID(), "NEW_ACHIEVEMENT_4_20");
    const auto civilizationType = Globals::GetPlayer(pPlayer->GetID()).GetCivilizationType();
    const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
    if (civilization && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_GREECE") == 0 &&
        pPlayer->GetCulture().GetNumPolicySlots() >= 12) {
        UnlockAchievement(pPlayer->GetID(), "NEW_ACHIEVEMENT_3_13");
    }
}

// Linux XP2 RVA 0x28fa470
void Achievements::OnDiplomaticVisibilityChanged(const Player::Instance* pkViewingPlayer, const Player::Instance*) {
    if (!CanUnlockAchievements()) return;
    int secret = 0;
    for (const auto id : Globals::GetPlayerManager().GetWasEverAliveMajorIDs()) {
        if (id != pkViewingPlayer->GetID() && pkViewingPlayer->GetDiplomacy().GetVisibilityOn(id) > DiplomaticVisibilityTypes::VISIBILITY_SECRET) ++secret;
    }
    if (secret >= 5) UnlockAchievement(pkViewingPlayer->GetID(), "NEW_ACHIEVEMENT_4_21");
}

// Linux XP2 RVA 0x28faed0
void Achievements::OnImportResource(const Player::Instance& kPlayer, ResourceTypes, int iAmount) {
    if (!CanUnlockAchievements() || iAmount <= 0) return;
    for (Player::Instance* const& minor : Globals::GetGame()->GetPlayerManager().GetAliveMinors()) {
        if (minor->GetInfluence().GetSuzerain() != kPlayer.GetID()) continue;
        const auto civilizationType = Globals::GetPlayer(minor->GetID()).GetCivilizationType();
        const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
        if (civilization && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_HATTUSA") == 0) {
            UnlockAchievement(kPlayer.GetID(), "NEW_ACHIEVEMENT_3_0");
        }
    }
}

// Linux XP2 RVA 0x28fb6a0
void Achievements::OnTradeRouteStarted(const Player::CityID& pOrigin, const Player::CityID& pDestination) {
    if (!CanUnlockAchievements()) return;
    const auto configuration = m_Context->GetConfiguration().GetPlayerConfiguration(
        static_cast<uint>(pOrigin.GetOwner()));
    const auto* leader = Definitions::GetLeaderDefinitions().Find(static_cast<uint>(configuration.GetLeaderTypeID()));
    if (Platform::strcmp("LEADER_MANSA_MUSA", leader->GetLeaderType()) == 0) {
        const char* name = City::CManager::GetCity(pDestination)->GetName();
        if (name && Platform::strcmp("LOC_CITY_NAME_MECCA", name) == 0) {
            const auto* route = Trade::Manager::Get().GetRoute(pOrigin, pDestination);
            if (route->GetOriginYieldAmount(YIELD_GOLD).AsInt() >= 30) {
                UnlockAchievement(pOrigin.GetOwner(), "VSV_ACHIEVEMENT_26");
            }
        }
    }
}

// Linux XP2 RVA 0x28fb8c0
void Achievements::OnTechnologyResearched(Player::Instance* pPlayer, TechTypes) {
    static const char* future_techs[] = {
        "TECH_SEASTEADS",          "TECH_ADVANCED_AI",     "TECH_ADVANCED_POWER_CELLS", "TECH_CYBERNETICS",
        "TECH_SMART_MATERIALS",    "TECH_PREDICTIVE_SYSTEMS", "TECH_OFFWORLD_MISSION",
    };
    if (!CanUnlockAchievements()) return;
    if (Globals::GetPlayerManager().GetWasEverAliveMajorIDs().size() < 8) return;
    int researched = 0;
    for (int i = 0; i < 7; ++i) {
        const auto* technology = Definitions::GetTechnologyDefinitions().Find(Utilities::MakeHash(future_techs[i]));
        if (technology && pPlayer->GetTechs().HasTech(static_cast<TechTypes>(technology->GetCollectionIndex()))) {
            if (++researched == 7) UnlockAchievement(pPlayer->GetID(), "VSV_ACHIEVEMENT_33");
        }
    }
}

// Linux XP2 RVA 0x28fb9a0
void Achievements::OnProjectAdvancedInCity(City::Instance* pCity, ProjectTypes eProj) {
    if (!CanUnlockAchievements()) return;
    const auto* project = Definitions::GetProjectDefinitions().At(static_cast<uint>(eProj));
    if (project && Platform::strcmp("PROJECT_CARBON_RECAPTURE", project->GetTypeName()) == 0) {
        if (pCity->GetOwner() == PlayerTypes::NO_PLAYER) return;
        ++m_aiCarbonRecaptures[static_cast<int>(pCity->GetOwner())];
        if (m_aiCarbonRecaptures[static_cast<int>(pCity->GetOwner())] >= 10) {
            UnlockAchievement(pCity->GetOwner(), "VSV_ACHIEVEMENT_32");
        }
    }
}

// Linux XP2 RVA 0x28fc510
void Achievements::OnWarDeclared(const Player::Instance* player1, const Player::Instance* player2, WarTypes eWarType) {
    if (!CanUnlockAchievements()) return;
    if (eWarType == WarTypes::FORMAL_WAR) {
        UnlockAchievement(player1->GetID(), "NEW_ACHIEVEMENT_4_18");
        const auto civilizationType = player1->GetCivilizationType();
        const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
        if (civilization && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_EGYPT") == 0) {
            const int turn = Globals::GetGame()->GetCurrentGameTurn();
            m_aiTurnFormalWar[static_cast<int>(player2->GetID())] = turn;
        }
    } else if (eWarType == WarTypes::SURPRISE_WAR) {
        const auto civilizationType = player1->GetCivilizationType();
        const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
        if (civilization && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_PERSIA") == 0) {
            const int turn = Globals::GetGame()->GetCurrentGameTurn();
            m_aiTurnSurpriseWar[static_cast<int>(player2->GetID())] = turn;
        }
    }
}

// Linux XP2 RVA 0x28fe0c0
void Achievements::OnPlayerLevyMilitary(PlayerTypes eSuzerain, PlayerTypes eCityState) {
    if (!CanUnlockAchievements()) return;
    const auto civilizationType = Globals::GetPlayer(eCityState).GetCivilizationType();
    const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
    if (civilization && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_NAN_MADOL") == 0) {
        UnlockAchievement(eSuzerain, "NEW_ACHIEVEMENT_3_2");
    }
}

// Linux XP2 RVA 0x29002d0
void Achievements::OnPolicyEnacted(Player::Instance* pPlayer, PolicyTypes ePolicy) {
    const auto& policies = Definitions::GetPolicyDefinitions();
    const auto& agePolicies = Definitions::GetPolicy_XP1Definitions();
    const auto* policy = policies.At(static_cast<uint>(ePolicy));
    const auto agePolicyType = policy->GetPolicyTypeHash();
    const auto* agePolicy = agePolicies.Find(agePolicyType);
    if (IsRegularGame() && CanUnlockAchievements() && agePolicy && agePolicy->IsRequiresDarkAge()) {
        UnlockAchievement(pPlayer->GetID(), "RAF_ACHIEVEMENT_30");
    }
    if (CanUnlockAchievements() &&
        Game::Capabilities::Manager::Get().HasCapability(
            static_cast<uint32_t>(GameCore::Game::CapabilityTypes::Types::CAPABILITY_DRAMATICAGES)) &&
        agePolicy) {
        const auto& culture = pPlayer->GetCulture();
        for (int slot = 0; slot < culture.GetNumPolicySlots(); ++slot) {
            const auto otherType = culture.GetSlotPolicy(slot);
            const auto* other = policies.Find(static_cast<uint>(otherType));
            if (!other) continue;
            const auto otherAgePolicyType = other->GetPolicyTypeHash();
            const auto* otherAgePolicy = agePolicies.Find(otherAgePolicyType);
            if (!otherAgePolicy) continue;
            if ((agePolicy->IsRequiresGoldenAge() && otherAgePolicy->IsRequiresDarkAge()) ||
                (agePolicy->IsRequiresDarkAge() && otherAgePolicy->IsRequiresGoldenAge())) {
                UnlockAchievement(pPlayer->GetID(), "STK3_ACHIEVEMENT_07");
                return;
            }
        }
    }
}

// Linux XP2 RVA 0x2900480
void Achievements::OnEmergencyStarted(PlayerTypes ePlayer, EmergencyTypes eEmergency, int iInt) {
    if (ePlayer == PlayerTypes::NO_PLAYER) return;
    const auto* definition = Definitions::GetEmergencyAllianceDefinitions().Find(static_cast<uint>(eEmergency));
    if (!IsRegularGame() || !CanUnlockAchievements() || !Globals::GetGame()) return;
    const auto* emergency = Emergency::Manager::Get().GetEmergency(ePlayer, eEmergency, iInt);
    if (!emergency) return;
    if (!emergency->IsGoalCompleted()) {
        for (const auto* member = emergency->GetMemberPlayers(); member != emergency->GetMemberPlayersEnd(); ++member) {
            if (!member) continue;
            const auto player = *member;
            if (definition && Platform::strcmp(definition->GetName(), "LOC_EMERGENCY_NAME_BACKSTAB") == 0) {
                UnlockAchievement(player, "RAF_ACHIEVEMENT_23");
            }
            ++m_aiEmergencies[static_cast<int>(player)];
            if (m_aiEmergencies[static_cast<int>(player)] >= 3) UnlockAchievement(player, "RAF_ACHIEVEMENT_22");
        }
    }
    ++m_aiEmergencies[static_cast<int>(ePlayer)];
    if (m_aiEmergencies[static_cast<int>(ePlayer)] >= 3) UnlockAchievement(ePlayer, "RAF_ACHIEVEMENT_22");
}

// Linux XP2 RVA 0x2900620
void Achievements::OnEmergencyEnded(PlayerTypes eTarget, EmergencyTypes eEmergency, int) {
    if (!CanUnlockAchievements()) return;
    const auto* emergency = Emergency::Manager::Get().GetEmergency(eTarget, eEmergency);
    const auto& configuration = m_Context->GetConfiguration();
    const auto* members = emergency->GetMemberPlayers();
    const auto count = emergency->GetNumMembers();
    for (uint i = 0; i < count; ++i) {
        const auto& member = configuration.GetPlayerConfiguration(static_cast<uint>(members[i]));
        const auto* leader = Definitions::GetLeaderDefinitions().Find(static_cast<uint>(member.GetLeaderTypeID()));
        if (member.GetID() == Globals::GetLocalPlayer() &&
            Platform::strcmp(leader->GetLeaderType(), "LEADER_LAURIER") == 0 && emergency->IsGoalCompleted()) {
            UnlockAchievement(member.GetID(), "VSV_ACHIEVEMENT_22");
            return;
        }
    }
}

// Linux XP2 RVA 0x2900740
void Achievements::OnGovernorPromoted(const Governor::Instance* pGovernor, GovernorPromotionTypes) {
    bool fullyPromoted = true;
    for (const auto& promotion : Definitions::GetGovernorPromotionDefinitions()) {
        for (const auto& governor : promotion->GetGovernorCollection()) {
            const auto type = static_cast<GovernorTypes>(governor->GetCollectionIndex());
            if (pGovernor->GetType() == type &&
                !pGovernor->HasPromotion(static_cast<GovernorPromotionTypes>(promotion->GetCollectionIndex()))) {
                fullyPromoted = false;
                break;
            }
        }
    }
    if (IsRegularGame() && CanUnlockAchievements() && fullyPromoted) {
        UnlockAchievement(pGovernor->GetOwner(), "RAF_ACHIEVEMENT_20");
    }
    if (CanUnlockAchievements() && pGovernor->GetNumTitles() == 4) {
        const auto* definition = Definitions::GetGovernorDefinitions().Find(static_cast<uint>(pGovernor->GetType()));
        if (!definition) return;
        if (Platform::strcmp(definition->GetGovernorType(), "GOVERNOR_OWLS_OF_MINERVA") == 0) {
            UnlockAchievement(pGovernor->GetOwner(), "STK2_ACHIEVEMENT_03");
        } else if (Platform::strcmp(definition->GetGovernorType(), "GOVERNOR_HERMETIC_ORDER") == 0) {
            UnlockAchievement(pGovernor->GetOwner(), "STK2_ACHIEVEMENT_04");
        } else if (Platform::strcmp(definition->GetGovernorType(), "GOVERNOR_VOIDSINGERS") == 0) {
            UnlockAchievement(pGovernor->GetOwner(), "STK2_ACHIEVEMENT_05");
        } else if (Platform::strcmp(definition->GetGovernorType(), "GOVERNOR_SANGUINE_PACT") == 0) {
            UnlockAchievement(pGovernor->GetOwner(), "STK2_ACHIEVEMENT_06");
        }
    }
}

// Linux XP2 RVA 0x2900970
void Achievements::OnPlayerGoldenAgeChanged(PlayerTypes ePlayer, bool bStarted) {
    if (!IsRegularGame() || !CanUnlockAchievements() || !bStarted) return;
    Globals::GetGame();
    const auto& eras = Game::Eras::Get();
    if (eras.HasHeroicGoldenAge(ePlayer)) UnlockAchievement(ePlayer, "RAF_ACHIEVEMENT_35");
    const auto* era = Definitions::GetEraDefinitions().Find(static_cast<uint>(eras.GetCurrentEra()));
    if (era->GetChronologyIndex() == m_aiGoldenAgeEra[static_cast<int>(ePlayer)] + 1) {
        ++m_aiGoldenAges[static_cast<int>(ePlayer)];
        if (m_aiGoldenAges[static_cast<int>(ePlayer)] == 3) UnlockAchievement(ePlayer, "RAF_ACHIEVEMENT_36");
    } else {
        m_aiGoldenAges[static_cast<int>(ePlayer)] = 1;
    }
    m_aiGoldenAgeEra[static_cast<int>(ePlayer)] = era->GetChronologyIndex();
    if (Game::Capabilities::Manager::Get().HasCapability(
            static_cast<uint32_t>(GameCore::Game::CapabilityTypes::Types::CAPABILITY_DRAMATICAGES))) {
        const auto& gameEras = Game::Eras::Get();
        const int score = gameEras.GetPlayerCurrentScore(ePlayer);
        const int threshold = gameEras.GetPlayerGoldenAgeThreshold(ePlayer);
        if (score - threshold >= 20) UnlockAchievement(ePlayer, "STK3_ACHIEVEMENT_06");
    }
}

// Linux XP2 RVA 0x2900b00
void Achievements::OnPlayerDarkAgeChanged(PlayerTypes ePlayer, bool) {
    if (Game::Capabilities::Manager::Get().HasCapability(
            static_cast<uint32_t>(GameCore::Game::CapabilityTypes::Types::CAPABILITY_DRAMATICAGES)) &&
        Globals::GetLocalPlayer() == ePlayer) {
        m_iPlayerCitiesLostInDarkAge = 0;
    }
}

// Linux XP2 RVA 0x2900b40
void Achievements::OnCityReligionChanged(PlayerTypes, Player::Instance& pPlayer2, ReligionTypes eMajority) {
    if (!IsRegularGame() || !CanUnlockAchievements() || eMajority == ReligionTypes::NO_RELIGION) return;
    if (pPlayer2.GetLevel() != CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE) return;
    for (Player::Instance* const& major : Player::Manager::GetInstance().GetAliveMajors()) {
        if (major->GetReligion().GetReligionTypeCreated() != eMajority) continue;
        const auto& configuration = m_Context->GetConfiguration().GetPlayerConfiguration(
            static_cast<uint>(major->GetID()));
        const auto* leader = Definitions::GetLeaderDefinitions().Find(static_cast<uint>(configuration.GetLeaderTypeID()));
        if (!leader || Platform::strcmp(leader->GetLeaderType(), "LEADER_TAMAR") != 0) continue;
        bool everyCityState = true;
        for (Player::Instance* const& minor : Globals::GetGame()->GetPlayerManager().GetAliveMinors()) {
            if (minor->GetReligion().GetReligionInMajorityOfCities() != eMajority) everyCityState = false;
        }
        if (everyCityState) UnlockAchievement(major->GetID(), "RAF_ACHIEVEMENT_19");
    }
}

// Linux XP2 RVA 0x2900ce0
void Achievements::OnAllianceLeveled(Player::Instance& pPlayer1, Player::Instance& pPlayer2, int iLevel) {
    if (!IsRegularGame() || !CanUnlockAchievements()) return;
    if (Globals::GetParameters()->ALLIANCE_LEVEL_COUNT() != iLevel) return;
    const auto& configuration = m_Context->GetConfiguration();
    const auto& first = configuration.GetPlayerConfiguration(static_cast<uint>(pPlayer1.GetID()));
    const auto* firstLeader = Definitions::GetLeaderDefinitions().Find(static_cast<uint>(first.GetLeaderTypeID()));
    if (firstLeader && Platform::strcmp(firstLeader->GetLeaderType(), "LEADER_GILGAMESH") == 0) {
        UnlockAchievement(pPlayer2.GetID(), "RAF_ACHIEVEMENT_25");
    }
    const auto& second = configuration.GetPlayerConfiguration(static_cast<uint>(pPlayer2.GetID()));
    const auto* secondLeader = Definitions::GetLeaderDefinitions().Find(static_cast<uint>(second.GetLeaderTypeID()));
    if (secondLeader && Platform::strcmp(secondLeader->GetLeaderType(), "LEADER_GILGAMESH") == 0) {
        UnlockAchievement(pPlayer1.GetID(), "RAF_ACHIEVEMENT_25");
    }
}

// Linux XP2 RVA 0x2900e20
void Achievements::OnAllianceDeclared(const Player::Instance* pPlayer1, const Player::Instance* pPlayer2, AllianceTypes) {
    if (!IsRegularGame() || !CanUnlockAchievements()) return;
    m_Context->GetConfiguration();
    const auto alliances = Definitions::GetAllianceDefinitions().GetCount();
    if (pPlayer1->GetDiplomacy().GetNumAlliances() == alliances) {
        const auto& configuration = m_Context->GetConfiguration().GetPlayerConfiguration(
            static_cast<uint>(pPlayer1->GetID()));
        const auto* leader = Definitions::GetLeaderDefinitions().Find(static_cast<uint>(configuration.GetLeaderTypeID()));
        if (leader && Platform::strcmp(leader->GetLeaderType(), "LEADER_POUNDMAKER") == 0) {
            UnlockAchievement(pPlayer1->GetID(), "RAF_ACHIEVEMENT_15");
        }
    }
    if (pPlayer2->GetDiplomacy().GetNumAlliances() == alliances) {
        const auto& configuration = m_Context->GetConfiguration().GetPlayerConfiguration(
            static_cast<uint>(pPlayer2->GetID()));
        const auto* leader = Definitions::GetLeaderDefinitions().Find(static_cast<uint>(configuration.GetLeaderTypeID()));
        if (leader && Platform::strcmp(leader->GetLeaderType(), "LEADER_POUNDMAKER") == 0) {
            UnlockAchievement(pPlayer2->GetID(), "RAF_ACHIEVEMENT_15");
        }
    }
}

// Linux XP2 RVA 0x2900fa0
void Achievements::OnGovernorEstablished(const Governor::Instance* pGovernor, const City::Instance* pCity) {
    if (!IsRegularGame() || !CanUnlockAchievements()) return;
    if (!pGovernor || !pCity) return;
    const auto& player = Globals::GetPlayer(pGovernor->GetOwner());
    const auto governors = Definitions::GetGovernorDefinitions().GetCount();
    if (Player::Governors::Get(player).GetNumGovernors() != governors) return;
    Globals::GetGame();
    const auto& eras = Game::Eras::Get();
    const auto* current = Definitions::GetEraDefinitions().Find(static_cast<uint>(eras.GetCurrentEra()));
    if (!current) return;
    const auto industrialHash = Utilities::MakeHash("ERA_INDUSTRIAL");
    const auto* industrial = Definitions::GetEraDefinitions().Find(industrialHash);
    if (industrial && industrial->GetChronologyIndex() > current->GetChronologyIndex()) {
        UnlockAchievement(pGovernor->GetOwner(), "RAF_ACHIEVEMENT_21");
    }
}

// Linux XP2 RVA 0x29010b0
void Achievements::OnMomementRecorded(int, MomentTypes eMoment, PlayerTypes ePlayer) {
    if (!IsRegularGame() || !CanUnlockAchievements()) return;
    if (eMoment != MomentTypes::MOMENT_WORLD_CIRCUMNAVIGATED_FIRST_IN_WORLD) return;
    Globals::GetGame();
    const auto& greatPeople = Game::GreatPeople::Get();
    const auto magellanHash = Utilities::MakeHash("GREAT_PERSON_INDIVIDUAL_FERDINAND_MAGELLAN");
    const auto* magellan = Definitions::GetGreatPersonIndividualDefinitions().Find(magellanHash);
    if (!magellan) return;
    const auto individual = static_cast<GreatPersonIndividualTypes>(magellan->GetCollectionIndex());
    if (greatPeople.GetPersonBeenRecruitedBy(individual) != PlayerTypes::NO_PLAYER &&
        greatPeople.GetPersonBeenRecruitedBy(individual) != ePlayer) {
        UnlockAchievement(ePlayer, "RAF_ACHIEVEMENT_32");
    }
}

// Linux XP2 RVA 0x2901160
void Achievements::OnDealEnacted(PlayerTypes a, PlayerTypes b, const Diplomacy::Deal::Instance& deal) {
    if (!IsRegularGame() || !CanUnlockAchievements()) return;
    if (!deal.FindItemByType(a, b, Diplomacy::Deal::Item::Types::AGREEMENTS,
                             static_cast<uint>(Diplomacy::Deal::Item::ActionTypes::MAKE_PEACE))) {
        return;
    }
    const auto& resources = Definitions::GetResourceDefinitions();
    for (const auto& item : deal.GetItems()) {
        if (item->GetType() != static_cast<uint>(Diplomacy::Deal::Item::Types::RESOURCES)) continue;
        const uint resource = item->GetValueType();
        const auto olivesHash = Utilities::MakeHash("RESOURCE_OLIVES");
        const auto* olives = resources.Find(olivesHash);
        if (olives && resource == static_cast<uint>(olives->GetCollectionIndex())) {
            UnlockAchievement(a, "RAF_ACHIEVEMENT_28");
            UnlockAchievement(b, "RAF_ACHIEVEMENT_28");
        }
    }
}

// Linux XP2 RVA 0x2901290
void Achievements::OnCommemorationBegun(CommemorationTypes, PlayerTypes ePlayer) {
    if (!IsRegularGame() || !CanUnlockAchievements() || ePlayer == PlayerTypes::NO_PLAYER) return;
    Globals::GetGame();
    if (Game::Eras::Get().HasHeroicGoldenAge(ePlayer)) UnlockAchievement(ePlayer, "RAF_ACHIEVEMENT_35");
}

// Linux XP2 RVA 0x29012f0
void Achievements::OnCityLoyaltyChanged(PlayerTypes ePlayer, const City::Instance* pCity) {
    if (!IsRegularGame() || !CanUnlockAchievements() || pCity->GetOwner() == PlayerTypes::NO_PLAYER) return;
    const auto& player = Globals::GetPlayer(ePlayer);
    const auto civilizationType = player.GetCivilizationType();
    const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
    if (civilization && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_ENGLAND") == 0) {
        const auto* governor = Player::Governors::Get(player).GetAssignedGovernor(pCity);
        if (governor && governor->IsEstablished()) {
            const auto merchantHash = Utilities::MakeHash("GOVERNOR_THE_MERCHANT");
            const auto* merchant = Definitions::GetGovernorDefinitions().Find(merchantHash);
            if (merchant && static_cast<GovernorTypes>(merchant->GetCollectionIndex()) == governor->GetType()) {
                UnlockAchievement(ePlayer, "RAF_ACHIEVEMENT_34");
            }
        }
    }
    const auto owner = pCity->GetOwner();
    const auto transferPlayer = pCity->GetCulturalIdentity().GetTransferPlayer();
    const auto& configuration = m_Context->GetConfiguration();
    const auto& ownerConfiguration = configuration.GetPlayerConfiguration(static_cast<uint>(owner));
    const auto* ownerLeader = Definitions::GetLeaderDefinitions().Find(static_cast<uint>(ownerConfiguration.GetLeaderTypeID()));
    Globals::GetPlayer(transferPlayer);
    if (!ownerLeader) return;
    const auto& transferConfiguration = configuration.GetPlayerConfiguration(static_cast<uint>(transferPlayer));
    const auto* transferLeader = Definitions::GetLeaderDefinitions().Find(static_cast<uint>(transferConfiguration.GetLeaderTypeID()));
    if (Platform::strcmp(ownerLeader->GetLeaderType(), "LEADER_ELEANOR_ENGLAND") == 0) {
        if (transferLeader && Platform::strcmp(transferLeader->GetLeaderType(), "LEADER_ELEANOR_FRANCE") == 0) {
            UnlockAchievement(transferPlayer, "VSV_ACHIEVEMENT_30");
        }
    } else if (Platform::strcmp(ownerLeader->GetLeaderType(), "LEADER_ELEANOR_FRANCE") == 0) {
        if (transferLeader && Platform::strcmp(transferLeader->GetLeaderType(), "LEADER_ELEANOR_ENGLAND") == 0) {
            UnlockAchievement(transferPlayer, "VSV_ACHIEVEMENT_30");
        }
    }
}

// Linux XP2 RVA 0x2901530
void Achievements::OnDisloyalCityKept(PlayerTypes ePlayer, const City::Instance* pCity) {
    if (!IsRegularGame() || !CanUnlockAchievements() || pCity->GetOwner() == PlayerTypes::NO_PLAYER) return;
    if (Game::DiplomaticRelations::Get().IsAllied(ePlayer, pCity->GetOriginalOwner())) {
        UnlockAchievement(ePlayer, "RAF_ACHIEVEMENT_31");
    }
}

// Linux XP2 RVA 0x2901900
void Achievements::OnWorldCongressResolutionApply(Congress::Manager&, const Congress::Resolution& res,
                                                   PlayerTypes eController) {
    if (!CanUnlockAchievements()) return;
    if (Platform::strcmp(res.GetResolutionTypeString(), "PlayerType") != 0) return;
    const auto* definition = Definitions::GetResolutionDefinitions().At(static_cast<uint>(res.GetResolutionType()));
    for (const auto& effect : definition->GetEffects()) {
        if (res.GetSelectedOption() == effect->GetWhichEffect() &&
            Platform::strcmp(effect->GetModifierId(), "APPLY_DECREASED_DIPLO_VP_TO_PLAYER") == 0) {
            UnlockAchievement(eController, "VSV_ACHIEVEMENT_21");
        }
    }
}

} // namespace GameCore::Context
