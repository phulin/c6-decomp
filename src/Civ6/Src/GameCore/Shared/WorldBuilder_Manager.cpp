#include "Civ6/Src/GameCore/Shared/WorldBuilder_Configuration_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_SerializationDatabase.h"
#include "Reconstruction/inc/GameCore/WorldBuilder/Map/Functions.hpp"
#include "Reconstruction/inc/GameCore/WorldBuilder/Mod/Functions.hpp"
#include "Reconstruction/inc/GameCore/WorldBuilder/Player/Functions.hpp"
#include "Reconstruction/inc/GameCore/WorldBuilder/Unit/Functions.hpp"
#include "Reconstruction/inc/GameCore/WorldBuilder/City/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Reconstruction/inc/GameCore/Map/Player/Visibility/Functions.hpp"
#include "Reconstruction/inc/GameCore/WorldBuilder/Rivers/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_City_Serializer.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Map_Serializer.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Serializer.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Remapping.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Serializer.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Unit_Serializer.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/VisibilityUpdates.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ChangedObjectEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangedEntry.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/LinearBlock.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangeHandler.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueEntry.inl"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/CommonData.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/MapSettings.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/MetaData.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Unit_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"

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
