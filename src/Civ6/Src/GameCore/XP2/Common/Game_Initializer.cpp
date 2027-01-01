#include "CivTech/Libs/FileSystem/Common/Path_Builder.h"

#include <memory>

#include <string>

#include <tuple>

#include <vector>

#include "CivTech/Libs/Platform/Common/Platform_String.h"

#include <cstddef>

#include <cstdint>

#include <functional>

#include <sstream>

#include <utility>

#include <EASTL/vector.h>

namespace GameCore::Game {

using LeaderInfoList = std::vector<std::tuple<std::basic_string<char>, std::basic_string<char> >, std::allocator<std::tuple<std::basic_string<char>, std::basic_string<char> > > >;

using LeaderInfo = std::tuple<std::basic_string<char>, std::basic_string<char> >;

} // namespace GameCore::Game

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Map_Generator.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaPreferredLeader.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaTag.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda_XP2.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartEra.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"

#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"

#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "CivTech/Libs/Database/include/Database_Interfaces.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Utility.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaInEra.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Calendar.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_IUtility.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_IErrors.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_IScriptSystem.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ILogging.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_DynamicPropertiesHelpers.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Initializer.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"

#include "Civ6/Src/GameCore/Shared/Random.h"

#include "Civ6/Src/GameCore/Shared/Scripting_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/XP2/UnitTests/UnitTest_Game.h"

#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Serializer.h"

#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/algorithm"

#include "WIP/ASL.Shared/Public/Emu/MSVC/ASL.MSVCXhash2012.h"

#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_map"

#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_set"

#include "CivTech/Libs/FileSystem/Common/Path_Buffer.h"

#include "CivTech/Libs/String/Common/String_Buffer.h"

#include "CivTech/Libs/String/Common/String_Base.h"

#include "CivTech/Libs/Telemetry/src/Telemetry.h"

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"

#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era_XP2.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.h"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.h"

#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"

#include "CivTech/Libs/Platform/Common/Platform_Atomics.h"

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/String/Common/String_Palette.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Types/Types_BlockAllocator.h"

#include "CivTech/Libs/Types/Types_HashTable.h"

#include "CivTech/Libs/Types/Types_List.h"

#include "CivTech/Libs/Types/Types_BitField.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.h"

#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"

#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostName.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentTier.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.h"

#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"

#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"

#include "CivTech/SDKSources/HavokScript/source/lua.h"

#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"

#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

#include <algorithm>

#include <iterator>

namespace Platform {

int strcmp(const char*, const char*);

} // namespace Platform

namespace GameCore::Configuration::Game {

extern const Data::VariantKey Key_StartTurn;

extern const Data::VariantKey Key_StartYear;

} // namespace GameCore::Configuration::Game

namespace GameCore::Game {

static bool ms_bIsGenerating = false;

} // namespace GameCore::Game

namespace Telemetry {

std::uint64_t GetSessionHash();

void PublishEvent(Telemetry::TagData&);

} // namespace Telemetry

namespace GameCore::Game {

using LeaderInfoList = std::vector<std::tuple<std::string, std::string>>;

using LeaderAliasMap = std::MSVC2012::unordered_multimap<
    std::string, std::string, std::MSVC2012::hash<std::string>, std::equal_to<std::string>,
    std::allocator<std::pair<const std::string, std::string>>>;

static bool GetPossibleValuesForPlayer(GameCore::Configuration::Player::Instance& kPlayerConfig,
                                       LeaderInfoList& values);

static bool GetPossibleValuesForPlayer(GameCore::Configuration::Player::Instance&, LeaderInfoList&);

static bool ResolveRandomLeaderForPlayerFromCustomPool(
    unsigned int ePlayer, GameCore::Configuration::Game::Instance& kConfig,
    const LeaderInfoList& all, GameCore::LeaderRandomPoolTypes poolID);

static bool ResolveRandomLeaderForPlayerFromCustomPool(
    unsigned int, GameCore::Configuration::Game::Instance&, const LeaderInfoList&,
    GameCore::LeaderRandomPoolTypes);

static bool PickRandomLeader_DistinctCivilization(
    GameCore::Configuration::Game::Instance& kConfig, const LeaderInfoList& leaders,
    unsigned int& index);

static bool PickRandomLeader_DistinctCivilization(
    GameCore::Configuration::Game::Instance&, const LeaderInfoList&, unsigned int&);

static bool PickRandomLeader_DistinctLeader(
    GameCore::Configuration::Game::Instance& kConfig, const LeaderInfoList& leaders,
    unsigned int& index);

static bool PickRandomLeader_DistinctLeader(
    GameCore::Configuration::Game::Instance&, const LeaderInfoList&, unsigned int&);

static bool PickRandomLeader(const LeaderInfoList& leaders, unsigned int& index);

static bool PickRandomLeader(const LeaderInfoList&, unsigned int&);

// Linux XP2 RVA 0x29f8e50
static const char* GetSlotTypeName(GameCore::SlotStatus eStatus) {
    switch (eStatus) {
    case GameCore::SlotStatus::SS_OPEN: return "Open";
    case GameCore::SlotStatus::SS_COMPUTER: return "AI";
    case GameCore::SlotStatus::SS_CLOSED: return "Closed";
    case GameCore::SlotStatus::SS_TAKEN: return "Human";
    case GameCore::SlotStatus::SS_OBSERVER: return "Observer";
    default: return "Unknown";
    }
}

// Linux XP2 RVA 0x29f8530
static GameCore::PlayerTypes FindMatchingPlayer(
    const GameCore::Configuration::Game::Instance& config,
    const GameCore::Configuration::Player::Instance& source) {
    const auto& participants = config.GetParticipantsIDs();
    for (const auto& id : participants) {
        const auto& playerConfig = config.GetPlayerConfiguration(static_cast<uint>(id));
        if (source.GetCivilizationLevelTypeID() == playerConfig.GetCivilizationLevelTypeID() &&
            source.GetCivilizationTypeID() == playerConfig.GetCivilizationTypeID() &&
            source.GetLeaderTypeID() == playerConfig.GetLeaderTypeID())
            return playerConfig.GetID();
    }
    return static_cast<GameCore::PlayerTypes>(-1);
}

// Linux XP2 RVA 0x29f6e00
static void LogParticipants(const GameCore::Configuration::Game::Instance& kConfig) {
    GameCore::Interfaces::ILogFile1* log = GameCore::Context::Globals::GetLogFile();
    if (!log) return;
    for (const auto& player : kConfig.GetParticipantsIDs()) {
        const auto& slot = kConfig.GetPlayerConfiguration(static_cast<uint>(player));
        log->Message("Player %i: Civilization - %s (%i)  Leader - %s (%i), - Level - %s, SlotStatus - %s",
                     player, slot.GetCivilizationTypeName(false), slot.GetCivilizationTypeID(),
                     slot.GetLeaderTypeName(false), slot.GetLeaderTypeID(),
                     slot.GetCivilizationLevelTypeName(), GetSlotTypeName(slot.GetSlotStatus()));
    }
}

// Linux XP2 RVA 0x29f5390
bool Initializer::ResolveScriptPath(const GameCore::Configuration::Game::Instance& kConfig,
                                    Path::FixedBuffer& szScriptName) {
    const auto & kMapConfig = kConfig.GetMapConfiguration();
    if (kMapConfig.HasScript()) {
        kMapConfig.GetScript(szScriptName.GetBufferWriter(), szScriptName.GetBufferSize());
        auto * pUtil = GameCore::Context::Globals::GetEngineUtility();
        if (pUtil) {
            String::BufferIOPath<260> kOutput;
            if (pUtil->ResolveModPath(szScriptName.c_str(), kOutput)) {
                szScriptName.Assign(kOutput);
            }
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x29f5480
bool Initializer::OpenWorldBuilderMap(const GameCore::Configuration::Game::Instance& kConfig) {
    GameCore::WorldBuilder::Manager& kWorldBuilder = GameCore::WorldBuilder::Manager::GetInstance();
    Database::IDatabaseConnection1* pkDatabase = kWorldBuilder.GetSerializationDatabase();
    if (!pkDatabase) {
        Path::FixedBuffer szScriptName;
        if (ResolveScriptPath(kConfig, szScriptName)) {
            Path::FixedBuffer szExtension;
            Path::GetFileExtension(szScriptName.c_str(), szExtension.GetBufferWriter(), szExtension.GetBufferSize());
            if (szExtension.CompareNoCase(IOPATH(".Civ6Map")) == 0) {
                GameCore::WorldBuilder::SerializationDatabase::ErrorCode eErrorCode;
                pkDatabase = kWorldBuilder.OpenSerializationDatabase(szScriptName.c_str(), &eErrorCode);
            }
        }
    }
    return pkDatabase != nullptr;
}

// Linux XP2 RVA 0x29f55c0
void Initializer::CloseWorldBuilderMap() {
    GameCore::WorldBuilder::Manager::GetInstance().CloseSerializationDatabase();
}

// Linux XP2 RVA 0x29f55d0
int Initializer::GetStartYear(const GameCore::Configuration::Game::Instance& kConfig) {
    int iStartYear;
    if (kConfig.HasStartYear()) {
        iStartYear = kConfig.GetStartYear();
    } else {
        iStartYear = -4000;
        if (kConfig.GetStartEra() != static_cast<GameCore::EraTypes>(-1)) {
        for (auto * kEra : GameCore::Definitions::GetStartEraDefinitions()) {
            if (GameCore::Utilities::MakeHash(kEra->GetEraType()) == static_cast<uint>(kConfig.GetStartEra())) {
                iStartYear = kEra->GetYear();
                break;
            }
        }
        }
    }
    return iStartYear;
}

// Linux XP2 RVA 0x29f5680
int Initializer::GetStartTurn(const GameCore::Configuration::Game::Instance& kConfig) {
    const int iStartYear = GetStartYear(kConfig);
    return GameCore::Game::Calendar::GetTurnFromDate(
        kConfig.GetCalendarType(), iStartYear, 0, kConfig.GetGameSpeedType(), kConfig.GetStartEra());
}

// Linux XP2 RVA 0x29f56d0
void Initializer::ValidateConfiguration(GameCore::Configuration::Game::Instance& kConfig) {
    if (kConfig.GetStartEra() == static_cast<GameCore::EraTypes>(-1)) return;
    const GameCore::Definition::StartEraCollection& kEras =
        GameCore::Definitions::GetStartEraDefinitions();
    if (kEras.Find(static_cast<uint>(kConfig.GetStartEra()))) return;

    if (kEras.GetCount() != 0)
        kConfig.SetStartEra(static_cast<GameCore::EraTypes>(kEras.At(0)->GetEraTypeHash()));
    else
        kConfig.SetStartEra(static_cast<GameCore::EraTypes>(-1));
}

// Linux XP2 RVA 0x29f5750
void Initializer::InitializeGameInstance(GameCore::Game::Instance* pkInstance,
                                         GameCore::Configuration::Game::Instance& kConfig) {
    pkInstance->Initialize();
    ValidateConfiguration(kConfig);
    pkInstance->SetCurrentGameTurn(GetStartTurn(kConfig));
    GameCore::Boost::Manager::Edit().Reset();

    if (pkInstance->GetSyncRandom().GetSeed() == 0)
        pkInstance->GetSyncRandom().Reset(kConfig.GetSyncRandomSeed());

    for (uint uiComponentIndex = 0; uiComponentIndex < pkInstance->GetComponentCount(); ++uiComponentIndex)
        pkInstance->EditComponentByIndex(uiComponentIndex)->InitializeNewGame();
    pkInstance->EditAnalysisManager().Initialize();
    if (GameCore::AI::IsActive()) pkInstance->EditGlobalAi().InitializeAnalyzers();
}

// Linux XP2 RVA 0x29f5830
void Initializer::InitializeAISystems(GameCore::Game::Instance* pkInstance) {
    pkInstance->GetGlobalAi().InitializeAiSystems();

    GameCore::Player::Manager& kPlayerManager = GameCore::Player::Manager::GetInstance();
    for (GameCore::Player::Instance* pkPlayer : kPlayerManager.EditAlive())
        pkPlayer->GetAiControlManager().InitializePostLoad();

    GameCore::Game::DiplomaticRelations& gameDiplomacy = GameCore::Game::DiplomaticRelations::Edit();
    for (GameCore::Player::Instance* pkBarbarianPlayer : kPlayerManager.GetAliveBarbarians()) {
        for (GameCore::Player::Instance* pkPlayer : kPlayerManager.GetWasEverAlive()) {
            if (!pkPlayer->IsBarbarian() && !pkPlayer->IsFreeCities())
                gameDiplomacy.SetAtWar(pkBarbarianPlayer->GetID(), pkPlayer->GetID(),
                                       GameCore::WarTypes::SURPRISE_WAR);
        }
    }
    for (GameCore::Player::Instance* pkFreeCitiesPlayer : kPlayerManager.GetAliveFreeCities()) {
        for (GameCore::Player::Instance* pkPlayer : kPlayerManager.GetWasEverAliveMajors()) {
            if (!pkPlayer->IsFreeCities())
                gameDiplomacy.SetAtWar(pkFreeCitiesPlayer->GetID(), pkPlayer->GetID(),
                                       GameCore::WarTypes::SURPRISE_WAR);
        }
    }
}

// Linux XP2 RVA 0x29f5a20
void Initializer::InitializeVictoryConditions(GameCore::Game::Instance* pkInstance) {
    pkInstance->GetVictoryManager().InitializeGlobalDefeats();
    for (const GameCore::Player::Instance* pkPlayer :
         GameCore::Player::Manager::GetInstance().EditAlive())
        pkInstance->GetVictoryManager().InitializePlayer(pkPlayer);
}

// Linux XP2 RVA 0x29f5aa0
bool Initializer::InitializePlayersFromStartPositions(GameCore::Game::Instance* pkInstance,
                                                       GameCore::Configuration::Game::Instance& kConfig,
                                                       bool bCallScript) {
    bool bSuccess = true;
    if (!GameCore::WorldBuilder::Manager::GetInstance().IsActive()) {
        GameCore::UnitTypes eSettlerType = static_cast<GameCore::UnitTypes>(
            GameCore::Utilities::MakeHash("UNIT_SETTLER"));
        const GameCore::Map::Instance& kMap = GameCore::Map::GetInstance();
        const GameCore::Map::StartPositioner& kStartPositioner = kMap.GetStartPositioner();
        const bool bPredefinedStartPositions = kStartPositioner.GetStartPositions().size() != 0;
        bool bMissingStartingPosition = false;
        for (GameCore::Player::Instance* pkPlayer :
             GameCore::Context::Globals::GetPlayerManager().EditAlive()) {
            if (!pkPlayer->IsBarbarian()) {
                GameCore::PlotCoord kStartPlot = pkPlayer->GetStartingValues().GetLocation();
                if (!kStartPlot.IsValid()) {
                    bool bCheckConfig = false;
                    const GameCore::City::Instance* pkCity = pkPlayer->GetCities().GetCapitalCity();
                    if (pkCity) {
                        pkPlayer->EditStartingValues().SetLocation(*pkPlayer, pkCity->GetLocation());
                    } else if (pkPlayer->GetUnits().GetCount() != 0) {
                        const GameCore::Unit::Instance* pkUnit = pkPlayer->GetUnits().Find(eSettlerType);
                        if (!pkUnit) {
                            auto itr = pkPlayer->EditUnits().Begin();
                            if (itr != pkPlayer->EditUnits().End()) pkUnit = &*itr;
                        }
                        if (pkUnit)
                            pkPlayer->EditStartingValues().SetLocation(*pkPlayer, pkUnit->GetLocation());
                        else
                            bCheckConfig = true;
                    } else {
                        bCheckConfig = true;
                    }

                    if (bCheckConfig) {
                        const GameCore::Configuration::Player::Instance& kPlayerConfig =
                            kConfig.GetPlayerConfiguration(static_cast<uint>(pkPlayer->GetID()));
                        GameCore::PlotCoord kConfigStartingLocation = kPlayerConfig.GetStartingPosition();
                        if (kConfigStartingLocation.IsValid() && GameCore::Map::GetInstance().GetPlot(kConfigStartingLocation)) {
                            pkPlayer->EditStartingValues().SetLocation(*pkPlayer, kConfigStartingLocation);
                        } else {
                            int iStartPos = -1;
                            int iStartPositionCount =
                                kStartPositioner.GetStartPositionCount(kPlayerConfig.GetLeaderTypeID());
                            if (iStartPositionCount > 0) {
                                const int iStartPositionIndex = iStartPositionCount == 1 ? 0 :
                                    static_cast<int>(GameCore::Game::GetInstance().GetRandNum(
                                        static_cast<unsigned short>(iStartPositionCount), "Leader Start Position"));
                                iStartPos = kStartPositioner.GetStartPositionByIndex(
                                    iStartPositionIndex, kPlayerConfig.GetLeaderTypeID());
                            }
                            if (iStartPos == -1) {
                                iStartPositionCount =
                                    kStartPositioner.GetStartPositionCount(kPlayerConfig.GetCivilizationTypeID());
                                if (iStartPositionCount > 0) {
                                    const int iStartPositionIndex = iStartPositionCount == 1 ? 0 :
                                        static_cast<int>(GameCore::Game::GetInstance().GetRandNum(
                                            static_cast<unsigned short>(iStartPositionCount), "Civ Start Position"));
                                    iStartPos = kStartPositioner.GetStartPositionByIndex(
                                        iStartPositionIndex, kPlayerConfig.GetCivilizationTypeID());
                                }
                            }
                            bool bAllowedToHaveNoStartPostion = false;
                            if (iStartPos == -1) {
                                if (pkPlayer->IsFreeCities()) {
                                    bAllowedToHaveNoStartPostion = true;
                                } else {
                                    GameCore::Map::StartPosInfo kInfo = pkPlayer->IsMajor()
                                        ? GameCore::Map::StartPosInfo::RandomMajor()
                                        : GameCore::Map::StartPosInfo::RandomMinor();
                                    iStartPositionCount = kStartPositioner.GetStartPositionCount(kInfo);
                                    if (iStartPositionCount > 0) {
                                        const int iStartPositionIndex = iStartPositionCount == 1 ? 0 :
                                            static_cast<int>(GameCore::Game::GetInstance().GetRandNum(
                                                static_cast<unsigned short>(iStartPositionCount), "Civ Type Start Position"));
                                        iStartPos = kStartPositioner.GetStartPositionByIndex(iStartPositionIndex, kInfo);
                                    }
                                }
                            }

                            if (!bAllowedToHaveNoStartPostion) {
                                if (kMap.IsPlot(static_cast<unsigned int>(iStartPos))) {
                                    pkPlayer->EditStartingValues().SetLocation(*pkPlayer, kMap.GetPlotXY(iStartPos));
                                } else {
                                    bMissingStartingPosition = true;
                                    GameCore::Interfaces::ILogFile1* log = GameCore::Context::Globals::GetLogFile();
                                    if (log) log->Message("Player %i lacks a starting location", pkPlayer->GetID());
                                }
                            }
                        }
                    }
                }
            }
        }

        if (bMissingStartingPosition && bCallScript) {
            if (!bPredefinedStartPositions) {
                GameCore::Map::Generator kGenerator(IOPATH("SetDefaultAssignedStartingPlots.lua"));
                bSuccess = kGenerator.AssignStartingPositions();
            } else {
                GameCore::Interfaces::ILogFile1* log = GameCore::Context::Globals::GetLogFile();
                if (log) log->Message("There are predefined start positions for some players but not all players. Players without start positions will be removed.");
            }
        }

        for (GameCore::Player::Instance* pkPlayer :
             GameCore::Context::Globals::GetPlayerManager().GetAlive()) {
            if (pkPlayer->IsBarbarian() || pkPlayer->IsFreeCities()) continue;
            const GameCore::PlotCoord kStartPlot = pkPlayer->GetStartingValues().GetLocation();
            if (!kStartPlot.IsValid()) bSuccess = false;
        }
        if (bSuccess) {
            for (GameCore::Player::Instance* pkPlayer :
                 GameCore::Context::Globals::GetPlayerManager().EditAlive()) {
                if (!pkPlayer->IsBarbarian() && !pkPlayer->IsFreeCities()) {
                    GameCore::Player::Initializer::InitializeStartingState(pkPlayer, kConfig);
                    continue;
                }
                const GameCore::EraTypes eEra = pkPlayer->GetEra();
                if (eEra != static_cast<GameCore::EraTypes>(-1)) {
                    const GameCore::Definition::Era* pkEra =
                        GameCore::Definitions::GetEraDefinitions().At(static_cast<uint>(eEra));
                    GameCore::Definitions::GetStartEraDefinitions().At(static_cast<uint>(eEra));
                    if (pkEra->GetChronologyIndex() <= 1) continue;
                    pkPlayer->EditTechs().SetAllTechsByPreviousEra(eEra);
                    pkPlayer->EditCulture().SetAllCivicsByPreviousEra(eEra);
                }
            }

            GameCore::Context::Globals::GetGame()->GetGlobalAi().InitializeFromStartPositions();
            InitializeTeams(pkInstance);
        }
    }
    return bSuccess;
}

// Linux XP2 RVA 0x29f60c0
void Initializer::InitializeTeams(GameCore::Game::Instance*) {
    struct PlayerPair {
        GameCore::PlayerTypes first;
        GameCore::PlayerTypes second;
    };

    eastl::vector<PlayerPair, eastl::allocator> aTeammates;
    for (GameCore::Player::Instance* pkPlayer :
         GameCore::Context::Globals::GetPlayerManager().GetAlive()) {
        const GameCore::Configuration::Player::Instance& playerConfig = pkPlayer->GetConfiguration();
        const GameCore::TeamTypes eOuterLoopPlayerTeam = playerConfig.GetTeam();
        if (eOuterLoopPlayerTeam == static_cast<GameCore::TeamTypes>(-1)) continue;

        for (GameCore::Player::Instance* pkInnerLoopPlayer :
             GameCore::Context::Globals::GetPlayerManager().GetAlive()) {
            const GameCore::Configuration::Player::Instance& innerLoopPlayerConfig =
                pkInnerLoopPlayer->GetConfiguration();
            const GameCore::TeamTypes eInnerLoopPlayerTeam = innerLoopPlayerConfig.GetTeam();
            if (eInnerLoopPlayerTeam == eOuterLoopPlayerTeam && pkPlayer->GetID() < pkInnerLoopPlayer->GetID()) {
                PlayerPair kPair = {pkPlayer->GetID(), pkInnerLoopPlayer->GetID()};
                aTeammates.push_back(kPair);
            }
        }
    }
    for (PlayerPair kPair : aTeammates) PlaceOnSameTeam(kPair.first, kPair.second);
}

// Linux XP2 RVA 0x29f6380
bool Initializer::InitializeNewGame(GameCore::Game::Instance* pkInstance,
                                    GameCore::Configuration::Game::Instance& kConfig,
                                    GameCore::Interfaces::IErrorResults1* pkResults) {
    GameCore::Game::ms_bIsGenerating = true;
    if (GameCore::WorldBuilder::Manager::GetInstance().IsActive())
        kConfig.EditMapConfiguration().SetWorldBuilder(true);

    InitializeGameInstance(pkInstance, kConfig);
    InitializePlayers(pkInstance, kConfig);
    if (!GameCore::WorldBuilder::Manager::GetInstance().IsActive()) {
        InitializeAISystems(pkInstance);
        InitializePlayerHistoricalAgendas();
        InitializePlayerRandomAgendas(kConfig);
    }

    GameCore::Map::Instance& map = pkInstance->GetMap();
    GameCore::Map::InitializationParameters mapParameters(
        0, 0, 90, -90, true, false, GameCore::MapSizeTypes::NO_MAPSIZE);
    const GameCore::Configuration::Map::Instance& mapConfig = kConfig.GetMapConfiguration();
    bool result = false;
    const bool previousVisibilityState =
        GameCore::Context::Globals::EditPlayerVisibility().DisableVisibilityUpdateMessages(true);

    Path::FixedBuffer scriptPath;
    if (ResolveScriptPath(kConfig, scriptPath)) {
        Path::FixedBuffer extension;
        Path::GetFileExtension(scriptPath.c_str(), extension.GetBufferWriter(), extension.GetBufferSize());
        if (extension.CompareNoCase(IOPATH(".lua")) == 0) {
            GameCore::Map::Generator generator(scriptPath.c_str());
            if (GameCore::WorldBuilder::Manager::GetInstance().IsActive())
                mapParameters.m_bWrapX =
                    GameCore::Configuration::Map::GetInstance().GetMapWorldWrap();
            generator.GetMapInitData(mapParameters, mapConfig.GetMapSize());
            GameCore::Map::Generator::GetRandom().Reset(mapConfig.GetRandomSeed());
            map.Initialize(mapParameters);
            GameCore::Context::Globals::EditPlayerVisibility().DisableVisibilityUpdateMessages(true);
            result = generator.GenerateRandomMap();
            if (!result && pkResults)
                pkResults->Add(GameCore::Error::Level::ERROR,
                               GameCore::Error::Cause::SCRIPT_PROCESSING,
                               "GenerateRandomMap failed");
            if (result) {
                pkInstance->GetSignals().OnMapGenerationComplete.Dispatch(
                    GameCore::Configuration::MapSourceTypes::SCRIPT);
                result = InitializePlayersFromStartPositions(pkInstance, kConfig, false);
                if (!result && pkResults)
                    pkResults->Add(GameCore::Error::Level::ERROR,
                                   GameCore::Error::Cause::SCRIPT_PROCESSING,
                                   "InitializePlayersFromStartPositions failed");
            }
        } else if (extension.CompareNoCase(IOPATH(".Civ6Map")) == 0) {
            if (OpenWorldBuilderMap(kConfig)) {
                auto& worldBuilder = GameCore::WorldBuilder::Manager::GetInstance();
                worldBuilder.ResolvePlayerRemapping(kConfig);
                worldBuilder.ReadRequiredConfigurationFromSerializationDatabase(kConfig);
                worldBuilder.ReadGameStateFromSerializationDatabase();
                pkInstance->GetSignals().OnMapGenerationComplete.Dispatch(
                    GameCore::Configuration::MapSourceTypes::WORLD_BUILDER);
                GameCore::Context::Globals::EditPlayerVisibility().DisableVisibilityUpdateMessages(true);
                result = InitializePlayersFromStartPositions(pkInstance, kConfig, true);
                if (result) {
                    Path::FixedBuffer directory;
                    Path::FixedBuffer title;
                    Path::FixedBuffer luaPath;
                    Path::GetFilePath(scriptPath.c_str(), directory.GetBufferWriter(), directory.GetBufferSize());
                    Path::GetFileTitle(scriptPath.c_str(), title.GetBufferWriter(), title.GetBufferSize());
                    title += IOPATH(".lua");
                    Path::Concat(directory.c_str(), title.c_str(), luaPath.GetBufferWriter(), luaPath.GetBufferSize());
                    GameCore::Scripting::Manager::GetInstance().LoadState(luaPath.c_str(), false, false);
                } else if (pkResults) {
                    pkResults->Add(GameCore::Error::Level::ERROR,
                                   GameCore::Error::Cause::SCRIPT_PROCESSING,
                                   "InitializePlayersFromStartPositions failed");
                }
            } else {
                String::Buffer<260, String::ASCII> printablePath;
                printablePath.TranslateFrom<String::IOPathEncoding>(scriptPath.c_str());
                GameCore::Interfaces::ILogFile1* log = GameCore::Context::Globals::GetLogFile();
                if (log)
                    log->Message("Unable to open map file %s", printablePath.c_str());
                if (pkResults) {
                    const auto entry = pkResults->Add(GameCore::Error::Level::ERROR,
                                                      GameCore::Error::Cause::FILE_OPENING,
                                                      "Unable to open map file %s", printablePath.c_str());
                    // XP2 passes the path directly as the format string. It assumes no format specifiers.
                    pkResults->AddTo(entry, GameCore::Error::Param::FILE, printablePath.c_str());
                }
            }
        }
    }

    if (result) {
        GameCore::Scripting::Manager::GetInstance().LoadGameplayScripts();
        if (!GameCore::WorldBuilder::Manager::GetInstance().IsActive())
            InitializeVictoryConditions(pkInstance);
        if (!GameCore::WorldBuilder::Manager::GetInstance().IsActive()) {
            GameCore::Lua::Utility::SendLuaEvent(GameCore::Context::Globals::GetScriptSystem(),
                                                  GameCore::Interfaces::IScriptSystem1::EventTarget::GAMECORE,
                                                  "NewGameInitialized", nullptr);
            GameCore::Context::Globals::GetGame()->GetSignals().OnGameStarted.Dispatch();
            Telemetry::TagData event(4);
            event.SetTelemetryEventType("GameCore");
            event.SetTelemetryEventName("GameStartItems");
            const auto& gameConfig = *GameCore::Context::Globals::GetConfiguration();
            event.Add("Session", Telemetry::GetSessionHash());
            event.Add("Realism", static_cast<std::int64_t>(gameConfig.GetRealism()));
            Telemetry::PublishEvent(event);
        }
    }

    CloseWorldBuilderMap();
    GameCore::UnitTest::Game::TestSetup(pkInstance);
    GameCore::UnitTest::Game::TestClassSizes();
    GameCore::UnitTest::Game::TestCleanUp();
    GameCore::Context::Globals::EditPlayerVisibility().DisableVisibilityUpdateMessages(previousVisibilityState);
    GameCore::Game::ms_bIsGenerating = false;
    return result;
}

// Linux XP2 RVA 0x29f6df0
bool Initializer::IsGenerating() {
    return GameCore::Game::ms_bIsGenerating;
}

// Linux XP2 RVA 0x29f6bb0
void Initializer::InitializePlayers(GameCore::Game::Instance* pkInstance,
                                    GameCore::Configuration::Game::Instance& kConfig) {
    if (GameCore::Interfaces::ILogFile1* log = GameCore::Context::Globals::GetLogFile()) {
        log->Message("Initializing player from config:");
        LogParticipants(kConfig);
    }
#ifdef _MSC_VER
    // The 2024 version takes the signals and players from the game being initialized.
    auto& playerInitialized = pkInstance->GetSignals().OnPlayerInitialized;
#else
    auto& playerInitialized = GameCore::Context::Globals::GetGame()->GetSignals().OnPlayerInitialized;
#endif
    GameCore::Player::Manager& kPlayerManger = pkInstance->GetPlayerManager();
    for (const GameCore::Configuration::Player::Instance& kPlayerConfig : kConfig.GetPlayers()) {
        if (kPlayerConfig.IsParticipant()) InitializePlayer(kConfig, kPlayerConfig);
    }
    pkInstance->GetGlobalAi().WaitForJobs();
    for (const GameCore::Configuration::Player::Instance& kPlayerConfig : kConfig.GetPlayers()) {
#ifdef _MSC_VER
        if (kPlayerConfig.IsParticipant() && kPlayerManger.IsValid(kPlayerConfig.GetID())) {
            GameCore::Player::Manager& playerManager = kPlayerManger;
#else
        if (kPlayerConfig.IsParticipant() &&
            GameCore::Player::Manager::GetInstance().IsValid(kPlayerConfig.GetID())) {
            GameCore::Player::Manager& playerManager = GameCore::Player::Manager::GetInstance();
#endif
            playerInitialized.Dispatch(&playerManager.GetPlayer(kPlayerConfig.GetID()));
        }
    }
    kPlayerManger.InitializeLists();
    pkInstance->InitializeLocalPlayer();
}

// Linux XP2 RVA 0x29f6f20
void Initializer::InitializePlayer(const GameCore::Configuration::Game::Instance& kConfig,
                                   const GameCore::Configuration::Player::Instance& kPlayerConfig) {
    GameCore::Utilities::MakeHash("CIVILIZATION_FREE_CITIES");
    if (!kPlayerConfig.IsParticipant()) return;
    if (kPlayerConfig.GetCivilizationTypeID() == static_cast<GameCore::CivilizationTypes>(-1)) return;
    if (kPlayerConfig.GetCivilizationTypeID() == static_cast<GameCore::CivilizationTypes>(0)) return;
    if (kPlayerConfig.GetLeaderTypeID() == static_cast<GameCore::LeaderTypes>(-1) ||
        kPlayerConfig.GetLeaderTypeID() == static_cast<GameCore::LeaderTypes>(0)) {
        if (kPlayerConfig.IsMajor()) return;
    }

    GameCore::Player::InitializationParameters kParams;
    kParams.m_ePlayer = kPlayerConfig.GetID();
    kParams.m_bIsCandidate = kPlayerConfig.GetSlotStatus() == GameCore::SlotStatus::SS_CANDIDATE_COMPUTER;
    const GameCore::Definition::Difficulty* difficultyDef =
        GameCore::Definitions::GetDifficultyDefinitions().Find(
            static_cast<uint>(kPlayerConfig.GetHandicapTypeID()));
    if (!difficultyDef) {
        difficultyDef = GameCore::Definitions::GetDifficultyDefinitions().Find(
            static_cast<uint>(kConfig.GetHandicapType()));
    }
    kParams.m_eHandicap = difficultyDef ?
        static_cast<GameCore::HandicapTypes>(difficultyDef->GetCollectionIndex()) :
        static_cast<GameCore::HandicapTypes>(-1);

    GameCore::Player::Manager::GetInstance().InitializePlayer(kParams);
    GameCore::Player::Instance& kPlayer =
        GameCore::Player::Manager::GetInstance().GetPlayer(kPlayerConfig.GetID());
    if (!kPlayer.IsInitialized()) return;

    kPlayer.InitializeListeners();
    GameCore::EraTypes eEra = kPlayerConfig.GetStartingEraTypeID();
    if (eEra == static_cast<GameCore::EraTypes>(-1) ||
        eEra == static_cast<GameCore::EraTypes>(0)) eEra = kConfig.GetStartEra();
    kPlayer.EditEras().SetStartingEra(eEra);
    kPlayer.InitializeAiSystems();
    kPlayer.InitializeCivilization();
    if (GameCore::WorldBuilder::Manager::GetInstance().IsActive()) return;
    if (kPlayer.IsBarbarian()) {
        GameCore::Barbarian::Manager::Edit().InitializePlayer(&kPlayer);
    } else if (kPlayer.IsFreeCities()) {
        GameCore::FreeCities::Manager::Edit().InitializePlayer(&kPlayer);
    }
}

// Linux XP2 RVA 0x29f6d10
void Initializer::InitializePlayerHistoricalAgendas() {
    for (GameCore::Player::Instance* const& pkPlayer : GameCore::Player::Manager::GetInstance().EditAliveMajors()) {
        const GameCore::AgendaTypes eAgenda = GameCore::AI::GlobalAi::GetHistoricalAgenda(pkPlayer);
        if (eAgenda != static_cast<GameCore::AgendaTypes>(-1))
            pkPlayer->AddAgenda(eAgenda, static_cast<GameCore::DiplomaticVisibilityTypes>(0));
    }
}

// Linux XP2 RVA 0x29f6d70
void Initializer::InitializePlayerRandomAgendas(const GameCore::Configuration::Game::Instance& kConfig) {
    const GameCore::EraTypes eStartEra = kConfig.GetStartEra();
    const GameCore::Definition::Era* pkStartEra = GameCore::Definitions::GetEraDefinitions().Find(static_cast<uint>(eStartEra));
    const int iStartEraChronology = pkStartEra->GetChronologyIndex();
    const GameCore::Definition::EraCollection& kAllEras = GameCore::Definitions::GetEraDefinitions();
    for (GameCore::Definition::Era* const& eraDefinition : kAllEras) {
        if (eraDefinition->GetChronologyIndex() <= iStartEraChronology)
            InitializePlayerRandomAgendasForEra(
                static_cast<GameCore::EraTypes>(eraDefinition->GetCollectionIndex()));
    }
}

// Linux XP2 RVA 0x29f70f0
void Initializer::InitializePlayerRandomAgendasForEra(GameCore::EraTypes eEra) {
    int numRandomAgendas = 0;
    for (auto* const& agenda : GameCore::Definitions::GetRandomAgendaInEraDefinitions()) {
        if (agenda->GetEraReference()->GetCollectionIndex() != static_cast<uint>(eEra)) continue;
        numRandomAgendas = static_cast<int>(agenda->GetNumAgendas());
        InitializePlayerRandomAgendas(numRandomAgendas, agenda->GetAgendaTagCollection(),
            static_cast<GameCore::DiplomaticVisibilityTypes>(
                agenda->GetVisibilityReference()->GetCollectionIndex()),
            static_cast<GameCore::PlayerTypes>(-1));
    }
}

// Linux XP2 RVA 0x29f7180
void Initializer::InitializePlayerRandomAgendas(
    int numNewAgendas,
    const GameCore::Definition::AgendaTagReferenceCollection& tags,
    GameCore::DiplomaticVisibilityTypes visibility,
    GameCore::PlayerTypes ePlayer) {
    if (GameCore::WorldBuilder::Manager::GetInstance().IsActive()) return;
    if (numNewAgendas <= 0) return;

    using AgendaIndexList = GameCore::IndexList<int, GameCore::Definition::AgendaCollection,
        &GameCore::Definitions::GetAgendaDefinitions, void>;
    GameCore::Player::Manager& kPlayerManager = GameCore::Player::Manager::GetInstance();
    AgendaIndexList assignedAgendas;
    assignedAgendas.Initialize(0);
    for (GameCore::Player::Instance* const& major : kPlayerManager.GetWasEverAliveMajors()) {
        for (const GameCore::AgendaTypes agendaType : major->GetAgendas()) {
            if (agendaType != static_cast<GameCore::AgendaTypes>(-1))
                ++assignedAgendas[static_cast<int>(agendaType)];
        }
    }

    GameCore::Utilities::WeightedVector<int, 1> possibleAgendas;
    using WeightedElement = std::iterator_traits<decltype(possibleAgendas.begin())>::value_type;
    possibleAgendas.reserve(GameCore::Definitions::GetRandomAgendaDefinitions().GetCount());
    GameCore::Game::Instance* pGame = GameCore::Context::Globals::GetGame();
    GameCore::Random::RandomNumberDelegate fcn =
        fastdelegate::MakeDelegate(pGame, &GameCore::Game::Instance::GetRandNum);
    for (const GameCore::Definition::AgendaTag* const& agendaTag : tags) {
        for (const GameCore::Definition::Agenda* const& agenda : agendaTag->GetRandomAgendaCollection()) {
            bool addAgenda = true;
            for (const GameCore::Definition::RandomAgenda* const& randomAgenda :
                 agenda->GetRandomAgendaCollection()) {
                if (randomAgenda->GetGameLimit() >= 0 &&
                    assignedAgendas[static_cast<int>(agenda->GetCollectionIndex())] >= randomAgenda->GetGameLimit())
                    addAgenda = false;
                if (randomAgenda->GetGameLimit() < 0 &&
                    assignedAgendas[static_cast<int>(agenda->GetCollectionIndex())] >= 2)
                    addAgenda = false;

                const auto startEra = GameCore::Types::GetIndex(
                    GameCore::Context::Globals::GetConfiguration()->GetStartEra());
                const auto* pStartEra =
                    GameCore::Definitions::GetStartEraDefinitions().At(static_cast<uint>(startEra));
                if (pStartEra && pStartEra->IsObsoleteReligion()) {
                    const GameCore::Definition::RandomAgenda_XP2* const pRandomAgendaXP2 =
                        GameCore::Definitions::GetRandomAgenda_XP2Definitions().Find(
                            randomAgenda->GetAgendaTypeHash());
                    if (pRandomAgendaXP2 && pRandomAgendaXP2->IsRequiresReligion())
                        addAgenda = false;
                }
            }
            if (addAgenda)
                possibleAgendas.push_back(static_cast<int>(agenda->GetCollectionIndex()), 1);
        }
    }

    for (GameCore::Player::Instance* const& major : kPlayerManager.EditAliveMajors()) {
        if (ePlayer != static_cast<GameCore::PlayerTypes>(-1) && major->GetID() != ePlayer) continue;

        const GameCore::LeaderTypes leader = GameCore::AI::GlobalAi::GetLeaderType(major);
        AgendaIndexList originalWeights(0);
        if (leader != static_cast<GameCore::LeaderTypes>(-1)) {
            const auto& pLeader = GameCore::Definitions::GetLeaderDefinitions().At(static_cast<uint>(leader));
            int totalBias = 0;
            int currentBias = 0;
            for (const GameCore::Definition::AgendaPreferredLeader* const& preferredAgenda :
                 pLeader->GetPreferredAgendaCollection()) {
                if (!preferredAgenda) continue;
                const auto preferredAgendaType = static_cast<GameCore::AgendaTypes>(
                    preferredAgenda->GetRandomAgendaReference()->GetAgendaReference()->GetCollectionIndex());
                auto weightedAgenda = std::find_if(possibleAgendas.begin(), possibleAgendas.end(),
                    [preferredAgendaType](const WeightedElement& possibleAgenda) {
                        return possibleAgenda.m_Element == static_cast<int>(preferredAgendaType);
                    });
                if (weightedAgenda != possibleAgendas.end()) {
                    totalBias += preferredAgenda->GetPercentageChance();
                    currentBias += weightedAgenda->m_iWeight;
                }
            }

            const GameCore::AI::GrandStrategic& strategicAi = major->GetGrandStrategicAI();
            for (const auto& possibleAgenda : possibleAgendas) {
                const int preference = strategicAi.GetAgendaPreference(
                    static_cast<GameCore::AgendaTypes>(possibleAgenda.m_Element));
                if (preference > 0) {
                    totalBias += preference;
                    currentBias += preference;
                }
            }

            if (totalBias >= 100) {
                GameCore::Utilities::WeightedVector<int, 1> favoredAgendas;
                favoredAgendas.reserve(GameCore::Definitions::GetRandomAgendaDefinitions().GetCount());
                for (const GameCore::Definition::AgendaPreferredLeader* const& preferredAgenda :
                     pLeader->GetPreferredAgendaCollection()) {
                    if (!preferredAgenda) continue;
                    const auto preferredAgendaType = static_cast<GameCore::AgendaTypes>(
                        preferredAgenda->GetRandomAgendaReference()->GetAgendaReference()->GetCollectionIndex());
                    auto weightedAgenda = std::find_if(possibleAgendas.begin(), possibleAgendas.end(),
                        [preferredAgendaType](const WeightedElement& possibleAgenda) {
                            return possibleAgenda.m_Element == static_cast<int>(preferredAgendaType);
                        });
                    if (weightedAgenda != possibleAgendas.end()) {
                        favoredAgendas.push_back(
                            static_cast<int>(preferredAgenda->GetRandomAgendaReference()->GetCollectionIndex()),
                            preferredAgenda->GetPercentageChance());
                    }
                }

                for (const auto& possibleAgenda : possibleAgendas) {
                    const int preference = strategicAi.GetAgendaPreference(
                        static_cast<GameCore::AgendaTypes>(possibleAgenda.m_Element));
                    if (preference <= 0) continue;
                    const GameCore::Definition::Agenda* const pAgenda =
                        GameCore::Definitions::GetAgendaDefinitions().At(
                            static_cast<uint>(possibleAgenda.m_Element));
                    for (const GameCore::Definition::RandomAgenda* const& randomAgenda :
                         pAgenda->GetRandomAgendaCollection()) {
                        favoredAgendas.push_back(static_cast<int>(randomAgenda->GetCollectionIndex()), preference);
                    }
                }

                for (int i = 0; i < numNewAgendas; ++i) {
                    int randomNum = favoredAgendas.ChooseByWeight(&fcn, "Choose random agenda");
                    int randomAttempts = 0;
                    while (++randomAttempts < 5 &&
                           !major->IsAgendaAllowed(static_cast<GameCore::AgendaTypes>(randomNum))) {
                        randomNum = favoredAgendas.ChooseByWeight(&fcn, "Choose random agenda");
                    }

                    const auto& pRandomAgenda =
                        GameCore::Definitions::GetRandomAgendaDefinitions().At(static_cast<uint>(randomNum));
                    const GameCore::Definition::Agenda* const pAgenda = pRandomAgenda->GetAgendaReference();
                    const auto agenda = static_cast<GameCore::AgendaTypes>(pAgenda->GetCollectionIndex());
                    if (major->AddAgenda(agenda, visibility)) {
                        ++assignedAgendas[static_cast<int>(pRandomAgenda->GetCollectionIndex())];
                        if (pRandomAgenda->GetGameLimit() >= 0 &&
                            assignedAgendas[static_cast<int>(pRandomAgenda->GetCollectionIndex())] >=
                                pRandomAgenda->GetGameLimit()) {
                            for (auto& possibleAgenda : possibleAgendas) {
                                if (possibleAgenda.m_Element == randomNum) {
                                    possibleAgenda.m_iWeight = 0;
                                    break;
                                }
                            }
                        }
                    } else {
                        for (auto& possibleAgenda : possibleAgendas) {
                            if (possibleAgenda.m_iWeight <= 0) continue;
                            const auto& pFallbackAgenda =
                                GameCore::Definitions::GetRandomAgendaDefinitions().At(
                                    static_cast<uint>(possibleAgenda.m_Element));
                            const GameCore::Definition::Agenda* const pFallback =
                                pFallbackAgenda->GetAgendaReference();
                            const auto agenda = static_cast<GameCore::AgendaTypes>(pFallback->GetCollectionIndex());
                            if (!major->AddAgenda(agenda, visibility)) continue;
                            ++assignedAgendas[static_cast<int>(pFallbackAgenda->GetCollectionIndex())];
                            if (pFallbackAgenda->GetGameLimit() >= 0 &&
                                assignedAgendas[static_cast<int>(pFallbackAgenda->GetCollectionIndex())] >=
                                    pFallbackAgenda->GetGameLimit()) {
                                for (auto& item : possibleAgendas) {
                                    if (item.m_Element == randomNum) {
                                        item.m_iWeight = 0;
                                        break;
                                    }
                                }
                            }
                            break;
                        }
                    }
                }
                return;
            }

            const int currentTotalWeight = possibleAgendas.GetTotalWeight();
            const GameCore::FixedPoint xScaledBias(
                totalBias * (currentTotalWeight - currentBias) / (100 - totalBias));
            for (const GameCore::Definition::AgendaPreferredLeader* const& preferredAgenda :
                 pLeader->GetPreferredAgendaCollection()) {
                if (!preferredAgenda) continue;
                const auto preferredAgendaType = static_cast<GameCore::AgendaTypes>(
                    preferredAgenda->GetRandomAgendaReference()->GetAgendaReference()->GetCollectionIndex());
                auto weightedAgenda = std::find_if(possibleAgendas.begin(), possibleAgendas.end(),
                    [preferredAgendaType](const WeightedElement& possibleAgenda) {
                        return possibleAgenda.m_Element == static_cast<int>(preferredAgendaType);
                    });
                if (weightedAgenda == possibleAgendas.end()) continue;
                const auto& randomAgendaRef = preferredAgenda->GetRandomAgendaReference();
                if (!randomAgendaRef) continue;
                if (randomAgendaRef->GetGameLimit() >= 0 &&
                    assignedAgendas[static_cast<int>(preferredAgendaType)] >= randomAgendaRef->GetGameLimit())
                    continue;
                if (preferredAgenda->GetPercentageChance() > 0) {
                    const int currentChance = weightedAgenda->m_iWeight;
                    const GameCore::FixedPoint desiredChance(preferredAgenda->GetPercentageChance());
                    const GameCore::FixedPoint desiredWeight =
                        desiredChance * GameCore::FixedPoint(currentTotalWeight - currentBias) /
                        GameCore::FixedPoint(100 - totalBias);
                    if (desiredWeight > GameCore::FixedPoint(1)) {
                        originalWeights[static_cast<int>(preferredAgendaType)] = currentChance;
                        weightedAgenda->m_iWeight = desiredWeight.AsInt();
                    }
                }
            }

            for (const auto& possibleAgenda : possibleAgendas) {
                const GameCore::FixedPoint favor(strategicAi.GetAgendaPreference(
                    static_cast<GameCore::AgendaTypes>(possibleAgenda.m_Element)));
                if (favor > GameCore::FixedPoint(0)) {
                    const GameCore::Definition::Agenda* const pAgenda =
                        GameCore::Definitions::GetAgendaDefinitions().At(static_cast<uint>(possibleAgenda.m_Element));
                    for (const GameCore::Definition::RandomAgenda* const& randomAgenda :
                         pAgenda->GetRandomAgendaCollection()) {
                        auto weightedRandomAgenda = std::find_if(possibleAgendas.begin(), possibleAgendas.end(),
                            [&randomAgenda](const WeightedElement& possibleRandomAgenda) {
                                return possibleRandomAgenda.m_Element ==
                                    static_cast<int>(randomAgenda->GetCollectionIndex());
                            });
                        if (weightedRandomAgenda != possibleAgendas.end()) {
                            const int currentChance = weightedRandomAgenda->m_iWeight;
                            const GameCore::FixedPoint desiredWeight = favor *
                                (xScaledBias + GameCore::FixedPoint(currentTotalWeight) -
                                 GameCore::FixedPoint(currentBias));
                            if (originalWeights[static_cast<int>(randomAgenda->GetCollectionIndex())] == 0) {
                                originalWeights[static_cast<int>(randomAgenda->GetCollectionIndex())] = currentChance;
                                weightedRandomAgenda->m_iWeight = desiredWeight.AsInt();
                            } else {
                                weightedRandomAgenda->m_iWeight += desiredWeight.AsInt();
                            }
                        }
                    }
                }
            }
        }

        for (int i = 0; i < numNewAgendas; ++i) {
            if (possibleAgendas.GetTotalWeight() <= 0) continue;
            int randomNum = possibleAgendas.ChooseByWeight(&fcn, "Choose random agenda");
            int randomAttempts = 0;
            while (++randomAttempts < 5 &&
                   !major->IsAgendaAllowed(static_cast<GameCore::AgendaTypes>(randomNum))) {
                randomNum = possibleAgendas.ChooseByWeight(&fcn, "Choose random agenda");
            }
            if (major->AddAgenda(static_cast<GameCore::AgendaTypes>(randomNum), visibility)) {
                ++assignedAgendas[randomNum];
                const GameCore::Definition::Agenda* const pAgenda =
                    GameCore::Definitions::GetAgendaDefinitions().At(static_cast<uint>(randomNum));
                for (const GameCore::Definition::RandomAgenda* const& randomAgenda :
                     pAgenda->GetRandomAgendaCollection()) {
                    if (randomAgenda->GetGameLimit() >= 0 &&
                        assignedAgendas[randomNum] >= randomAgenda->GetGameLimit()) {
                        for (auto& possibleAgenda : possibleAgendas) {
                            if (possibleAgenda.m_Element == randomNum) {
                                possibleAgenda.m_iWeight = 0;
                                break;
                            }
                        }
                    }
                }
            } else {
                for (auto& possibleAgenda : possibleAgendas) {
                    if (possibleAgenda.m_iWeight <= 0) continue;
                    const auto& pFallbackAgenda =
                        GameCore::Definitions::GetRandomAgendaDefinitions().At(
                            static_cast<uint>(possibleAgenda.m_Element));
                    const GameCore::Definition::Agenda* const pFallback = pFallbackAgenda->GetAgendaReference();
                    const auto agenda = static_cast<GameCore::AgendaTypes>(pFallback->GetCollectionIndex());
                    if (!major->AddAgenda(agenda, visibility)) continue;
                    ++assignedAgendas[static_cast<int>(pFallbackAgenda->GetCollectionIndex())];
                    if (pFallbackAgenda->GetGameLimit() >= 0 &&
                        assignedAgendas[static_cast<int>(pFallbackAgenda->GetCollectionIndex())] >=
                            pFallbackAgenda->GetGameLimit()) {
                        for (auto& item : possibleAgendas) {
                            if (item.m_Element == randomNum) {
                                item.m_iWeight = 0;
                                break;
                            }
                        }
                    }
                    break;
                }
            }
        }

        for (uint i = 0; i < GameCore::Definitions::GetAgendaDefinitions().GetCount(); ++i) {
            if (originalWeights[static_cast<int>(i)] <= 0) continue;
            const auto weightedAgenda = std::find_if(possibleAgendas.begin(), possibleAgendas.end(),
                [i](const WeightedElement& possibleAgenda) {
                    return possibleAgenda.m_Element == static_cast<int>(i);
                });
            if (weightedAgenda != possibleAgendas.end() && weightedAgenda->m_iWeight > 0)
                weightedAgenda->m_iWeight = originalWeights[static_cast<int>(i)];
        }
    }
}

// Linux XP2 RVA 0x29f8300
bool Initializer::ResolveScriptedValues(GameCore::Configuration::Game::Instance& kConfig) {
    bool bResult = true;
    if (OpenWorldBuilderMap(kConfig)) {
        GameCore::WorldBuilder::Manager& kWorldBuilder = GameCore::WorldBuilder::Manager::GetInstance();
        Database::IDatabaseConnection1* pkDatabase = kWorldBuilder.GetSerializationDatabase();
        if (pkDatabase) {
            GameCore::Interfaces::ILogFile1* log = GameCore::Context::Globals::GetLogFile();
            if (log) {
                log->Message("Resolving Scripted Values for WorldBuilder map.");
                log->Message("Current Civ/Leader State:");
                LogParticipants(kConfig);
            }

            GameCore::Configuration::Game::Instance kTempConfig;
            GameCore::WorldBuilder::Player::Serializer::ReadConfiguration(pkDatabase, kTempConfig);
            int iCityStateCount = -1;
            const Data::TypedVariant* pkCityStateCount =
                kConfig.GetGameValues().FindVariant(GameCore::Utilities::MakeHash("CITY_STATE_COUNT"));
            if (pkCityStateCount) iCityStateCount = static_cast<int>(*pkCityStateCount);
            for (GameCore::PlayerTypes playerID : kTempConfig.GetParticipantsIDs()) {
                if (iCityStateCount == 0) continue;
                const GameCore::Configuration::Player::Instance& kSourcePlayer =
                    kTempConfig.GetPlayerConfiguration(static_cast<uint>(playerID));
                if (kSourcePlayer.IsMinor()) {
                    GameCore::PlayerTypes eMatchingPlayer = FindMatchingPlayer(kConfig, kSourcePlayer);
                    --iCityStateCount;
                    if (eMatchingPlayer == static_cast<GameCore::PlayerTypes>(-1))
                        eMatchingPlayer = kConfig.GetFirstAvailablePlayer();
                    if (eMatchingPlayer == static_cast<GameCore::PlayerTypes>(-1))
                        eMatchingPlayer = kConfig.GetFirstNotInUsePlayer();
                    if (eMatchingPlayer != static_cast<GameCore::PlayerTypes>(-1))
                        kConfig.EditPlayerConfiguration(static_cast<uint>(eMatchingPlayer)).EditValues().Copy(
                            kSourcePlayer.GetValues(), nullptr, false);
                }
            }
            kConfig.UpdatePlayerLists();
            if (log) {
                log->Message("New Civ/Leader State:");
                LogParticipants(kConfig);
            }
        }
    }
    return bResult;
}

// Linux XP2 RVA 0x29f8600
bool Initializer::ResolveRandomValues(GameCore::Configuration::Game::Instance& kConfig) {
    bool bResult = true;
    const bool bWorldBuilderActive = GameCore::WorldBuilder::Manager::GetInstance().IsActive();
    if (!bWorldBuilderActive) {
        bResult = ResolveRandomLeaders(kConfig);
        bResult &= GameCore::Configuration::Game::Resolver::RandomCityStates(kConfig);
    }
    return bResult;
}

// Linux XP2 RVA 0x29f8760
bool Initializer::ResolveDependentValues(GameCore::Configuration::Game::Instance& kConfig) {
    const int startYear = GetStartYear(kConfig);
    kConfig.EditGameValues().SetVariant(GameCore::Configuration::Game::Key_StartYear, startYear);
    const int startTurn = GetStartTurn(kConfig);
    kConfig.EditGameValues().SetVariant(GameCore::Configuration::Game::Key_StartTurn, startTurn);
    GameCore::Context::Globals::GetContext();

    GameCore::Configuration::Game::PlayerInstanceList& players = kConfig.EditPlayers();
    for (GameCore::Configuration::Player::Instance& player : players) {
        if (player.IsParticipant()) player.SetCivilizationDefaults();
        if (!kConfig.IsAnyMultiplayer()) player.SetHandicapTypeID(kConfig.GetHandicapType());
    }

    bool bResult = true;
    bResult &= GameCore::Configuration::Game::Resolver::NO_BARBARIANS(kConfig);
    bResult &= GameCore::Configuration::Game::Resolver::FREE_CITIES(kConfig);
    bResult &= GameCore::Configuration::Game::Resolver::CITY_STATE_COUNT(kConfig);
    kConfig.UpdateMissingTeams();
    return bResult;
}

static bool GetAllPossibleLeaders(GameCore::Configuration::Game::Instance&, LeaderInfoList& leaders);

static bool ResolveRandomLeaderForPlayer(unsigned int ePlayer,
                                         GameCore::Configuration::Game::Instance& kConfig,
                                         const LeaderInfoList& leaders);

// Linux XP2 RVA 0x29f8640
bool Initializer::ResolveRandomLeaders(GameCore::Configuration::Game::Instance& kConfig) {
    LeaderInfoList leaders;
    if (GetAllPossibleLeaders(kConfig, leaders)) {
        bool bResult = true;
        GameCore::Interfaces::ILogFile1 * log = GameCore::Context::Globals::GetLogFile();
        if (log) {
            log->Message("Resolving Random Leaders for Game.");
            log->Message("Current Civ/Leader State:");
            LogParticipants(kConfig);
        }
        const auto & participants = kConfig.GetParticipantsIDs();
        for (const auto & id : participants) {
            bResult &= ResolveRandomLeaderForPlayer(static_cast<uint>(id), kConfig, leaders);
        }
        if (log) {
            log->Message(bResult ? "Success!" : "Failure :(");
            log->Message("New Civ/Leader State:");
            LogParticipants(kConfig);
        }
        return bResult;
    }
    return false;
}

// Linux XP2 RVA 0x29f8df0
bool Initializer::ResolveRandomLeader(GameCore::PlayerTypes ePlayer,
                                      GameCore::Configuration::Game::Instance& kConfig) {
    LeaderInfoList leaders;
    if (GetAllPossibleLeaders(kConfig, leaders)) {
        return ResolveRandomLeaderForPlayer(static_cast<unsigned int>(ePlayer), kConfig, leaders);
    }
    return false;
}

// Linux XP2 RVA 0x29f62d0
void Initializer::PlaceOnSameTeam(GameCore::PlayerTypes ePlayer1, GameCore::PlayerTypes ePlayer2) {
    GameCore::Player::Instance& kPlayer1 = GameCore::Context::Globals::GetPlayer(ePlayer1);
    GameCore::Player::Instance& kPlayer2 = GameCore::Context::Globals::GetPlayer(ePlayer2);
    kPlayer1.EditDiplomacy().SetPermanentAlliance(kPlayer2.GetID());
    kPlayer2.EditDiplomacy().SetPermanentAlliance(kPlayer1.GetID());
    kPlayer1.EditDiplomacy().RecheckVisibilityOn(kPlayer2.GetID());
    kPlayer2.EditDiplomacy().RecheckVisibilityOn(kPlayer1.GetID());
}

// Linux XP2 RVA 0x29fad60
static bool CivilizationInUse(GameCore::Configuration::Game::Instance& kConfig,
                              const std::string& candidate, const LeaderAliasMap& aliases,
                              GameCore::Interfaces::ILogFile1* log) {
    const auto range = aliases.equal_range(candidate);
    Database::IDatabaseConnection1* pConnection =
        GameCore::Context::Globals::GetContext()->GetGameplayDatabase();
    Database::QueryPtr query;
    if (pConnection) {
        query.reset(pConnection->Query(
            "SELECT CivilizationType from CivilizationLeaders where LeaderType = ? ORDER BY rowid", -1));
    }
    const auto& participants = kConfig.GetParticipantsIDs();
    for (const GameCore::PlayerTypes& id : participants) {
        const GameCore::Configuration::Player::Instance& player =
            kConfig.GetPlayerConfiguration(static_cast<uint>(id));
        const char* civilization = player.GetCivilizationTypeName(false);
        if (civilization) {
            if (candidate.compare(civilization) == 0) {
                if (log) log->Message("Civilization already used: Player %i - %s", id, candidate.c_str());
                return true;
            }
            for (LeaderAliasMap::const_iterator it = range.first; it != range.second; ++it) {
                if (it->second.compare(civilization) == 0) {
                    if (log) log->Message("Civilization already used: Player %i - %s (alias for %s)",
                                          id, civilization, candidate.c_str());
                    return true;
                }
            }
        } else {
            bool found = false;
            const char* leader = player.GetLeaderTypeName(false);
            if (query && leader) {
                query->BindText(1, leader, -1);
                while (query->Step()) {
                    const char* linkedCivilization = query->GetText(0);
                    if (linkedCivilization) {
                        if (candidate.compare(linkedCivilization) == 0) {
                            found = true;
                            if (log) log->Message("Civilization already used: Player %i - %s", id, candidate.c_str());
                        } else {
                            for (auto it = range.first; it != range.second; ++it) {
                                if (it->second.compare(linkedCivilization) == 0) {
                                    found = true;
                                    if (log) log->Message("Civilization already used: Player %i - %s (alias for %s)",
                                                          id, linkedCivilization, candidate.c_str());
                                }
                            }
                        }
                    }
                }
                query->Reset();
            }
            if (found) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x29fac30
static bool LeaderInUse(GameCore::Configuration::Game::Instance& kConfig,
                        const std::string& candidate, const LeaderAliasMap& aliases,
                        GameCore::Interfaces::ILogFile1* log) {
    const auto range = aliases.equal_range(candidate);
    const auto& participants = kConfig.GetParticipantsIDs();
    for (const GameCore::PlayerTypes& id : participants) {
        const GameCore::Configuration::Player::Instance& player =
            kConfig.GetPlayerConfiguration(static_cast<uint>(id));
        const char* leader = player.GetLeaderTypeName(false);
        if (!leader) continue;
        if (candidate.compare(leader) == 0) {
            if (log) log->Message("Leader already used: Player %i - %s", id, candidate.c_str());
            return true;
        }
        for (LeaderAliasMap::const_iterator it = range.first; it != range.second; ++it) {
            if (it->second.compare(leader) == 0) {
                if (log) log->Message("Leader already used: Player %i - %s (alias for %s)",
                                      id, leader, candidate.c_str());
                return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x29f9970
static bool PickRandomLeader_DistinctCivilization(
    GameCore::Configuration::Game::Instance& kConfig, const LeaderInfoList& leaders,
    unsigned int& index) {
    GameCore::Interfaces::ILogFile1* log = GameCore::Context::Globals::GetLogFile();
    if (log) log->Message("Attempting to find a distinct civilization for the player");

    std::vector<unsigned int> possibleValues;
    possibleValues.reserve(leaders.size());
    Database::IDatabaseConnection1* pConnection =
        GameCore::Context::Globals::GetContext()->GetGameplayDatabase();
    LeaderAliasMap civilizationAliases;
    Database::QueryPtr qDuplicateCivilizations;
    if (pConnection) {
        qDuplicateCivilizations.reset(pConnection->Query(
            "SELECT CivilizationType, OtherCivilizationType from DuplicateCivilizations", -1));
        if (qDuplicateCivilizations) {
            while (qDuplicateCivilizations->Step()) {
                const char* civilization = qDuplicateCivilizations->GetText(0);
                const char* otherCivilization = qDuplicateCivilizations->GetText(1);
                if (civilization && otherCivilization) {
                    std::string civ(civilization);
                    std::string otherCiv(otherCivilization);
                    civilizationAliases.emplace(civ, otherCiv);
                    civilizationAliases.emplace(otherCiv, civ);
                }
            }
        }
    }
    LeaderAliasMap leaderAliases;
    Database::QueryPtr qDuplicateLeaders;
    if (pConnection) {
        qDuplicateLeaders.reset(pConnection->Query(
            "SELECT LeaderType, OtherLeaderType from DuplicateLeaders", -1));
        if (qDuplicateLeaders) {
            while (qDuplicateLeaders->Step()) {
                const char* leader = qDuplicateLeaders->GetText(0);
                const char* otherLeader = qDuplicateLeaders->GetText(1);
                if (leader && otherLeader) {
                    std::string leaderName(leader);
                    std::string otherLeaderName(otherLeader);
                    leaderAliases.emplace(leaderName, otherLeaderName);
                    leaderAliases.emplace(otherLeaderName, leaderName);
                }
            }
        }
    }

    for (unsigned int i = 0; i < leaders.size(); ++i) {
        const auto& value = leaders[i];
        if (!LeaderInUse(kConfig, std::get<0>(value), leaderAliases, log) &&
            !CivilizationInUse(kConfig, std::get<1>(value), civilizationAliases, log))
            possibleValues.push_back(i);
    }
    if (possibleValues.size() == 0) {
        if (log) log->Message("Unable to find any unused civilizations.");
        return false;
    }

    std::vector<std::string> civilizations;
    civilizations.reserve(possibleValues.size());
    // Linux XP2 RVA 0x29fb0c0
    std::transform(possibleValues.begin(), possibleValues.end(), std::back_inserter(civilizations),
        [&leaders](unsigned int i) {
            return std::get<1>(leaders[i]);
        });
    {
        ASL::StdLib::Sort::sort(civilizations.begin(), civilizations.end());
        auto it = std::unique(civilizations.begin(), civilizations.end());
        civilizations.erase(it, civilizations.end());
    }

    GameCore::Utilities::WeightedVector<unsigned int, 1> possibleCivilizations;
    possibleCivilizations.reserve(static_cast<unsigned int>(civilizations.size()));
    for (unsigned int i = 0; i < civilizations.size(); ++i)
        possibleCivilizations.push_back(i, 1);
    GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
        GameCore::Context::Globals::GetGame(), &GameCore::Game::Instance::GetRandNum);
    const uint civilizationIndex = possibleCivilizations.ChooseByWeight(&fcn, "Choose random civilization");
    const std::string chosenCivilization = civilizations[civilizationIndex];

    GameCore::Utilities::WeightedVector<unsigned int, 1> shuffledValues;
    shuffledValues.reserve(static_cast<unsigned int>(possibleValues.size()));
    for (const unsigned int i : possibleValues) {
        const auto& value = leaders[i];
        if (std::get<1>(value) == chosenCivilization) shuffledValues.push_back(i, 1);
    }
    index = shuffledValues.ChooseByWeight(&fcn, "Choose random civilization/leader combo");
    return true;
}

// Linux XP2 RVA 0x29fa300
static bool PickRandomLeader_DistinctLeader(
    GameCore::Configuration::Game::Instance& kConfig, const LeaderInfoList& leaders,
    unsigned int& index) {
    LeaderInfoList possibleValues = leaders;
    LeaderAliasMap leaderAliases;
    Database::IDatabaseConnection1* pConnection =
        GameCore::Context::Globals::GetContext()->GetGameplayDatabase();
    Database::QueryPtr qDuplicateLeaders;
    if (pConnection) {
        qDuplicateLeaders.reset(pConnection->Query(
            "SELECT LeaderType, OtherLeaderType from DuplicateLeaders", -1));
        if (qDuplicateLeaders) {
            while (qDuplicateLeaders->Step()) {
                const char* leader = qDuplicateLeaders->GetText(0);
                const char* otherLeader = qDuplicateLeaders->GetText(1);
                if (leader && otherLeader) {
                    std::string leaderName(leader);
                    std::string otherLeaderName(otherLeader);
                    leaderAliases.emplace(leaderName, otherLeaderName);
                    leaderAliases.emplace(otherLeaderName, leaderName);
                }
            }
        }
    }
    {
        // Linux XP2 RVA 0x29fb280
        const auto newEnd = std::remove_if(possibleValues.begin(), possibleValues.end(),
            [&kConfig, &leaderAliases](const std::tuple<std::string, std::string>& leader) {
                return LeaderInUse(kConfig, std::get<0>(leader), leaderAliases, nullptr);
            });
        possibleValues.erase(newEnd, possibleValues.end());
    }
    if (possibleValues.size() == 0) return false;

    std::vector<std::string> possibleLeaders;
    possibleLeaders.reserve(possibleValues.size());
    // Linux XP2 RVA 0x29fb2a0
    std::transform(possibleValues.begin(), possibleValues.end(), std::back_inserter(possibleLeaders),
        [](const std::tuple<std::string, std::string>& leader) {
            return std::get<0>(leader);
        });
    {
        ASL::StdLib::Sort::sort(possibleLeaders.begin(), possibleLeaders.end());
        auto it = std::unique(possibleLeaders.begin(), possibleLeaders.end());
        possibleLeaders.erase(it, possibleLeaders.end());
    }

    GameCore::Utilities::WeightedVector<std::string, 1> shuffledValues;
    for (std::string& leader : possibleLeaders) shuffledValues.push_back(leader, 1);
    GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
        GameCore::Context::Globals::GetGame(), &GameCore::Game::Instance::GetRandNum);
    const std::string chosenLeader = shuffledValues.ChooseByWeight(&fcn, "Choose random leader");

    GameCore::Utilities::WeightedVector<unsigned int, 1> matchingValues;
    for (unsigned int i = 0; i < static_cast<uint>(leaders.size()); ++i) {
        if (std::get<0>(leaders[i]) == chosenLeader) matchingValues.push_back(i, 1);
    }
    index = matchingValues.ChooseByWeight(&fcn, "Choose random civilization/leader combo");
    return true;
}

// Linux XP2 RVA 0x29fa8c0
static bool PickRandomLeader(const LeaderInfoList& leaders, unsigned int& index) {
    GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
        GameCore::Context::Globals::GetGame(), &GameCore::Game::Instance::GetRandNum);
    GameCore::Utilities::WeightedVector<unsigned int, 1> possibleValues;
    for (unsigned int i = 0; i < static_cast<unsigned int>(leaders.size()); ++i)
        possibleValues.push_back(i, 1);
    index = possibleValues.ChooseByWeight(&fcn, "Choose random civilization/leader combo");
    return true;
}

// Linux XP2 RVA 0x29f8870
static bool GetAllPossibleLeaders(GameCore::Configuration::Game::Instance&, LeaderInfoList& leaders) {
    Database::IDatabaseConnection1* pkDatabase = GameCore::Context::Globals::GetContext()->GetGameplayDatabase();
    Database::QueryPtr query(pkDatabase->Query(
        "SELECT L.LeaderType, CL.CivilizationType from Leaders as L inner join CivilizationLeaders AS CL on CL.LeaderType = L.LeaderType inner join Civilizations as C on CL.CivilizationType = C.CivilizationType  where IsBarbarianLeader=0 and StartingCivilizationLevelType='CIVILIZATION_LEVEL_FULL_CIV' ORDER BY L.rowid",
        -1));
    if (query) {
        while (query->Step()) {
            const char* leader = query->GetText(0);
            const char* civilization = query->GetText(1);
            if (leader && civilization) leaders.emplace_back(leader, civilization);
        }
    }
    return true;
}

// Linux XP2 RVA 0x29f94e0
static bool GetPossibleValuesForPlayer(GameCore::Configuration::Player::Instance& kPlayerConfig,
                                       LeaderInfoList& values) {
    const unsigned int key = Data::VariantManager::DefaultKeyCreator("LEADER_VALUES");
    const Data::TypedVariant* leaderValues =
        kPlayerConfig.GetValues().FindVariant(key);
    if (leaderValues) {
        Database::IDatabaseConnection1* pConnection =
            GameCore::Context::Globals::GetContext()->GetGameplayDatabase();
        if (pConnection) {
            Database::QueryPtr query(pConnection->Query(
                "SELECT CivilizationType from CivilizationLeaders where LeaderType = ? ORDER BY rowid", -1));
            if (query) {
                const char* text = *leaderValues;
                if (text) {
                    std::vector<std::string> leaders;
                    std::string leaderList(text);
                    std::size_t prev_pos = 0, pos;
                    while ((pos = leaderList.find(",", prev_pos)) != std::string::npos) {
                        std::string substring = leaderList.substr(prev_pos, pos - prev_pos);
                        leaders.push_back(std::move(substring));
                        prev_pos = pos + 1;
                    }
                    leaders.push_back(leaderList.substr(prev_pos, pos - prev_pos));

                    // Linux XP2 RVA 0x29faa40
                    auto getLeaderName = [](const std::string& value) {
                        if (value.find_last_of("::") == std::string::npos) return value;
                        return value.substr(value.find_last_of("::") + 1);
                    };
                    std::transform(leaders.begin(), leaders.end(), leaders.begin(), getLeaderName);

                    for (std::string& leader : leaders) {
                        query->BindText(1, leader.c_str(), -1);
                        while (query->Step()) {
                            const char* civilization = query->GetText(0);
                            if (civilization) values.emplace_back(leader, civilization);
                        }
                        query->Reset();
                    }
                    return true;
                }
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x29f89d0
static bool ResolveRandomLeaderForPlayer(unsigned int ePlayer,
                                         GameCore::Configuration::Game::Instance& kConfig,
                                         const LeaderInfoList& leaders) {
    bool bResult = true;
    GameCore::Configuration::Player::Instance& player = kConfig.EditPlayerConfiguration(ePlayer);
    if (!player.IsMajor()) return true;
    GameCore::Interfaces::ILogFile1* log = GameCore::Context::Globals::GetLogFile();
    if (log) log->Message("Resolving random leader for player %i", ePlayer);

    const GameCore::LeaderRandomPoolTypes poolID = player.GetLeaderRandomPoolID();
    if (poolID != GameCore::LeaderRandomPoolTypes::LEADER_RANDOM_POOL_DEFAULT) {
        const bool resolved = ResolveRandomLeaderForPlayerFromCustomPool(ePlayer, kConfig, leaders, poolID);
        if (resolved) return resolved;
    }

    const GameCore::LeaderTypes eLeader = player.GetLeaderTypeID();
    if (eLeader != static_cast<GameCore::LeaderTypes>(-1) &&
        eLeader != static_cast<GameCore::LeaderTypes>(0x193ce2ac)) {
        if (log) log->Message("Player already has a leader selected, skipping!");
        return true;
    }

    LeaderInfoList values;
    if (!GetPossibleValuesForPlayer(player, values)) {
        values = leaders;
        if (log) log->Message("Player did not include player-specific set of leaders, using all available");
    }
    if (values.size() == 0) {
        values = leaders;
        if (log) log->Message("There are no available possible values, using all available.");
    }

    if (log) {
        // Linux XP2 RVA 0x29fab90
        auto formatLeader = [](const std::tuple<std::string, std::string>& leader) {
            return std::get<1>(leader) + "::" + std::get<0>(leader);
        };
        std::stringstream str;
        std::transform(values.begin(), values.end(), std::ostream_iterator<std::string>(str, ", "),
                       formatLeader);
        log->Message("Possible Values: %s", str.str().c_str());
    }

    unsigned int iIndex = 0;
    if (!PickRandomLeader_DistinctCivilization(kConfig, values, iIndex)) {
        if (!PickRandomLeader_DistinctLeader(kConfig, values, iIndex)) {
            bResult = PickRandomLeader(values, iIndex);
        }
    }

    if (log) log->Message("Player %i is now using leader %s.", ePlayer,
                          std::get<0>(values[iIndex]).c_str());
    player.SetLeaderTypeName(std::get<0>(values[iIndex]).c_str());
    player.SetCivilizationTypeName(std::get<1>(values[iIndex]).c_str());
    player.SetCivilizationDefaults();
    return bResult;

}

// Linux XP2 RVA 0x29f8e70
static bool ResolveRandomLeaderForPlayerFromCustomPool(
    unsigned int ePlayer, GameCore::Configuration::Game::Instance& kConfig,
    const LeaderInfoList& all, GameCore::LeaderRandomPoolTypes poolID) {
    bool bResult = true;
    GameCore::Configuration::Player::Instance& player = kConfig.EditPlayerConfiguration(ePlayer);
    if (player.IsMajor()) {
        GameCore::Interfaces::ILogFile1* log = GameCore::Context::Globals::GetLogFile();
        if (log) log->Message("Resolving random leader for player %i from custom pool %i", ePlayer,
                              static_cast<int>(poolID));

        LeaderInfoList values;
        if (!GetPossibleValuesForPlayer(player, values)) {
            values = all;
            if (log) log->Message("Player did not include player-specific set of leaders, using all available");
        }
        if (values.size() == 0) {
            values = all;
            if (log) log->Message("There are no available possible values, using all available.");
        }

        LeaderInfoList filteredValues;
        const Data::TypedVariantMap* poolValues = nullptr;
        const auto* manager = kConfig.GetGameValues().GetManager();
        if (manager) {
            if (poolID == GameCore::LeaderRandomPoolTypes::LEADER_RANDOM_POOL_1) {
                const auto key = manager->CreateKey("LEADER_POOL_1");
                const Data::TypedVariant* const variant = kConfig.GetGameValues().FindVariant(key);
                if (variant) poolValues = *variant;
            } else if (poolID == GameCore::LeaderRandomPoolTypes::LEADER_RANDOM_POOL_2) {
                const auto key = manager->CreateKey("LEADER_POOL_2");
                const Data::TypedVariant* const variant = kConfig.GetGameValues().FindVariant(key);
                if (variant) poolValues = *variant;
            }
            if (!poolValues) return false;

            for (const auto& leader : values) {
                bool excluded = false;
                for (const auto& poolValue : *poolValues) {
                    if (Platform::strcmp(std::get<0>(leader).c_str(), poolValue.second) == 0) {
                        excluded = true;
                        break;
                    }
                }
                if (!excluded) filteredValues.emplace_back(std::get<0>(leader), std::get<1>(leader));
            }
        }

        if (log) {
            // Linux XP2 RVA 0x29fa9a0
            auto formatLeader = [](const std::tuple<std::string, std::string>& leader) {
                return std::get<1>(leader) + "::" + std::get<0>(leader);
            };
            std::stringstream str;
            std::transform(filteredValues.begin(), filteredValues.end(), std::ostream_iterator<std::string>(str, ", "),
                           formatLeader);
            log->Message("Possible Values: %s", str.str().c_str());
        }

        unsigned int index = 0;
        if (!PickRandomLeader_DistinctCivilization(kConfig, filteredValues, index)) {
            if (!PickRandomLeader_DistinctLeader(kConfig, filteredValues, index)) {
                // Game variant maps install ms_DefaultTypedManager on construction.
                const unsigned int key = manager->CreateKey("NO_DUPLICATE_LEADERS");
                const auto* variant = kConfig.GetGameValues().FindVariant(key);
                bool noDuplicateLeaders = variant ? static_cast<bool>(variant->GetValue()) : true;
                if (noDuplicateLeaders) {
                    return false;
                }
                if (!PickRandomLeader(filteredValues, index)) {
                    return false;
                }
            }
        }

        if (log) log->Message("Player %i is now using leader %s from custom pool %i.", ePlayer,
                              std::get<0>(filteredValues[index]).c_str(), static_cast<int>(poolID));
        player.SetLeaderTypeName(std::get<0>(filteredValues[index]).c_str());
        player.SetCivilizationTypeName(std::get<1>(filteredValues[index]).c_str());
        player.SetCivilizationDefaults();
    }
    return bResult;
}

} // namespace GameCore::Game
