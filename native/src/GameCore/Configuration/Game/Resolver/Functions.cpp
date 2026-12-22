#include "Data/TypedVariantManager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Game/Resolver/Functions.hpp"
#include "GameCore/Configuration/Game/Resolver/CityStateTypeArray.hpp"
#include "GameCore/Configuration/Map/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Random.hpp"
#include "GameCore/Utilities/Functions.hpp"

#include <vector>

namespace GameCore::Configuration::Game::Resolver {

static void AddCityStates(GameCore::Configuration::Game::Instance&, unsigned int);
static void GetShuffledAvailableCityStates(GameCore::Configuration::Game::Instance&, std::vector<unsigned int>&);
static void GetPossibleCityStates(GameCore::Configuration::Game::Instance&, CityStateTypeArray&);

} // namespace GameCore::Configuration::Game::Resolver

namespace GameCore::Utilities {
template<class T>
void ShuffleArray(T*, int, GameCore::Random&);
} // namespace GameCore::Utilities

namespace GameCore::Configuration::Game::Resolver {

// Linux XP2 RVA 0x28e6f60
bool NO_BARBARIANS(GameCore::Configuration::Game::Instance& kConfig) {
    const GameCore::CivilizationTypes idBarbarianCivID =
        static_cast<GameCore::CivilizationTypes>(GameCore::Utilities::MakeHash("CIVILIZATION_BARBARIAN"));
    const Data::TypedVariantManager* manager = kConfig.GetGameValues().GetManager();
    const Data::TypedVariant& noBarbarians =
        kConfig.GetGameValues().GetVariant(manager->CreateKey("GAME_NO_BARBARIANS"));
    bool bFound = false;
    for (const GameCore::Configuration::Player::Instance* pkPlayerConfig : kConfig.GetParticipants()) {
        if (pkPlayerConfig->GetCivilizationTypeID() == idBarbarianCivID) {
            bFound = true;
            break;
        }
    }
    if (!bFound) {
        const GameCore::Definition::CivilizationCollection& kCivCollection =
            GameCore::Definitions::GetCivilizationDefinitions();
        const GameCore::Definition::Civilization* pkBarbarianCiv =
            kCivCollection.Find(static_cast<unsigned int>(idBarbarianCivID));
        if (pkBarbarianCiv) {
            for (auto itr = kConfig.EditPlayers().rbegin(); itr != kConfig.EditPlayers().rend(); ++itr) {
                GameCore::Configuration::Player::Instance& kPlayerConfig = *itr;
                if (kPlayerConfig.IsInUse()) continue;
                kPlayerConfig.SetSlotStatus(GameCore::SlotStatus::SS_COMPUTER);
                kPlayerConfig.SetCivilizationTypeName("CIVILIZATION_BARBARIAN");
                kPlayerConfig.SetHidden(true);
                kPlayerConfig.SetCivilizationDescription(pkBarbarianCiv->GetDescription());
                kPlayerConfig.SetCivilizationShortDescription(pkBarbarianCiv->GetName());
                kPlayerConfig.SetCivilizationLevelTypeName(pkBarbarianCiv->GetStartingCivilizationLevelType());
                kPlayerConfig.SetCivilizationAdjective(pkBarbarianCiv->GetAdjective());
                const char* pszAgenda = nullptr;
                if (noBarbarians) pszAgenda = "NO_BARBARIAN_TRIBES";
                kPlayerConfig.SetAgendaTypeName(pszAgenda);
                break;
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x28e7180
bool CITY_STATE_COUNT(GameCore::Configuration::Game::Instance& kConfig) {
    if (kConfig.IsWorldBuilderEditor()) return true;

    const Data::TypedVariant* pkCityStateCount = kConfig.GetGameValues().FindVariant(
        GameCore::Utilities::MakeHash("CITY_STATE_COUNT"));
    int iCityStateCount;
    if (pkCityStateCount) {
        iCityStateCount = static_cast<int>(*pkCityStateCount);
    } else {
        iCityStateCount = 0;
        if (!kConfig.GetMapConfiguration().IsWorldBuilder()) {
            iCityStateCount = (kConfig.GetParticipatingPlayerCount(false) - kConfig.GetHiddenPlayerCount()) * 150 / 100;
        }
    }

    bool bFound = false;
    for (auto itr = kConfig.EditPlayers().begin(); itr != kConfig.EditPlayers().end(); ++itr) {
        GameCore::Configuration::Player::Instance& kPlayerConfig = *itr;
        if (!kPlayerConfig.IsInUse()) continue;
        if (kPlayerConfig.GetCivilizationLevelTypeID() == GameCore::CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE) {
            --iCityStateCount;
            bFound = true;
        }
    }
    if (iCityStateCount > 0 && !bFound) AddCityStates(kConfig, static_cast<unsigned int>(iCityStateCount));
    return true;
}

// Linux XP2 RVA 0x28e7460
bool RandomCityStates(GameCore::Configuration::Game::Instance& kConfig) {
    std::vector<unsigned int> kCityStates;
    GetShuffledAvailableCityStates(kConfig, kCityStates);
    GameCore::Interfaces::ILogFile1* log = GameCore::Context::Globals::GetLogFile();
    if (log) log->Message("Resolving Random City States for Game.");

    auto itr = kConfig.EditPlayers().begin();
    if (itr != kConfig.EditPlayers().end()) {
        unsigned int uiIndex = 0;
        do {
            GameCore::Configuration::Player::Instance& kPlayerConfig = *itr;
            if (!kPlayerConfig.IsInUse()) continue;
            if (kPlayerConfig.GetCivilizationLevelTypeID() != GameCore::CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE) continue;
            if (kPlayerConfig.GetCivilizationTypeID() != GameCore::CivilizationTypes::CIVILIZATION_RANDOM &&
                kPlayerConfig.GetCivilizationTypeID() != GameCore::CivilizationTypes::NO_CIVILIZATION) continue;

            if (uiIndex >= static_cast<unsigned int>(kCityStates.size())) {
                kPlayerConfig.SetSlotStatus(GameCore::SlotStatus::SS_CLOSED);
            } else {
                const GameCore::Definition::Civilization* pCiv =
                    GameCore::Definitions::GetCivilizationDefinitions().At(kCityStates[uiIndex]);
                kPlayerConfig.SetSlotStatus(GameCore::SlotStatus::SS_COMPUTER);
                kPlayerConfig.SetLeaderTypeName(nullptr);
                kPlayerConfig.SetCivilizationTypeName(nullptr);
                kPlayerConfig.SetCivilizationTypeName(pCiv->GetTypeName());
                kPlayerConfig.SetHidden(true);
                kPlayerConfig.SetCivilizationDescription(pCiv->GetDescription());
                kPlayerConfig.SetCivilizationShortDescription(pCiv->GetName());
                kPlayerConfig.SetCivilizationDefaults();
                ++uiIndex;
                if (log) {
                    log->Message("Player %i: Civilization - %s (%i)", kPlayerConfig.GetID(),
                                 kPlayerConfig.GetCivilizationTypeName(false), kPlayerConfig.GetCivilizationTypeID());
                }
            }
        } while (++itr, itr != kConfig.EditPlayers().end());
    }
    return true;
}

// Linux XP2 RVA 0x28e7840
bool FREE_CITIES(GameCore::Configuration::Game::Instance& kConfig) {
    const GameCore::CivilizationTypes idFreeCitiesId =
        static_cast<GameCore::CivilizationTypes>(GameCore::Utilities::MakeHash("CIVILIZATION_FREE_CITIES"));
    const Data::TypedVariantManager* manager = kConfig.GetGameValues().GetManager();
    const Data::TypedVariant& noFreeCities =
        kConfig.GetGameValues().GetVariant(manager->CreateKey("GAME_NO_FREE_CITIES"));
    bool bFound = false;
    for (const GameCore::Configuration::Player::Instance* pkPlayerConfig : kConfig.GetParticipants()) {
        if (pkPlayerConfig->GetCivilizationTypeID() == idFreeCitiesId) {
            bFound = true;
            break;
        }
    }
    if (!bFound) {
        const GameCore::Definition::CivilizationCollection& kCivCollection =
            GameCore::Definitions::GetCivilizationDefinitions();
        const GameCore::Definition::Civilization* pkFreeCitiesCiv =
            kCivCollection.Find(static_cast<unsigned int>(idFreeCitiesId));
        if (pkFreeCitiesCiv) {
            for (auto itr = kConfig.EditPlayers().rbegin(); itr != kConfig.EditPlayers().rend(); ++itr) {
                GameCore::Configuration::Player::Instance& kPlayerConfig = *itr;
                if (kPlayerConfig.IsInUse()) continue;
                kPlayerConfig.SetSlotStatus(GameCore::SlotStatus::SS_COMPUTER);
                kPlayerConfig.SetCivilizationTypeName("CIVILIZATION_FREE_CITIES");
                kPlayerConfig.SetHidden(true);
                kPlayerConfig.SetCivilizationDescription(pkFreeCitiesCiv->GetDescription());
                kPlayerConfig.SetCivilizationShortDescription(pkFreeCitiesCiv->GetName());
                kPlayerConfig.SetCivilizationLevelTypeName(pkFreeCitiesCiv->GetStartingCivilizationLevelType());
                kPlayerConfig.SetLeaderTypeName("LEADER_FREE_CITIES");
                const char* pszAgenda = nullptr;
                if (noFreeCities) pszAgenda = "NO_FREE_CITIES";
                kPlayerConfig.SetAgendaTypeName(pszAgenda);
                break;
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x28e72b0
static void AddCityStates(GameCore::Configuration::Game::Instance& kConfig, unsigned int iNumCityStates) {
    GameCore::Interfaces::ILogFile1* log = GameCore::Context::Globals::GetLogFile();
    if (log) log->Message("Adding %i City-States to the game.", iNumCityStates);

    CityStateTypeArray citystates;
    GetShuffledAvailableCityStates(kConfig, citystates);
    const unsigned int iCount = static_cast<unsigned int>(citystates.size());
    const GameCore::Definition::CivilizationCollection& kCivs = GameCore::Definitions::GetCivilizationDefinitions();
    for (unsigned int iI = 0; iI < iCount; ++iI) {
        const GameCore::Definition::Civilization* pCiv = kCivs.At(citystates[iI]);
        if (!pCiv) continue;
        for (auto itr = kConfig.EditPlayers().begin(); itr != kConfig.EditPlayers().end(); ++itr) {
            GameCore::Configuration::Player::Instance& kPlayerConfig = *itr;
            if (kPlayerConfig.IsInUse()) continue;
            kPlayerConfig.SetSlotStatus(iI < iNumCityStates ? GameCore::SlotStatus::SS_COMPUTER
                                                            : GameCore::SlotStatus::SS_CANDIDATE_COMPUTER);
            kPlayerConfig.SetTeam(static_cast<GameCore::TeamTypes>(-1));
            kPlayerConfig.SetLeaderTypeName(nullptr);
            kPlayerConfig.SetCivilizationTypeName(nullptr);
            kPlayerConfig.SetCivilizationTypeName(pCiv->GetTypeName());
            kPlayerConfig.SetHidden(true);
            kPlayerConfig.SetCivilizationDescription(pCiv->GetDescription());
            kPlayerConfig.SetCivilizationShortDescription(pCiv->GetName());
            kPlayerConfig.SetCivilizationDefaults();
            break;
        }
    }
}

// Linux XP2 RVA 0x28e7690
static void GetShuffledAvailableCityStates(GameCore::Configuration::Game::Instance& kConfig,
                                           std::vector<unsigned int>& out) {
    const GameCore::Definition::CivilizationCollection& kCivs = GameCore::Definitions::GetCivilizationDefinitions();
    CityStateTypeArray kCityStates;
    GetPossibleCityStates(kConfig, kCityStates);
    out.clear();
    out.reserve(kCityStates.size());
    for (unsigned int& civ : kCityStates) {
        bool bExists = false;
        GameCore::Configuration::Game::PlayerInstanceList& kPlayers = kConfig.EditPlayers();
        for (auto itr = kPlayers.begin(); itr != kPlayers.end(); ++itr) {
            GameCore::Configuration::Player::Instance& kPlayerConfig = *itr;
            if (!kPlayerConfig.IsInUse()) continue;
            if (kPlayerConfig.GetCivilizationLevelTypeID() !=
                GameCore::CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE) continue;
            if (static_cast<unsigned int>(kPlayerConfig.GetCivilizationTypeID()) ==
                kCivs.At(civ)->GetCivilizationTypeHash()) {
                bExists = true;
                break;
            }
        }
        if (!bExists) out.push_back(kCivs.At(civ)->GetCollectionIndex());
    }

    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Utilities::ShuffleArray<unsigned int>(out.data(), static_cast<int>(out.size()),
            GameCore::Context::Globals::GetGame()->GetSyncRandom());
    }
}

} // namespace GameCore::Configuration::Game::Resolver
