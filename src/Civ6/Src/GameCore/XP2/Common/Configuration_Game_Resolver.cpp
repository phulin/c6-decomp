#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Censorship/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Reconstruction/inc/GameCore/Configuration/Game/Resolver/Functions.hpp"

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Configuration::Game::Resolver {

using CityStateTypeArray = std::vector<unsigned int, std::allocator<unsigned int> >;

} // namespace GameCore::Configuration::Game::Resolver

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderCivilizations.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/Shared/Utilities.parts/ShuffleArray.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.parts/Manager.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/String/Common/String_Palette.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/Leader.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ChangedObjectEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangeHandler.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangedEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueEntry.inl"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/CommonData.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/MapSettings.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/MetaData.auto.inl"
#include "Reconstruction/auto/Data/TypedVariantMap.inl"

#include <algorithm>
#include <set>
#include <vector>

namespace Platform {
bool StringToGUID(::Types::GUID*, const char*);
int strcmp(const char*, const char*);
}

namespace GameCore::Configuration::Game::Resolver {

static void AddCityStates(GameCore::Configuration::Game::Instance&, unsigned int);
static void GetShuffledAvailableCityStates(GameCore::Configuration::Game::Instance&, std::vector<unsigned int>&);
static void GetPossibleCityStates(GameCore::Configuration::Game::Instance&, CityStateTypeArray&);

} // namespace GameCore::Configuration::Game::Resolver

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
                if (noBarbarians)
                    kPlayerConfig.SetAgendaTypeName("NO_BARBARIAN_TRIBES");
                else
                    kPlayerConfig.SetAgendaTypeName(nullptr);
                break;
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x28e7180
bool CITY_STATE_COUNT(GameCore::Configuration::Game::Instance& kConfig) {
    if (kConfig.IsWorldBuilderEditor()) return true;

    int iCityStateCount;
    if (kConfig.GetGameValues().FindVariant(
        GameCore::Utilities::MakeHash("CITY_STATE_COUNT"))) {
        iCityStateCount = static_cast<int>(*kConfig.GetGameValues().FindVariant(
        GameCore::Utilities::MakeHash("CITY_STATE_COUNT")));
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
    unsigned int uiIndex = 0;
    GameCore::Interfaces::ILogFile1* log = GameCore::Context::Globals::GetLogFile();
    if (log) log->Message("Resolving Random City States for Game.");

    for (auto itr = kConfig.EditPlayers().begin(); itr != kConfig.EditPlayers().end(); ++itr) {
        GameCore::Configuration::Player::Instance& kPlayerConfig = *itr;
        if (kPlayerConfig.IsInUse() &&
            kPlayerConfig.GetCivilizationLevelTypeID() ==
                GameCore::CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE &&
            (kPlayerConfig.GetCivilizationTypeID() == GameCore::CivilizationTypes::CIVILIZATION_RANDOM ||
             kPlayerConfig.GetCivilizationTypeID() == GameCore::CivilizationTypes::NO_CIVILIZATION)) {
            if (uiIndex < static_cast<unsigned int>(kCityStates.size())) {
                const auto& kCivs = GameCore::Definitions::GetCivilizationDefinitions();
                const GameCore::Definition::Civilization* pCiv = kCivs.At(kCityStates[uiIndex]);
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
            } else {
                kPlayerConfig.SetSlotStatus(GameCore::SlotStatus::SS_CLOSED);
            }
        }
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
                if (noFreeCities)
                    kPlayerConfig.SetAgendaTypeName("NO_FREE_CITIES");
                else
                    kPlayerConfig.SetAgendaTypeName(nullptr);
                break;
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x28e7a60
static void GetPossibleCityStates(GameCore::Configuration::Game::Instance& kConfig,
                                  CityStateTypeArray& out) {
    const GameCore::Definition::CivilizationCollection& kCivs =
        GameCore::Definitions::GetCivilizationDefinitions();
    const GameCore::Definition::LeaderCollection& kLeaders = GameCore::Definitions::GetLeaderDefinitions();
    GameCore::WorldBuilder::Manager& kWorldBuilder = GameCore::WorldBuilder::Manager::GetInstance();
    out.clear();

    Path::FixedBuffer szScriptName;
    kConfig.GetMapConfiguration().GetScript(szScriptName.GetBufferWriter(), szScriptName.GetBufferSize());
    String::Buffer<260, String::UTF8> strUTF8BaseName;
    strUTF8BaseName.TranslateFrom<String::WIDE_CHAR>(szScriptName.c_str());

    ::Types::HashTable<unsigned int, 1, 0> startPositionsByPlotIndex;
    startPositionsByPlotIndex.Reserve(kCivs.size());

    Database::IDatabaseConnection1* pkDatabase = kWorldBuilder.GetSerializationDatabase();
    if (pkDatabase) {
        bool bIsTargetMapGUID = false;
        {
            Database::QueryPtr qMetaData(pkDatabase->Query("SELECT Value FROM MetaData where Name = 'ID'", -1));
            if (qMetaData && qMetaData->Step()) {
                const char* pszGuid = qMetaData->GetText(0);
                if (pszGuid) {
                    ::Types::GUID kGUID;
                    if (Platform::StringToGUID(&kGUID, pszGuid)) {
                        bIsTargetMapGUID = GameCore::Censorship::IsTargetedGUID(kGUID);
                    }
                }
            }
        }

        Database::QueryPtr qPlayerValues(pkDatabase->Query(
            "SELECT CivilizationType FROM Players where CivilizationLevelType = 'CIVILIZATION_LEVEL_CITY_STATE'", -1));
        if (qPlayerValues) {
            while (qPlayerValues->Step()) {
                const char* pszCivilization = qPlayerValues->GetText(0);
                if (!pszCivilization) continue;
                const GameCore::Definition::Civilization* civ = kCivs.Find(pszCivilization);
                if (!civ) continue;
                if (bIsTargetMapGUID && !GameCore::Censorship::IsCivilizationAllowed(civ)) continue;
                out.emplace_back(civ->GetCollectionIndex());
            }
            qPlayerValues->Reset();
        }

        bool hasStartPositionsTable = false;
        Database::QueryPtr qHasStartPositions(pkDatabase->Query(
            "SELECT 1 FROM sqlite_master WHERE type = 'table' and name = ? LIMIT 1", -1));
        if (qHasStartPositions) {
            qHasStartPositions->BindText(1, "StartPositions", -1);
            if (qHasStartPositions->Step()) {
                hasStartPositionsTable = true;
                qHasStartPositions->Reset();
            }
        }

        if (hasStartPositionsTable) {
            Database::QueryPtr qStartPositions(pkDatabase->Query(
                "SELECT Plot, Value FROM StartPositions where Type = ?", -1));
            if (qStartPositions) {
                qStartPositions->BindText(1, "LEADER", -1);
                while (qStartPositions->Step()) {
                    const int iPlot = qStartPositions->GetInt(0);
                    const char* pszLeader = qStartPositions->GetText(1);
                    if (pszLeader) {
                        const auto& leader = kLeaders.Find(pszLeader);
                        if (leader) {
                            const auto& leaderCivilizations = leader->GetCivilizationCollection();
                            for (const auto& civ : leaderCivilizations) {
                                if (civ && Platform::strcmp(civ->GetStartingCivilizationLevelType(),
                                                            "CIVILIZATION_LEVEL_CITY_STATE") == 0) {
                                    if (!bIsTargetMapGUID || GameCore::Censorship::IsCivilizationAllowed(civ))
                                        startPositionsByPlotIndex.Emplace(iPlot, civ->GetCollectionIndex());
                                }
                            }
                        }
                    }
                }
                qStartPositions->Reset();

                qStartPositions->BindText(1, "CIVILIZATION", -1);
                while (qStartPositions->Step()) {
                    const int iPlot = qStartPositions->GetInt(0);
                    const char* pszCivilization = qStartPositions->GetText(1);
                    if (!pszCivilization) continue;
                    const GameCore::Definition::Civilization* civ = kCivs.Find(pszCivilization);
                    if (!civ) continue;
                    if (Platform::strcmp(civ->GetStartingCivilizationLevelType(),
                                    "CIVILIZATION_LEVEL_CITY_STATE") != 0) continue;
                    if (bIsTargetMapGUID && !GameCore::Censorship::IsCivilizationAllowed(civ)) continue;
                    startPositionsByPlotIndex.Emplace(iPlot, civ->GetCollectionIndex());
                }
                qStartPositions->Reset();
            }
        }
    }

    GameCore::Context::Instance* pContext = GameCore::Context::Globals::GetContext();
    if (pContext) {
        Database::IDatabaseConnection1* pConfigDatabase = pContext->GetConfigurationDatabase();
        if (pConfigDatabase) {
            Database::QueryPtr qStartPositions(pConfigDatabase->Query(
                "SELECT Plot, Value FROM MapStartPositions where Map = ? and Type = ?", -1));
            if (qStartPositions) {
                qStartPositions->BindText(1, strUTF8BaseName.c_str(), -1);
                qStartPositions->BindText(2, "NONE", -1);
                while (qStartPositions->Step()) {
                    const int iPlot = qStartPositions->GetInt(0);
                    startPositionsByPlotIndex.Erase(iPlot);
                }
                qStartPositions->Reset();

                qStartPositions->BindText(1, strUTF8BaseName.c_str(), -1);
                qStartPositions->BindText(2, "LEADER", -1);
                while (qStartPositions->Step()) {
                    const int iPlot = qStartPositions->GetInt(0);
                    const char* pszLeader = qStartPositions->GetText(1);
                    if (!pszLeader) continue;
                    const GameCore::Definition::Leader* const& leader = kLeaders.Find(pszLeader);
                    if (!leader) continue;
                    const GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>&
                        leaderCivilizations = leader->GetCivilizationCollection();
                    for (const GameCore::Definition::Civilization* const& civ : leaderCivilizations) {
                        if (!civ) continue;
                        if (Platform::strcmp(civ->GetStartingCivilizationLevelType(),
                                        "CIVILIZATION_LEVEL_CITY_STATE") != 0) continue;
                        startPositionsByPlotIndex.Set(iPlot, civ->GetCollectionIndex());
                    }
                }
                qStartPositions->Reset();

                qStartPositions->BindText(1, strUTF8BaseName.c_str(), -1);
                qStartPositions->BindText(2, "CIVILIZATION", -1);
                while (qStartPositions->Step()) {
                    const int iPlot = qStartPositions->GetInt(0);
                    const char* pszCivilization = qStartPositions->GetText(1);
                    if (!pszCivilization) continue;
                    const GameCore::Definition::Civilization* civ = kCivs.Find(pszCivilization);
                    if (!civ) continue;
                    if (Platform::strcmp(civ->GetStartingCivilizationLevelType(),
                                    "CIVILIZATION_LEVEL_CITY_STATE") != 0) continue;
                    startPositionsByPlotIndex.Set(iPlot, civ->GetCollectionIndex());
                }
                qStartPositions->Reset();
            }
        }

        Database::IDatabaseConnection1* pGameplayDatabase = pContext->GetGameplayDatabase();
        if (pGameplayDatabase) {
            Database::QueryPtr qStartPositions(pGameplayDatabase->Query(
                "SELECT Plot, Value FROM MapStartPositions where Map = ? and Type = ?", -1));
            if (qStartPositions) {
                qStartPositions->BindText(1, strUTF8BaseName.c_str(), -1);
                qStartPositions->BindText(2, "NONE", -1);
                while (qStartPositions->Step()) {
                    const int iPlot = qStartPositions->GetInt(0);
                    startPositionsByPlotIndex.Erase(iPlot);
                }
                qStartPositions->Reset();

                qStartPositions->BindText(1, strUTF8BaseName.c_str(), -1);
                qStartPositions->BindText(2, "LEADER", -1);
                while (qStartPositions->Step()) {
                    const int iPlot = qStartPositions->GetInt(0);
                    const char* pszLeader = qStartPositions->GetText(1);
                    if (!pszLeader) continue;
                    const GameCore::Definition::Leader* const& leader = kLeaders.Find(pszLeader);
                    if (!leader) continue;
                    const GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>&
                        leaderCivilizations = leader->GetCivilizationCollection();
                    for (const GameCore::Definition::Civilization* const& civ : leaderCivilizations) {
                        if (!civ) continue;
                        if (Platform::strcmp(civ->GetStartingCivilizationLevelType(),
                                        "CIVILIZATION_LEVEL_CITY_STATE") != 0) continue;
                        startPositionsByPlotIndex.Set(iPlot, civ->GetCollectionIndex());
                    }
                }
                qStartPositions->Reset();

                qStartPositions->BindText(1, strUTF8BaseName.c_str(), -1);
                qStartPositions->BindText(2, "CIVILIZATION", -1);
                while (qStartPositions->Step()) {
                    const int iPlot = qStartPositions->GetInt(0);
                    const char* pszCivilization = qStartPositions->GetText(1);
                    if (!pszCivilization) continue;
                    const GameCore::Definition::Civilization* civ = kCivs.Find(pszCivilization);
                    if (!civ) continue;
                    if (Platform::strcmp(civ->GetStartingCivilizationLevelType(),
                                    "CIVILIZATION_LEVEL_CITY_STATE") != 0) continue;
                    startPositionsByPlotIndex.Set(iPlot, civ->GetCollectionIndex());
                }
                qStartPositions->Reset();
            }
        }
    }

    for (auto it = startPositionsByPlotIndex.begin(); it != startPositionsByPlotIndex.end(); ++it) {
        out.reserve(startPositionsByPlotIndex.size());
        out.push_back(it.value());
    }

    if (out.empty()) {
        out.reserve(kCivs.size());
        for (auto* const& civ : kCivs) {
            if (!civ) continue;
            if (Platform::strcmp(civ->GetStartingCivilizationLevelType(),
                                 "CIVILIZATION_LEVEL_CITY_STATE") != 0) continue;
            if (!GameCore::Censorship::IsCivilizationAllowed(civ)) continue;
            out.push_back(civ->GetCollectionIndex());
        }
    }

    ASL::StdLib::Sort::sort(out.begin(), out.end());
    out.erase(std::unique(out.begin(), out.end()), out.end());

    std::set<unsigned int> excluded_city_states;
    {
        const auto* manager = kConfig.GetGameValues().GetManager();
        if (manager) {
            const unsigned int key = manager->CreateKey("EXCLUDE_CITY_STATES");
            const auto* const variant = kConfig.GetGameValues().FindVariant(key);
            if (variant) {
                const Data::TypedVariantMap* excludedCityStates = *variant;
                if (excludedCityStates) {
                    for (const eastl::pair<const unsigned int, Data::TypedVariant>& excludedCityState : *excludedCityStates) {
                        const GameCore::Definition::Civilization* civ = kCivs.Find(
                            static_cast<const char*>(excludedCityState.second));
                        if (!civ) continue;
                        excluded_city_states.insert(civ->GetCollectionIndex());
                    }
                }
            }
        }
    }

    const auto newEnd = std::remove_if(out.begin(), out.end(), [&excluded_city_states](unsigned int index) {
        return excluded_city_states.find(index) != excluded_city_states.end();
    });
    out.erase(newEnd, out.end());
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
            if (iI < iNumCityStates) {
                kPlayerConfig.SetSlotStatus(GameCore::SlotStatus::SS_COMPUTER);
            } else {
                kPlayerConfig.SetSlotStatus(GameCore::SlotStatus::SS_CANDIDATE_COMPUTER);
            }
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
