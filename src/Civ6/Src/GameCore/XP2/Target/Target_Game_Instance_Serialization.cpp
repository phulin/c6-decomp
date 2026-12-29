#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Reconstruction/inc/GameCore/Configuration/Game/Resolver/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Summary.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Cities.h"
#include "Reconstruction/inc/GameCore/Rules/Cities/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Players/Functions.hpp"
#include "Reconstruction/inc/GameCore/YieldMonitor/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Yield_Monitor.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/Instance.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_Instance = 22;

// Linux XP2 RVA 0x2d7a7c0
OStream& operator<<(OStream& saveTo, const GameCore::Game::Instance& readFrom) {
    saveTo << CurrentVersion_Game_Instance;
    GameCore::Rules::Manager::Get().Write(saveTo);
    GameCore::Game::Processor::Write(saveTo);
    saveTo << readFrom.m_iCurrentTurn;
    saveTo << readFrom.m_iMaxTurns;
    const GameCore::PlayerTypes ePlayer = readFrom.GetLocalPlayer();
    saveTo << ePlayer;
    saveTo << readFrom.m_kKeyedParameters;
    saveTo << readFrom.GetMap();
    saveTo << GameCore::Game::Religion::Get();
    saveTo << readFrom.GetPlayerManager();
    saveTo << readFrom.GetGlobalAi();
    saveTo << GameCore::Barbarian::Manager::Get();
    saveTo << GameCore::FreeCities::Manager::Get();
    saveTo << readFrom.GetSyncRandom();
    saveTo << GameCore::Trade::Manager::Get();
    saveTo << GameCore::Game::GreatPeople::Get();
    saveTo << GameCore::Quests::Manager::Get();
    saveTo << GameCore::Emergency::Manager::Get();
    saveTo << GameCore::Game::Climate::Manager::Get();
    saveTo << GameCore::Game::RandomEvents::Get();
    saveTo << GameCore::Game::NationalParks::Get();
    saveTo << GameCore::Game::Stats::Get();
    saveTo << GameCore::Game::History::Manager::Get();
    saveTo << GameCore::Game::Eras::Get();
    saveTo << GameCore::Game::Archaeology::Get();
    saveTo << GameCore::ObjectPairing::Manager::Get();
    saveTo << GameCore::Game::DiplomaticRelations::Get();
    saveTo << GameCore::Game::Gossip::Manager::Get();
    saveTo << GameCore::Game::NameManager::Get();
    saveTo << GameCore::Congress::Manager::Get();
    saveTo << GameCore::Game::Fallout::Manager::Get();
    saveTo << GameCore::Game::SecretSocietyManager::Get();
    saveTo << GameCore::Game::HeroesManager::Get();
    saveTo << GameCore::Game::Economic::Manager::Get();
    saveTo << GameCore::Game::Culture::Get();
    saveTo << GameCore::Game::Techs::Get();
    readFrom.m_kProperties.get().Serialize(saveTo, Data::VariantSerializationOptions::SaveKeyNamesIndividually);
    saveTo << readFrom.m_gamePaused;
    saveTo << *readFrom.m_GameEffects;
    GameCore::Diplomacy::Deal::Manager::Write(saveTo);
    GameCore::Reporting::Notification::Manager::Edit().Write(saveTo);
    saveTo << readFrom.GetGameSummary();
    saveTo << readFrom.GetVictoryManager();
    return saveTo;
}

// Linux XP2 RVA 0x2d7aaa0
IStream& operator>>(IStream& loadFrom, GameCore::Game::Instance& writeTo) {
    int iVersion;
    writeTo.Reset();
    loadFrom >> iVersion;
    if (iVersion >= 14)
        GameCore::Rules::Manager::Get().Read(loadFrom);
    GameCore::Game::Processor::Read(loadFrom);
    loadFrom >> writeTo.m_iCurrentTurn;
    loadFrom >> writeTo.m_iMaxTurns;
    GameCore::PlayerTypes ePlayer;
    loadFrom >> ePlayer;
    writeTo.GetPlayerManager().InitializeLocalPlayer(ePlayer);
    loadFrom >> writeTo.m_kKeyedParameters;
    loadFrom >> writeTo.EditMap();
    if (iVersion >= 9)
        loadFrom >> GameCore::Game::Religion::Edit();
    loadFrom >> writeTo.EditPlayerManager();
    writeTo.EditMap().EditPlayerVisibility().RecalculateOutgoingVisibility();
    loadFrom >> writeTo.EditGlobalAi();
    loadFrom >> GameCore::Barbarian::Manager::Edit();

    if (iVersion >= 15) {
        loadFrom >> GameCore::FreeCities::Manager::Edit();
    } else {
        bool bInitializedFreeCities = false;
        GameCore::Player::Instance* pkFreeCityPlayer = nullptr;
        if (GameCore::Player::Manager::GetInstance().GetAliveFreeCities().size() > 0) {
            const auto& freeCityIds = GameCore::Player::Manager::GetInstance().GetAliveFreeCityIDs();
            for (const GameCore::PlayerTypes& freeCityId : freeCityIds) {
                pkFreeCityPlayer = &GameCore::Player::Manager::GetInstance().GetPlayer(freeCityId);
                bInitializedFreeCities = true;
                break;
            }
        }
        if (!bInitializedFreeCities) {
            for (GameCore::Player::Instance* pkLoopPlayer : GameCore::Player::Manager::GetInstance().GetAliveFreeCities()) {
                pkFreeCityPlayer = pkLoopPlayer;
                bInitializedFreeCities = true;
                break;
            }
        }
        if (bInitializedFreeCities) {
            GameCore::Player::Instance& freeCityPlayer = *pkFreeCityPlayer;
            GameCore::FreeCities::Manager::Edit().InitializePlayer(&freeCityPlayer);
        } else {
            GameCore::Configuration::Game::Instance& kConfig = *GameCore::Context::Globals::EditConfiguration();
            GameCore::Configuration::Game::Resolver::FREE_CITIES(kConfig);
            for (GameCore::Configuration::Player::Instance& kPlayerConfig : kConfig.EditPlayers()) {
                if (kPlayerConfig.GetCivilizationLevelTypeID() == GameCore::CivilizationLevelTypes::CIVILIZATION_LEVEL_FREE_CITIES) {
                    GameCore::Game::Initializer::InitializePlayer(kConfig, kPlayerConfig);
                    kPlayerConfig.SetAlive(true);
                    break;
                }
            }
            GameCore::Player::Manager::GetInstance().InitializeLists();
        }
    }

    loadFrom >> writeTo.EditSyncRandom();
    loadFrom >> GameCore::Trade::Manager::Edit();
    loadFrom >> GameCore::Game::GreatPeople::Edit();
    loadFrom >> GameCore::Quests::Manager::Edit();
    if (iVersion >= 13)
        loadFrom >> GameCore::Emergency::Manager::Edit();
    if (iVersion <= 8)
        loadFrom >> GameCore::Game::Religion::Edit();
    if (iVersion >= 18) {
        loadFrom >> GameCore::Game::Climate::Manager::Edit();
        loadFrom >> GameCore::Game::RandomEvents::Edit();
    }
    if (iVersion >= 8)
        loadFrom >> GameCore::Game::NationalParks::Edit();
    if (iVersion >= 3) {
        loadFrom >> GameCore::Game::Stats::Edit();
        loadFrom >> GameCore::Game::History::Manager::Edit();
    }
    if (iVersion >= 12)
        loadFrom >> GameCore::Game::Eras::Edit();
    if (iVersion >= 4)
        loadFrom >> GameCore::Game::Archaeology::Edit();
    loadFrom >> GameCore::ObjectPairing::Manager::Edit();
    loadFrom >> GameCore::Game::DiplomaticRelations::Edit();
    loadFrom >> GameCore::Game::Gossip::Manager::Edit();
    if (iVersion >= 6)
        loadFrom >> GameCore::Game::NameManager::Edit();
    if (iVersion >= 19)
        loadFrom >> GameCore::Congress::Manager::Edit();
    if (iVersion >= 7)
        loadFrom >> GameCore::Game::Fallout::Manager::Edit();
    if (iVersion >= 20)
        loadFrom >> GameCore::Game::SecretSocietyManager::Edit();
    if (iVersion >= 21)
        loadFrom >> GameCore::Game::HeroesManager::Edit();
    if (iVersion >= 22)
        loadFrom >> GameCore::Game::Economic::Manager::Edit();
    if (iVersion >= 2)
        loadFrom >> GameCore::Game::Culture::Edit();
    if (iVersion >= 19)
        loadFrom >> GameCore::Game::Techs::Edit();

    writeTo.m_kProperties.edit().Unserialize(loadFrom, nullptr);
    if (iVersion <= 16) {
        int dummyInt;
        loadFrom >> dummyInt;
    }
    if (iVersion >= 16)
        loadFrom >> writeTo.m_gamePaused;
    writeTo.GetGlobalAi().WaitForJobs();
    loadFrom >> *writeTo.m_GameEffects;
    if (iVersion >= 5)
        GameCore::Diplomacy::Deal::Manager::Read(loadFrom);
    GameCore::Reporting::Notification::Manager::Edit().Read(loadFrom);
    if (iVersion >= 10)
        loadFrom >> writeTo.EditGameSummary();
    if (iVersion >= 11)
        loadFrom >> writeTo.EditVictoryManager();

    writeTo.InitializeLocalPlayer();
    writeTo.GetMap().GetCityPlots().RestorePlotYieldData();
    writeTo.GetMap().GetCityPlots().RestoreValidDomainData();

    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>& districts = GameCore::Definitions::GetDistrictDefinitions();
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2>& districtsXP2 = GameCore::Definitions::GetDistrict_XP2Definitions();
    const int nPlots = GameCore::Context::Globals::GetMap()->GetPlotCount();
    for (int plotIndex = 0; plotIndex < nPlots; ++plotIndex) {
        GameCore::Map::Plot::Instance* pkPlot = GameCore::Context::Globals::EditMap()->EditPlot(plotIndex);
        if (pkPlot == nullptr)
            continue;
        const GameCore::DistrictTypes eDistrict = pkPlot->GetCityAttributes().GetDistrictType();
        if (eDistrict == static_cast<GameCore::DistrictTypes>(-1))
            continue;
        if (!pkPlot->GetCityAttributes().IsDistrictComplete())
            continue;
        const GameCore::Definition::District* pkDistrict = districts.At(static_cast<uint32_t>(eDistrict));
        const GameCore::Definition::District_XP2* pkXP2DistrictInfo = districtsXP2.Find(pkDistrict->GetDistrictTypeHash());
        if (pkXP2DistrictInfo != nullptr && pkXP2DistrictInfo->IsCanal() && pkPlot->HasCityAttributes() && pkPlot->GetCityAttributes().IsDistrictComplete()) {
            pkPlot->EditCityAttributes().SetDomainValid(static_cast<GameCore::DomainMask>(1), true);
            GameCore::Rules::Cities::Get().MarkAdjacentCitiesNavigable(pkPlot);
        }
        const GameCore::BuildingTypes eWonderInTile = pkPlot->GetCityAttributes().GetWonderType();
        if (pkDistrict != nullptr && pkDistrict->IsInternalOnly() && eWonderInTile != static_cast<GameCore::BuildingTypes>(-1)) {
            const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>& buildings = GameCore::Definitions::GetBuildingDefinitions();
            const GameCore::Definition::Building* pkBuilding = buildings.Find(static_cast<uint32_t>(eWonderInTile));
            const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>& buildingsXP2 = GameCore::Definitions::GetBuilding_XP2Definitions();
            const GameCore::Definition::Building_XP2* pkXP2BuildingInfo = buildingsXP2.Find(pkBuilding->GetBuildingTypeHash());
            if (pkXP2BuildingInfo != nullptr && pkXP2BuildingInfo->IsCanalWonder()) {
                pkPlot->EditCityAttributes().SetDomainValid(static_cast<GameCore::DomainMask>(1), true);
                GameCore::Rules::Cities::Get().MarkAdjacentCitiesNavigable(pkPlot);
            }
        }
        if (pkDistrict->IsInternalOnly() && pkPlot->GetCityAttributes().IsWonderComplete()) {
            const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>& buildings = GameCore::Definitions::GetBuildingDefinitions();
            const GameCore::BuildingTypes wonder = pkPlot->GetCityAttributes().GetWonderType();
            const GameCore::Definition::Building* pkBuilding = buildings.Find(static_cast<uint32_t>(wonder));
            const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>& buildingsXP2 = GameCore::Definitions::GetBuilding_XP2Definitions();
            const GameCore::Definition::Building_XP2* pkXP2BuildingInfo = buildingsXP2.Find(pkBuilding->GetBuildingTypeHash());
            if (pkXP2BuildingInfo != nullptr && pkXP2BuildingInfo->IsBridge() && pkPlot->HasCityAttributes())
                pkPlot->EditCityAttributes().SetDomainValid(static_cast<GameCore::DomainMask>(4), true);
        }
    }

    GameCore::YieldMonitor::EditInstance().Initialize();
    GameCore::Game::Techs::Edit().InitializePostLoad();
    GameCore::Game::Culture::Edit().InitializePostLoad();
    GameCore::Game::HeroesManager::Edit().InitializePostLoad();
    writeTo.EditAnalysisManager().InitializePostLoad();
    for (GameCore::Player::Instance* pkPlayer : writeTo.EditPlayerManager().EditWasEverAlive())
        pkPlayer->InitializePostLoad();
    GameCore::Rules::Manager::Get().InitializePostLoad();
    GameCore::Barbarian::Manager::Edit().InitializePostLoad();
    writeTo.GetVictoryManager().InitializeGlobalDefeats();
    for (GameCore::Player::Instance* pkPlayer : writeTo.EditPlayerManager().EditAlive())
        writeTo.GetVictoryManager().InitializePlayer(pkPlayer);
    for (GameCore::Player::Instance* pkPlayer : writeTo.EditPlayerManager().GetAlive()) {
        if (writeTo.GetGlobalAi().GetLeaderType(pkPlayer) == static_cast<GameCore::LeaderTypes>(-1)) {
            GameCore::Player::Cities& cities = pkPlayer->EditCities();
            for (GameCore::City::Instance& city : cities)
                pkPlayer->EditCities().Destroy(&city, true);
            GameCore::Rules::Players::Get().PlayerDefeated(pkPlayer, pkPlayer->GetID(), static_cast<GameCore::DefeatTypes>(-1));
        }
    }
    writeTo.GetGlobalAi().InitializePostLoad();
    GameCore::Game::Processor::InitializePostLoad();
    return loadFrom;
}

} // namespace Serialization
