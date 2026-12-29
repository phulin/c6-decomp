#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.inl"
#include "Reconstruction/src/FAutoArchiveFactory.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Civ6/Src/GameCore/Shared/DatabaseLogger.h"
#include "Reconstruction/inc/GameCore/IndexSerializer/Functions.hpp"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityAIManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Factory.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Context_Achievements.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Summary.h"
#include "Civ6/Src/GameCore/XP2/Common/Lua/Lua_GameSignals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"
#include "Civ6/Src/GameCore/Shared/Scripting_Manager.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Tutorial_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Yield_Monitor.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_DatabaseWriter.parts/DatabaseWriter.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Reconstruction/src/Platform/Logging.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Platform/String.hpp"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/String/Common/String_Palette.parts/PaletteT.inl"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "au/GameCore/Context/Instance.cpp.h"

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

#ifdef _MSC_VER
#include "Reconstruction/src/Platform/GUID.hpp"
#else
namespace Platform {
void ClearGUID(::Types::GUID&);
bool IsEmptyGUID(const ::Types::GUID&);
::Types::GUID StringToGUID(const char*);
void GUIDToString(char*, unsigned int, const ::Types::GUID&, bool);
}
#endif

void FAutoArchive_ShutdownClassNameMap();

namespace GameCore::Context {
static const int CurrentVersion_GameCore_Context_Instance = 5;
}

// Linux XP2 RVA 0x290c000
GameCore::Context::Instance::Instance()
    : m_Initialized(false), m_pkGame(nullptr), m_pkParameters(nullptr), m_uiReflectionID(0),
      m_pkTutorial(nullptr), m_pkWorldBuilder(nullptr), m_pkCacheContext(nullptr), m_bIsLoading(false) {
    m_Achievements.reset(new Achievements(this));
}

// Linux XP2 RVA 0x290c910
bool GameCore::Context::Instance::IsInitialized() const {
    return m_Initialized;
}

// Linux XP2 RVA 0x290cd40
bool GameCore::Context::Instance::RestoreVisualState() { { if (m_pkGame) return m_pkGame->RestoreVisualState(); return false; } }

// Linux XP2 RVA 0x290cd60
bool GameCore::Context::Instance::InitializeVisualState() { { if (m_pkGame) return m_pkGame->InitializeVisualState(); return false; } }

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

// Linux XP2 RVA 0x290d590
GameCore::Tutorial::Instance * Instance::CreateTutorial() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_CORE_COMMON("Context_Instance.cpp"),
        630, 51, 0) Tutorial::Instance(this);
}

// Linux XP2 RVA 0x290d610
GameCore::Scripting::Manager * Instance::CreateScriptingManager() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_CORE_COMMON("Context_Instance.cpp"),
        636, 51, 0) GameCore::Scripting::Manager;
}

// Linux XP2 RVA 0x290d680
GameCore::WorldBuilder::Manager * Instance::CreateWorldBuilderManager() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_CORE_COMMON("Context_Instance.cpp"),
        642, 51, 0) WorldBuilder::Manager;
}

} // namespace GameCore::Context

namespace GameCore::Context {

// Linux XP2 RVA 0x290c9c0
const GameCore::Game::Capabilities::Manager * Instance::GetCapabilities() const {
    return m_pkCapabilities.get();
}

// Linux XP2 RVA 0x290c9d0
GameCore::Game::Capabilities::Manager * Instance::EditCapabilities() {
    return m_pkCapabilities.get();
}

// Linux XP2 RVA 0x290bbf0
GameCore::Serializer::Result Instance::Write(::Serialization::OStream& saveTo) const {
    saveTo << CurrentVersion_GameCore_Context_Instance;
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
            if (version < 2) {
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
    for (int player = 0; player < 64; ++player)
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
    std::uint64_t loggingEnabled = 1;
    std::uint64_t loggingOptions = 1;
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
            const std::uint64_t allocationSize = messageLength + 1;
            char* event = static_cast<char*>(Platform::Malloc(
                allocationSize,
                C6_SRC_CORE_COMMON("Context_Instance.cpp"),
                0x1df, 3, 0));
            char* fullMessage = static_cast<char*>(Platform::Malloc(
                allocationSize,
                C6_SRC_CORE_COMMON("Context_Instance.cpp"),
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
        C6_SRC_CORE_COMMON("Context_Instance.cpp"),
        624, 51, 0) GameCore::Game::Instance(this);
}

// Linux XP2 RVA 0x290d6f0
GameCore::Cache::Context::Instance * Instance::CreateCacheContext() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_CORE_COMMON("Context_Instance.cpp"),
        648, 51, 0) GameCore::Cache::Context::Instance;
}

} // namespace GameCore::Context

namespace GameCore::Context {
Instance::~Instance() {}
}

namespace GameCore::Context {

const GameCore::Tag::Repository * Instance::GetTags() const {
    return m_pkTags.get();
}

} // namespace GameCore::Context

#ifdef _MSC_VER

namespace GameCore::Context {

Achievements* Instance::EditAchievements() { return m_Achievements.get(); }

} // namespace GameCore::Context
#endif

#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/UnitTests/GameplayDatabaseTests.h"
#include "au/GameCore/Context/DatabaseValidation.cpp.h"

#include <vector>

namespace Testing {

// Database checks register themselves here. The shipped game has none left.
template<class T>
class UnitTest {
public:
    virtual ~UnitTest();
    virtual const char* GetName() const;
    virtual const char* GetFile() const;
    virtual int GetLine() const;
    virtual bool Run(T& subject) const;

    static std::vector<UnitTest*>& GetTests() {
        static std::vector<UnitTest*> ms_Instance;
        return ms_Instance;
    }
};

// The shipped game runs every test directly, without the filter and runner.
template<class T, class Filter, class Runner>
static bool RunTests(T subject, bool, Filter&, Runner&) {
    bool passed = true;
    for (UnitTest<T>* test : UnitTest<T>::GetTests()) passed &= test->Run(subject);
    return passed;
}

template<class T, class Runner>
static bool RunTests(T subject, bool verbose, Runner& run) {
    auto all = [](const UnitTest<T>&) { return true; };
    return RunTests(subject, verbose, all, run);
}

template<class T>
static bool RunTests(T subject, bool verbose) {
    auto run = [](const UnitTest<T>& test, T subject, bool) { return test.Run(subject); };
    return RunTests(subject, verbose, run);
}

} // namespace Testing

namespace GameCore::Context {

// Linux XP2 RVA 0x290c980
bool Instance::ValidateDatabase(Database::IDatabaseConnection1* database) const {
    return Testing::RunTests(GameplayDatabase_t(database), false);
}

} // namespace GameCore::Context
