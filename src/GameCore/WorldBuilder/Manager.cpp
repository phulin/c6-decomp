#include "GameCore/WorldBuilder/Configuration/Manager.hpp"
#include "GameCore/WorldBuilder/IDatabasePtr.hpp"
#include "GameCore/WorldBuilder/Map/Functions.hpp"
#include "GameCore/WorldBuilder/Mod/Functions.hpp"
#include "GameCore/WorldBuilder/Player/Functions.hpp"
#include "GameCore/WorldBuilder/Unit/Functions.hpp"
#include "GameCore/WorldBuilder/City/Functions.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Player/Visibility/VisibilityMask.hpp"
#include "GameCore/Map/Player/Visibility/Functions.hpp"
#include "GameCore/WorldBuilder/Rivers/Functions.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/WorldBuilder/City/Serializer.hpp"
#include "GameCore/WorldBuilder/Map/Serializer.hpp"
#include "GameCore/WorldBuilder/Mod/Serializer.hpp"
#include "GameCore/WorldBuilder/Player/Remapping/Manager.hpp"
#include "GameCore/WorldBuilder/Player/Serializer.hpp"
#include "GameCore/WorldBuilder/Unit/Serializer.hpp"
#include "GameCore/WorldBuilder/Manager.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/WorldBuilder/ChangedObjectEntry.hpp"
#include "GameCore/WorldBuilder/ValueChangedEntry.hpp"
#include "Types/guid_t.hpp"
#include "au/GameCore/WorldBuilder/Manager.cpp.h"

namespace Platform {
void ClearGUID(::Types::GUID &);
void CreateGUID(::Types::GUID &);
}

// Linux XP2 RVA 0x2d5e200
bool GameCore::WorldBuilder::Manager::IsMod() const {
    return m_bIsMod;
}

// Linux XP2 RVA 0x2d5e210
void GameCore::WorldBuilder::Manager::SetMod(bool bState) {
    this->m_bIsMod = bState;
}

// Linux XP2 RVA 0x2d5e220
bool GameCore::WorldBuilder::Manager::IsAdvancedMode() const {
    return m_bIsAdvancedMode;
}

// Linux XP2 RVA 0x2d5e230
void GameCore::WorldBuilder::Manager::SetAdvancedMode(bool bNewValue) {
    this->m_bIsAdvancedMode = bNewValue;
}

// Linux XP2 RVA 0x2d5ea40
bool GameCore::WorldBuilder::Manager::IsUnserializing() const {
    return m_bIsUnserializing;
}

// Linux XP2 RVA 0x2d5ea50
bool GameCore::WorldBuilder::Manager::IsGenerating() const {
    return m_bIsGenerating;
}

namespace GameCore::WorldBuilder {

static Manager * ms_pkInstance = nullptr;

static SerializationDatabase ms_kSerializationDatabase;

// Linux XP2 RVA 0x2d5e2d0
void Manager::CloseSerializationDatabase() {
    if (ms_kSerializationDatabase.IsIntialized()) ms_kSerializationDatabase.Uninitialize();
}

// Linux XP2 RVA 0x2d5e2f0
IDatabasePtr Manager::OpenSerializationDatabase(const ::Types::IOPath* pszPath,
                                                SerializationDatabase::ErrorCode* pkErrorCode) {
    SerializationDatabase::ErrorCode result = SerializationDatabase::ErrorCode::None;
    if (!ms_kSerializationDatabase.IsIntialized()) ms_kSerializationDatabase.Open(pszPath, &result);
    if (pkErrorCode) *pkErrorCode = result;
    if (result != SerializationDatabase::ErrorCode::None) CloseSerializationDatabase();
    return ms_kSerializationDatabase.GetDatabaseConnection();
}

// Linux XP2 RVA 0x2d5e4f0
bool Manager::ReadGameStateFromSerializationDatabase() {
    IDatabasePtr database = ms_kSerializationDatabase.GetDatabaseConnection();
    if (database) {
        m_bIsGenerating = true;
        const bool previous = Context::Globals::EditPlayerVisibility().DisableVisibilityUpdateMessages(true);
        bool result = Player::Serializer::ReadGameStateAttributes(database);
        result &= Map::Serializer::Read(database);
        result &= City::Serializer::Read(database);
        result &= Unit::Serializer::Read(database);
        result &= Mod::Serializer::Read(database);
        Context::Globals::EditPlayerVisibility().DisableVisibilityUpdateMessages(previous);
        m_bIsGenerating = false;
        return result;
    }
    return false;
}

// Linux XP2 RVA 0x2d5e5e0
bool Manager::ReadRequiredConfigurationFromSerializationDatabase(GameCore::Configuration::Game::Instance& config) {
    IDatabasePtr database = ms_kSerializationDatabase.GetDatabaseConnection();
    if (database) {
        bool result = Player::Serializer::ReadRequiredConfiguration(database, config);
        result &= Map::Serializer::ReadRequiredConfiguration(database, config);
        return result;
    }
    return false;
}

// Linux XP2 RVA 0x2d5e620
bool Manager::ResolvePlayerRemapping(GameCore::Configuration::Game::Instance& config) {
    Player::Remapping::Manager::ClearList();
    if (IsActive()) return true;
    IDatabasePtr database = ms_kSerializationDatabase.GetDatabaseConnection();
    if (database) {
        bool result = Player::Remapping::Manager::ReadFromSerializationDatabase(database);
        result &= Player::Remapping::Manager::ResolveRemapping(config);
        return result;
    }
    return true;
}

// Linux XP2 RVA 0x2d5e9f0
IDatabasePtr Manager::GetSerializationDatabase() {
    if (ms_kSerializationDatabase.IsIntialized())
        return ms_kSerializationDatabase.GetDatabaseConnection();
    return nullptr;
}

// Linux XP2 RVA 0x2d5dfc0
Manager::Manager()
    : m_bIsUnserializing(false), m_bIsGenerating(false), m_bIsMod(true),
      m_eVisibilityPreviewPlayer(static_cast<GameCore::PlayerTypes>(-1)) {
    Platform::ClearGUID(m_ID);
    ms_pkInstance = this;
}

// Linux XP2 RVA 0x2d5e0e0
void Manager::Initialize() {
    ::Types::GUID kGUID;
    Platform::CreateGUID(kGUID);
    SetID(kGUID);
    m_bIsMod = true;
    m_bIsAdvancedMode = false;
    m_kMapManager.Initialize();
    m_kPlayerManager.Initialize();
    m_kCityManager.Initialize();
    m_kUnitManager.Initialize();
    m_kModManager.Initialize();
    m_kCommandManager.Initialize();
    m_kConfigurationManager.Initialize();
}

// Linux XP2 RVA 0x2d5e250
bool Manager::IsActive() const {
    const auto* config = GameCore::Context::Globals::GetConfiguration();
    if (config) return config->IsWorldBuilderEditor();
    return false;
}

// Linux XP2 RVA 0x2d5e4e0
GameCore::WorldBuilder::Manager & Manager::GetInstance() {
    return *ms_pkInstance;
}







// Linux XP2 RVA 0x2d5e160
void Manager::SetID(::Types::GUID & kID) {
    m_ID = kID;
}

// Linux XP2 RVA 0x2d5e170
void Manager::Uninitialize() {
    ShutdownGame();
}

// Linux XP2 RVA 0x2d5e180
void Manager::ShutdownGame() {
    m_kConfigurationManager.Uninitialize();
    m_kCommandManager.Uninitialize();
    m_kModManager.Uninitialize();
    m_kUnitManager.Uninitialize();
    m_kCityManager.Uninitialize();
    m_kPlayerManager.Uninitialize();
    m_kMapManager.Uninitialize();
    m_bIsUnserializing = false;
    m_bIsGenerating = false;
    m_bIsMod = true;
    Platform::ClearGUID(m_ID);
}





} // namespace GameCore::WorldBuilder

// Linux XP2 RVA 0x2d5e240
const ::Types::GUID & GameCore::WorldBuilder::Manager::GetID() const { return m_ID; }

namespace GameCore::WorldBuilder {

// Linux XP2 RVA 0x2d5ea60
void Manager::SetVisibilityPreviewPlayer(GameCore::PlayerTypes ePlayer) {
    if (m_eVisibilityPreviewPlayer != ePlayer) {
        m_eVisibilityPreviewPlayer = ePlayer;
        GameCore::Player::Manager::GetInstance().SetLocalObserverTo((ePlayer != static_cast<GameCore::PlayerTypes>(-1) ? ePlayer : static_cast<GameCore::PlayerTypes>(1000)));
        return;
    }
}

} // namespace GameCore::WorldBuilder

namespace GameCore::WorldBuilder {

// Linux XP2 RVA 0x2d5ea20
void Manager::PreSave() {
    GameCore::WorldBuilder::Rivers::FixupRiverFlow(GameCore::Map::EditInstance());
    GameCore::WorldBuilder::Rivers::FixupRiverPlotOrdering(GameCore::Map::EditInstance());
}

} // namespace GameCore::WorldBuilder

namespace GameCore::WorldBuilder {

} // namespace GameCore::WorldBuilder

namespace GameCore::WorldBuilder {

// Linux XP2 RVA 0x2d5ea90
void Manager::OnVisibilityChanged(GameCore::PlayerTypes ePlayer, int iPlot, bool bRevealed) {
    if (m_eVisibilityPreviewPlayer == ePlayer) {
        auto& playerVisibility = GameCore::Map::EditInstance().GetPlayerVisibility();
        playerVisibility.RefreshVisibility(m_eVisibilityPreviewPlayer, iPlot, playerVisibility.GetVisibility(m_eVisibilityPreviewPlayer).GetRevealedState(iPlot), static_cast<GameCore::Map::Player::Visibility::VisibilityMask>(255));
    }
}

// Linux XP2 RVA 0x2d5e960
bool Manager::WriteToSerializationDatabase() {
    const auto databaseConnection = ms_kSerializationDatabase.GetDatabaseConnection();
    if (databaseConnection != static_cast<GameCore::WorldBuilder::IDatabasePtr>(0)) {
        WriteMetaData(databaseConnection);
        const auto write = GameCore::WorldBuilder::Map::Serializer::Write(databaseConnection);
        return GameCore::WorldBuilder::Mod::Serializer::Write(databaseConnection, m_bIsMod) & (IsAdvancedMode() ? (write & GameCore::WorldBuilder::Player::Serializer::Write(databaseConnection)) & (GameCore::WorldBuilder::Unit::Serializer::Write(databaseConnection) & GameCore::WorldBuilder::City::Serializer::Write(databaseConnection)) : write);
    }
    return true;
}

} // namespace GameCore::WorldBuilder

namespace GameCore::WorldBuilder {

void Manager::StartupGame() {
    return;
}

} // namespace GameCore::WorldBuilder

namespace GameCore::WorldBuilder {

// Linux XP2 RVA 0x2d420b0
void Manager::ClearVisibilityPreviewPlayer() {
    SetVisibilityPreviewPlayer(static_cast<GameCore::PlayerTypes>(-1));
}

// Linux XP2 RVA 0x2d42090
GameCore::WorldBuilder::Configuration::Manager & Manager::GetConfigurationManager() {
    return m_kConfigurationManager;
}

} // namespace GameCore::WorldBuilder
