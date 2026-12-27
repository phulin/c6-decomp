#include "GameCore/Context/Instance.inl"
#include "FAutoArchiveFactory.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantMap.hpp"
#include "Database/IDatabaseConnection1.hpp"
#include "GameCore/DatabaseLogger.hpp"
#include "GameCore/IndexSerializer/Functions.hpp"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Game/Initializer.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CityManager.hpp"
#include "GameCore/AI/Control/Factory.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Analysis/Manager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Cache/Context/Instance.hpp"
#include "GameCore/Cache/Game/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Manager.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Achievements.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Game/NameManager.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/GameSummary/Instance.hpp"
#include "GameCore/Lua/GameSignals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Scripting/Manager.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Tutorial/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/WorldBuilder/Manager.inl"
#include "GameCore/YieldMonitor/Instance.hpp"
#include "GameEffects/DatabaseWriter.inl"
#include "GameEffects/Instance.hpp"
#include "GameEffects/ModifierSystem.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "Platform/Logging.hpp"
#include "Platform/Memory.hpp"
#include "Platform/String.hpp"
#include "GameCore/Reflection/ReflectionGroup.hpp"
#include "GameCore/Reflection/ReflectionWriterType.hpp"
#include "String/Buffer.inl"
#include "String/PaletteT.inl"
#include "Types/guid_t.hpp"
#include "Types/Functions.hpp"

namespace Data {
::Serialization::OStream& operator<<(::Serialization::OStream&, const TypedVariantMap&);
::Serialization::IStream& operator>>(::Serialization::IStream&, TypedVariantMap&);
}

namespace Serialization {
OStream& operator<<(OStream&, const GameCore::Game::Instance&);
OStream& operator<<(OStream&, const GameCore::Tutorial::Instance&);
OStream& operator<<(OStream&, const GameCore::Context::Achievements&);
IStream& operator>>(IStream&, GameCore::Game::Instance&);
IStream& operator>>(IStream&, GameCore::Tutorial::Instance&);
IStream& operator>>(IStream&, GameCore::Context::Achievements&);
}

namespace GameCore::Configuration::Game {
::Serialization::IStream& operator>>(::Serialization::IStream&, Instance&);
}

namespace Database {
IDatabaseConnection1* CreateConnection(const char*, int, IDatabaseLogger*);
}

namespace Platform {
void ClearGUID(::Types::GUID&);
bool IsEmptyGUID(const ::Types::GUID&);
::Types::GUID StringToGUID(const char*);
void GUIDToString(char*, unsigned int, const ::Types::GUID&, bool);
}

void FAutoArchive_ShutdownClassNameMap();

namespace GameCore::Context {
static const int CurrentVersion = 5;
}

// Linux XP2 RVA 0x290c000
GameCore::Context::Instance::Instance()
    : m_Initialized(false), m_pkGame(nullptr), m_pkParameters(nullptr), m_uiReflectionID(0),
      m_pkTutorial(nullptr), m_pkWorldBuilder(nullptr), m_pkCacheContext(nullptr), m_bIsLoading(false) {
    m_Achievements.reset(new Achievements(this));
}

// Linux XP2 RVA 0x290c200
// Linux XP2 RVA 0x290c310
GameCore::Context::Instance::~Instance() {}

// Linux XP2 RVA 0x290c910
bool GameCore::Context::Instance::IsInitialized() const {
    return m_Initialized;
}

// Linux XP2 RVA 0x290cd40
bool GameCore::Context::Instance::RestoreVisualState() { return m_pkGame && m_pkGame->RestoreVisualState(); }

// Linux XP2 RVA 0x290cd60
bool GameCore::Context::Instance::InitializeVisualState() { return m_pkGame && m_pkGame->InitializeVisualState(); }

namespace GameCore::Context {

// Linux XP2 RVA 0x290c920
::Database::IDatabaseConnection1 * Instance::GetConfigurationDatabase() {
    return m_pConfigurationDatabase.get();
}

// Linux XP2 RVA 0x290c930
::Database::IDatabaseConnection1 * Instance::GetGameplayDatabase() {
    return m_pGameplayDatabase.get();
}

// Linux XP2 RVA 0x290c9b0
const GameCore::Definition::Repository * Instance::GetDefinitions() const {
    return m_pkDefinitions.get();
}

// Linux XP2 RVA 0x290c9e0
const GameCore::Tag::Repository * Instance::GetTags() const {
    return m_pkTags.get();
}

// Linux XP2 RVA 0x290d590
GameCore::Tutorial::Instance * Instance::CreateTutorial() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Context_Instance.cpp",
        0x271, 51, 0) Tutorial::Instance(this);
}

// Linux XP2 RVA 0x290d610
GameCore::Scripting::Manager * Instance::CreateScriptingManager() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Context_Instance.cpp",
        0x277, 51, 0) GameCore::Scripting::Manager;
}

// Linux XP2 RVA 0x290d680
GameCore::WorldBuilder::Manager * Instance::CreateWorldBuilderManager() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Context_Instance.cpp",
        0x27d, 51, 0) WorldBuilder::Manager;
}

// Linux XP2 RVA 0x290d880
GameCore::Tuner::Manager & Instance::GetTuner() {
    return m_kTuner;
}

} // namespace GameCore::Context

// Linux XP2 RVA 0x263d890
GameCore::Configuration::Game::Instance & GameCore::Context::Instance::EditConfiguration() { return m_kConfiguration; }

// Linux XP2 RVA 0x2906890
GameCore::Game::Instance * GameCore::Context::Instance::GetGame() { return m_pkGame; }

// Linux XP2 RVA 0x2da4dd0
GameCore::Tutorial::Instance * GameCore::Context::Instance::GetTutorial() { return m_pkTutorial; }

// Linux XP2 RVA 0x290bbe0
bool GameCore::Context::Instance::IsLoading() const { return m_bIsLoading; }

// Linux XP2 RVA 0x290d7f0
void GameCore::Context::Instance::SetLoadingState(bool value) { this->m_bIsLoading = value; }

// Linux XP2 RVA 0x290d760
void GameCore::Context::Instance::RegisterComponents(uint) {}

namespace GameCore::Context {

// Linux XP2 RVA 0x290c9c0
const GameCore::Game::Capabilities::Manager * Instance::GetCapabilities() const {
    return m_pkCapabilities.get();
}

// Linux XP2 RVA 0x290c9d0
GameCore::Game::Capabilities::Manager * Instance::EditCapabilities() {
    return m_pkCapabilities.get();
}

// Linux XP2 RVA 0x27226b0
const GameCore::Game::Instance* Instance::GetGame() const {
    return m_pkGame;
}

// Linux XP2 RVA 0x290bbf0
GameCore::Serializer::Result Instance::Write(::Serialization::OStream& saveTo) const {
    saveTo << CurrentVersion;
    ::Data::TypedVariantMap metaData;
    MakeMetaData(metaData);
    ::Data::operator<<(saveTo, metaData);
    GameCore::IndexSerializer::SaveVersion(saveTo);
    ::Serialization::operator<<(saveTo, *m_pkGame);
    ::Serialization::operator<<(saveTo, *m_pkTutorial);
    ::Serialization::operator<<(saveTo, *m_Achievements);
    return GameCore::Serializer::Result::OK;
}

// Linux XP2 RVA 0x290bca0
GameCore::Serializer::Result Instance::Read(::Serialization::IStream& loadFrom) {
    SetLoadingState(true);
    int version;
    loadFrom >> version;
    GameCore::Serializer::Result result = GameCore::Serializer::Result::VERSION_MISMATCH;
    if (version <= 5) {
        ::Data::TypedVariantMap metaData;
        if (version >= 5) ::Data::operator>>(loadFrom, metaData);
        result = ReadMetaData(metaData);
        if (result == GameCore::Serializer::Result::OK) {
            if (version >= 4) GameCore::IndexSerializer::LoadVersion(loadFrom);
            else GameCore::IndexSerializer::SetNoVersion();
            if (version <= 1) {
                GameCore::Configuration::Game::Instance configuration;
                ::GameCore::Configuration::Game::operator>>(loadFrom, configuration);
            }
            ::Serialization::operator>>(loadFrom, *m_pkGame);
            ::Serialization::operator>>(loadFrom, *m_pkTutorial);
            if (version >= 3) ::Serialization::operator>>(loadFrom, *m_Achievements);
            InitializeExistingGame();
            GameCore::IndexSerializer::InitializePostLoad();
        }
    }
    SetLoadingState(false);
    return result;
}

// Linux XP2 RVA 0x290bde0
void Instance::MakeMetaData(::Data::TypedVariantMap& metaData) const {
    uint majorVersion = 0;
    uint minorVersion = 0;
    GetSerializationVersion(&majorVersion, &minorVersion, nullptr);
    const ::Types::GUID dllGuid = GetDLLGUID();
    metaData.SetVariant(0xfd1bbf76, majorVersion);
    metaData.SetVariant(0x4e33fe49, minorVersion);
    String::Buffer<256, String::ASCII> guidBuffer;
    Platform::GUIDToString(guidBuffer.GetBufferWriter(), guidBuffer.GetBufferSize(), dllGuid, true);
    metaData.SetVariant(0xf4e540d8, guidBuffer.c_str());
}

// Linux XP2 RVA 0x290bf00
GameCore::Serializer::Result Instance::ReadMetaData(const ::Data::TypedVariantMap& metaData) {
    const uint savedMajorVersion = metaData.GetVariant(0xfd1bbf76).operator unsigned int();
    (void)metaData.GetVariant(0x4e33fe49).operator unsigned int();
    ::Types::GUID savedGuid;
    Platform::ClearGUID(savedGuid);
    const ::Data::TypedVariant* variant = metaData.FindVariant(0xf4e540d8);
    if (variant) {
        const char* gameCoreId = variant->operator const char*();
        if (gameCoreId) savedGuid = Platform::StringToGUID(gameCoreId);
    }
    uint currentMajorVersion = 0;
    uint currentMinorVersion = 0;
    GetSerializationVersion(&currentMajorVersion, &currentMinorVersion, nullptr);
    const ::Types::GUID dllGuid = GetDLLGUID();
    GameCore::Serializer::Result result = GameCore::Serializer::Result::OK;
    if (savedMajorVersion > currentMajorVersion ||
        (!Platform::IsEmptyGUID(savedGuid) && savedGuid != dllGuid)) {
        result = GameCore::Serializer::Result::VERSION_MISMATCH;
    }
    return result;
}

// Linux XP2 RVA 0x290c320
bool Instance::Initialize() {
    if (m_Initialized) return true;
    if (auto* logging = Globals::GetLogging())
        logging->SetLogFileName(0x2a318542, L"GameCore.log", 5, nullptr);
    Globals::ms_pkCurrentContext = this;
    m_pConfigurationDatabase.reset(Database::CreateConnection(
        Globals::GetEngineUtility()->GetConfigurationDatabaseUri(), 0x41,
        new GameCore::DatabaseLogger("Configuration")));
    m_pGameplayDatabase.reset(Database::CreateConnection(
        Globals::GetEngineUtility()->GetGameplayDatabaseUri(), 0x41,
        new GameCore::DatabaseLogger("Gameplay")));
    Globals::ms_pkConfiguration = &EditConfiguration();
    m_pkScriptingManager = CreateScriptingManager();
    m_pkScriptingManager->Initialize();
    m_Initialized = true;
    return true;
}

// Linux XP2 RVA 0x290c460
void Instance::Uninitialize() {
    if (!m_Initialized) return;
    m_Initialized = false;
    if (m_pkCacheContext) {
        delete m_pkCacheContext;
    }
    m_pkCacheContext = nullptr;
    GetTuner().Uninitialize();
    if (m_pkWorldBuilder) {
        m_pkWorldBuilder->Uninitialize();
        delete m_pkWorldBuilder;
    }
    m_pkWorldBuilder = nullptr;
    if (m_pkTutorial) {
        delete m_pkTutorial;
    }
    m_pkTutorial = nullptr;
    GameCore::Rules::Manager::Set(nullptr);
    if (m_pkGame) {
        if (m_pkGame->IsInitialized()) m_pkGame->Uninitialize();
        delete m_pkGame;
        m_pkGame = nullptr;
    }
    Globals::ms_pkCurrentGame = nullptr;
    Globals::ms_pkParameters = nullptr;
    if (m_pkScriptingManager) {
        delete m_pkScriptingManager;
    }
    m_pkScriptingManager = nullptr;
    m_pGameplayDatabase.reset();
    m_pConfigurationDatabase.reset();
    UnRegisterAutoArchiveTypes();
    FAutoArchive_ShutdownClassNameMap();
    Globals::SetEngineUtility(nullptr);
}

// Linux XP2 RVA 0x290c5d0
void Instance::UnRegisterAutoArchiveTypes() {
    auto* engineUtility = Globals::GetEngineUtility();
    if (!engineUtility) return;
    engineUtility->GetAutoArchiveFactory()->UnRegisterAutoArchiveType(AutoVariableString("Unit"));
    engineUtility->GetAutoArchiveFactory()->UnRegisterAutoArchiveType(AutoVariableString("Formation"));
    engineUtility->GetAutoArchiveFactory()->UnRegisterAutoArchiveType(AutoVariableString("City::Instance"));
    engineUtility->GetAutoArchiveFactory()->UnRegisterAutoArchiveType(AutoVariableString("Trade::Edge"));
    engineUtility->GetAutoArchiveFactory()->UnRegisterAutoArchiveType(AutoVariableString("Control::Contract"));
    engineUtility->GetAutoArchiveFactory()->UnRegisterAutoArchiveType(AutoVariableString("District::Instance"));
    engineUtility->GetAutoArchiveFactory()->UnRegisterAutoArchiveType(AutoVariableString("AI::CityBuild"));
    engineUtility->GetAutoArchiveFactory()->UnRegisterAutoArchiveType(AutoVariableString("BehaviorTree"));
    engineUtility->GetAutoArchiveFactory()->UnRegisterAutoArchiveType(AutoVariableString("AI::Operation"));
    engineUtility->GetAutoArchiveFactory()->UnRegisterAutoArchiveType(AutoVariableString("DynamicModifier"));
}

// Linux XP2 RVA 0x290c940
bool Instance::InitializeDatabase(::Database::IDatabaseConnection1* db) const {
    GameEffects::DatabaseWriter writer(db);
    writer.Write();
    return true;
}

// Linux XP2 RVA 0x290c9f0
void Instance::SetConfiguration(const ::Data::TypedVariantMap& sourceConfig) {
    m_kConfiguration = sourceConfig;
    for (uint player = 0; player < 64; ++player)
        (void)m_kConfiguration.GetPlayerConfiguration(player);
}

// Linux XP2 RVA 0x290ca30
bool Instance::InitializeNewGame(const ::Data::TypedVariantMap* sourceConfig,
                                 GameCore::Interfaces::IErrorResults1* results) {
    if (sourceConfig) SetConfiguration(*sourceConfig);
    if (m_pkScriptingManager) m_pkScriptingManager->StartupGame();
    const bool initialized = GameCore::Game::Initializer::InitializeNewGame(
        m_pkGame, m_kConfiguration, results);
    if (initialized) {
        if (m_Achievements) m_Achievements->StartupGame();
        if (m_pkWorldBuilder) m_pkWorldBuilder->StartupGame();
    }
    return initialized;
}

// Linux XP2 RVA 0x290caa0
void Instance::InitializeExistingGame() {
    if (m_pkScriptingManager) {
        m_pkScriptingManager->StartupGame();
        m_pkScriptingManager->LoadGameplayScripts();
    }
    if (m_Achievements) m_Achievements->StartupGame();
    if (m_pkGame) m_pkGame->GetGameSummary().InitializeExistingGame();
}

// Linux XP2 RVA 0x290caf0
void Instance::InitializeSyncRandomSeed(int seed) {
    if (!m_pkGame) return;
    unsigned long long loggingEnabled = 1;
    unsigned long long loggingOptions = 1;
    Platform::DateTime time;
    char message[0x117];
    Platform::GetLoggingOptions(loggingEnabled, loggingOptions);
    if (loggingEnabled) {
        Platform::LocalTimeFromEpoch(&time, Platform::GetSecondsSinceEpoch());
        uint messageLength = Platform::vscprintf_dargs("Initialized Random Seed: %i\r\n", seed);
        const uint timeLength = Platform::snprintf(
            message, 0x17, "[%04d-%02d-%02d %02d:%02d:%02d]\t", time.Year, time.Month,
            time.Day, time.Hour, time.Minute, time.Second);
        messageLength += timeLength;
        if (messageLength >= 0x118) {
            const unsigned long long allocationSize = messageLength + 1;
            char* event = static_cast<char*>(Platform::Malloc(
                allocationSize,
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Context_Instance.cpp",
                0x1df, 3, 0));
            char* fullMessage = static_cast<char*>(Platform::Malloc(
                allocationSize,
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Context_Instance.cpp",
                0x1df, 3, 0));
            Platform::memset(event, 0, allocationSize);
            Platform::memset(fullMessage, 0, allocationSize);
            Platform::snprintf(event, messageLength, "Initialized Random Seed: %i\r\n", seed);
            Platform::strncat(fullMessage, message, messageLength);
            Platform::strncat(fullMessage, event, messageLength);
            Platform::LogEvent(L"net_message_debug.log", fullMessage, messageLength);
            Platform::Free(event);
            Platform::Free(fullMessage);
        } else {
            char event[0x100];
            Platform::snprintf(event, sizeof(event), "Initialized Random Seed: %i\r\n", seed);
            Platform::strncat(message, event, 0x117 - timeLength);
            Platform::LogEvent(L"net_message_debug.log", message, messageLength);
        }
    } else {
        const int messageLength = Platform::snprintf(
            message, sizeof(message), "Initialized Random Seed: %i\r\n", seed);
        Platform::LogEvent(L"net_message_debug.log", message, static_cast<uint>(messageLength));
    }
    m_pkGame->GetSyncRandom().Initialize(static_cast<uint>(seed));
}

// Linux XP2 RVA 0x290cd10
GameCore::WorldBuilder::Manager& Instance::GetWorldBuilder() {
    if (!m_pkWorldBuilder) m_pkWorldBuilder = CreateWorldBuilderManager();
    return *m_pkWorldBuilder;
}

// Linux XP2 RVA 0x290cd80
void Instance::PostInitialize(bool wasLoad) {
    if (m_pkGame) m_pkGame->PostInitialize(wasLoad);
}

// Linux XP2 RVA 0x290cda0
void Instance::StartupGame() {
    m_pkDefinitions.reset(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Context_Instance.cpp",
        0x20c, 51, 0) GameCore::Definition::Repository);
    m_pkCapabilities.reset(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Context_Instance.cpp",
        0x20d, 51, 0) GameCore::Game::Capabilities::Manager(m_pGameplayDatabase.get()));
    m_pkTags.reset(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Context_Instance.cpp",
        0x20e, 51, 0) GameCore::Tag::Repository(m_pGameplayDatabase.get()));
    m_pkDefinitions->Initialize(m_pGameplayDatabase.get());
    GameCore::IndexSerializer::Initialize();
    if (m_pkGame) return;
    m_pkGame = CreateGame();
    Globals::ms_pkCurrentGame = m_pkGame;
    GameCore::Rules::Manager::Create();
    m_pkGame->RegisterComponents();
    m_pkGame->CreateComponents();
    Globals::ms_pkParameters = &m_pkGame->GetParameters();
    GetWorldBuilder().Initialize();
    RegisterAutoArchiveTypes();
    m_pkTutorial = CreateTutorial();
    m_pkCacheContext = CreateCacheContext();
    m_pkCacheContext->Initialize(this);
    GetTuner().Initialize();
}

// Linux XP2 RVA 0x290cfc0
void Instance::RegisterAutoArchiveTypes() {
    auto* engineUtility = Globals::GetEngineUtility();
    if (!engineUtility) return;
    engineUtility->GetAutoArchiveFactory()->RegisterAutoArchiveType(AutoVariableString("Unit"),
        GameCore::Unit::Manager::CreateUnit, GameCore::Unit::Manager::DestroyUnit);
    engineUtility->GetAutoArchiveFactory()->RegisterAutoArchiveType(AutoVariableString("Formation"),
        GameCore::Unit::Manager::CreateFormation, GameCore::Unit::Manager::DestroyFormation);
    engineUtility->GetAutoArchiveFactory()->RegisterAutoArchiveType(AutoVariableString("City::Instance"),
        GameCore::City::Manager::CreateCity, GameCore::City::Manager::DestroyCity);
    engineUtility->GetAutoArchiveFactory()->RegisterAutoArchiveType(AutoVariableString("Trade::Edge"),
        GameCore::Trade::Manager::CreateEdge, GameCore::Trade::Manager::DestroyEdge);
    engineUtility->GetAutoArchiveFactory()->RegisterAutoArchiveType(AutoVariableString("Control::Contract"),
        GameCore::AI::Control::Factory::CreateContract, GameCore::AI::Control::Factory::DestroyContract);
    engineUtility->GetAutoArchiveFactory()->RegisterAutoArchiveType(AutoVariableString("District::Instance"),
        GameCore::City::Manager::CreateDistrict, GameCore::City::Manager::DestroyDistrict);
    engineUtility->GetAutoArchiveFactory()->RegisterAutoArchiveType(AutoVariableString("AI::CityBuild"),
        GameCore::AI::CityManager::CreateCityBuildAi, GameCore::AI::CityManager::DestroyCityBuildAi);
    engineUtility->GetAutoArchiveFactory()->RegisterAutoArchiveType(AutoVariableString("BehaviorTree"),
        GameCore::AI::BehaviorTree::Manager::CreateBehaviorTree,
        GameCore::AI::BehaviorTree::Manager::DestroyBehaviorTree);
    engineUtility->GetAutoArchiveFactory()->RegisterAutoArchiveType(AutoVariableString("AI::Operation"),
        GameCore::AI::Military::CreateOperation, GameCore::AI::Military::DestroyOperation);
    engineUtility->GetAutoArchiveFactory()->RegisterAutoArchiveType(AutoVariableString("DynamicModifier"),
        GameEffects::ModifierSystem::CreateDynamicModifier,
        GameEffects::ModifierSystem::DestroyDynamicModifier);
}

// Linux XP2 RVA 0x290d380
void Instance::ShutdownGame() {
    GetTuner().Uninitialize();
    if (m_Achievements) m_Achievements->ShutdownGame();
    if (m_pkWorldBuilder) m_pkWorldBuilder->ShutdownGame();
    if (m_pkScriptingManager) m_pkScriptingManager->ShutdownGame();
    if (m_pkGame) {
        GameCore::Cache::Context::EditGame().Uninitialize();
        m_pkGame->Uninitialize();
    }
    if (m_pkCacheContext) {
        delete m_pkCacheContext;
    }
    m_pkCacheContext = nullptr;
    if (m_pkWorldBuilder) {
        m_pkWorldBuilder->Uninitialize();
        delete m_pkWorldBuilder;
    }
    m_pkWorldBuilder = nullptr;
    if (m_pkTutorial) {
        delete m_pkTutorial;
    }
    m_pkTutorial = nullptr;
    GameCore::Rules::Manager::Set(nullptr);
    if (m_pkGame) {
        delete m_pkGame;
    }
    m_pkGame = nullptr;
    Globals::ms_pkCurrentGame = nullptr;
    Globals::ms_pkParameters = nullptr;
    m_pkDefinitions.reset();
    m_pkCapabilities.reset();
    m_pkTags.reset();
    FAutoArchive_ShutdownClassNameMap();
}

// Linux XP2 RVA 0x290d510
GameCore::Game::Instance* Instance::CreateGame() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Context_Instance.cpp",
        0x26b, 51, 0) GameCore::Game::Instance(this);
}

// Linux XP2 RVA 0x2d4d8b0
GameCore::Scripting::Manager& Instance::GetScripting() {
    return *m_pkScriptingManager;
}

// Linux XP2 RVA 0x290d6f0
GameCore::Cache::Context::Instance * Instance::CreateCacheContext() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Context_Instance.cpp",
        0x283, 51, 0) GameCore::Cache::Context::Instance;
}

} // namespace GameCore::Context
