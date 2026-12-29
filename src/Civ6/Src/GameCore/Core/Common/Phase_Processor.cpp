#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include <EASTL/sort.h>
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnSegment.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_Processor.h"
#include "Civ6/Src/GameCore/Core/Common/Phase_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Reconstruction/inc/Platform/Functions.hpp"
#include "Reconstruction/src/Platform/Logging.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Platform/String.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditReligion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditTreasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditEspionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Alive.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/FormationsAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/BoostSupportAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ErasAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/EspionageAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceResources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ScoringAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/HeroesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.parts/TurnPhase.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnSegment.parts/TurnSegment.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/HashID.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Platform/Functions.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include <cstdint>
#include <utility>

namespace GameCore::Phase {

static const int CurrentVersion = 3;
static int ms_currentPhase = -1;
static GameCore::TurnSegmentTypes ms_lastValidPhase = static_cast<GameCore::TurnSegmentTypes>(-1);
static GameCore::IndexList<bool,
                           GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>,
                           &GameCore::Definitions::GetTurnSegmentDefinitions,
                           void> ms_TurnSegmentsDisabled;
static TurnPhaseReferenceVec ms_phaseDefinitions;
static uint32 ms_phaseTimeLimit = 0;

// Linux XP2 RVA 0x2a54690
void Processor::Read(::Serialization::IStream& stream) {
    int version;
    stream >> version;
    stream >> ms_currentPhase;
    stream >> ms_phaseTimeLimit;
    if (version >= 2) stream >> ms_TurnSegmentsDisabled;
    if (version >= 3) stream >> ms_lastValidPhase;
    InitializeTurnPhaseData();
}

// Linux XP2 RVA 0x2a54700
void Processor::InitializeTurnPhaseData() {
    const auto& kConfiguration = *GameCore::Context::Globals::GetConfiguration();
    ms_phaseDefinitions.clear();
    const auto& turnPhases = GameCore::Definitions::GetTurnPhaseDefinitions();
    for (const auto& turnPhase : turnPhases) {
        if (static_cast<GameCore::TurnPhaseTypes>(turnPhase->GetTurnPhaseTypeHash()) ==
            kConfiguration.GetTurnPhaseType()) {
            auto phase = turnPhase;
            ms_phaseDefinitions.push_back(std::move(phase));
        }
    }
    eastl::sort(ms_phaseDefinitions.begin(), ms_phaseDefinitions.end(),
        // Linux XP2 RVA 0x2a55800
        [](const GameCore::Definition::TurnPhase* const& left,
           const GameCore::Definition::TurnPhase* const& right) {
            return left->GetPhaseOrder() < right->GetPhaseOrder();
        });
}

// Linux XP2 RVA 0x2a547c0
void Processor::Write(::Serialization::OStream& stream) {
    stream << CurrentVersion;
    stream << ms_currentPhase;
    stream << ms_phaseTimeLimit;
    stream << ms_TurnSegmentsDisabled;
    stream << ms_lastValidPhase;
}

// Linux XP2 RVA 0x2a54810
void Processor::Initialize(GameCore::Game::Instance*) {
    ms_currentPhase = -1;
    ms_phaseTimeLimit = 0;
    const bool disabled = false;
    ms_TurnSegmentsDisabled.Reset(disabled);
    ms_lastValidPhase = static_cast<GameCore::TurnSegmentTypes>(-1);
    InitializeTurnPhaseData();
}

// Linux XP2 RVA 0x2a54860
void Processor::BeginTurn() {
    ms_currentPhase = -1;
}

// Linux XP2 RVA 0x2a54870
void Processor::EndTurn() {
    ms_currentPhase = -1;
}

// Linux XP2 RVA 0x2a54880
bool Processor::ActivateNextTurnPhase(bool& phaseChanged) {
    const TurnPhaseReferenceVec& turnPhases = GetTurnPhases();
    TurnPhaseReferenceVec::const_iterator nextPhaseItr = turnPhases.begin();
    if (-1 != ms_currentPhase) {
        if (IsAllowTacticalCommands(GameCore::PlayerTypes::NO_PLAYER)) {
            uint64 globalTimestampEnable = 1;
            uint64 globalDisplayAssertEnable = 1;
            char szTmp[0x117];
            const uint uiMaxBufferSize = 0x117;
            Platform::DateTime time;
            Platform::GetLoggingOptions(globalTimestampEnable, globalDisplayAssertEnable);
            if (globalTimestampEnable) {
                Platform::LocalTimeFromEpoch(&time, Platform::GetSecondsSinceEpoch());
                const uint uiLen = Platform::vscprintf_dargs(
                    "Performing End-of-Tactical Phase Unit Automation.\r\n");
                const uint uiTimestampLength = Platform::snprintf(
                    szTmp, 0x17, "[%04d-%02d-%02d %02d:%02d:%02d]\t",
                    time.Year, time.Month, time.Day, time.Hour, time.Minute, time.Second);
                const uint uiTotalLength = uiLen + uiTimestampLength;
                if (uiTotalLength >= 0x118) {
                    const uint uiFullLength = uiTotalLength + 1;
                    const char* const allocationPath =
                        C6_SRC_CORE_COMMON("Phase_Processor.cpp");
                    char* szHeapTmp = static_cast<char*>(Platform::Malloc(
                        uiFullLength, allocationPath, 0x81, 3, 0));
                    char* szHeapTmp2 = static_cast<char*>(Platform::Malloc(
                        uiFullLength, allocationPath, 0x81, 3, 0));
                    Platform::memset(szHeapTmp, 0, uiFullLength);
                    Platform::memset(szHeapTmp2, 0, uiFullLength);
                    Platform::snprintf(szHeapTmp, uiTotalLength,
                        "Performing End-of-Tactical Phase Unit Automation.\r\n");
                    Platform::strncat(szHeapTmp2, szTmp, uiTotalLength);
                    Platform::strncat(szHeapTmp2, szHeapTmp, uiTotalLength);
                    Platform::LogEvent(L"net_message_debug.log", szHeapTmp2, uiTotalLength);
                    Platform::Free(szHeapTmp);
                    Platform::Free(szHeapTmp2);
                } else {
                    char szTmp2[0x100];
                    Platform::snprintf(szTmp2, 0x100,
                        "Performing End-of-Tactical Phase Unit Automation.\r\n");
                    Platform::strncat(szTmp, szTmp2, uiMaxBufferSize - uiTimestampLength);
                    Platform::LogEvent(L"net_message_debug.log", szTmp, uiTotalLength);
                }
            } else {
                const uint uiLen = Platform::snprintf(szTmp, uiMaxBufferSize,
                    "Performing End-of-Tactical Phase Unit Automation.\r\n");
                Platform::LogEvent(L"net_message_debug.log", szTmp, uiLen);
            }

            GameCore::Game::Processor::DoAutomation();
            if (GameCore::Player::Processor::GetActivePlayerCount() != 0) {
                phaseChanged = false;
                return true;
            }
        }

        if (ms_currentPhase != -1) {
            ms_lastValidPhase = GetCurrentTurnSegment();
            GameCore::Game::Processor::EndPhase();
        }
    }

    phaseChanged = true;
    int desiredPhaseIdx = ms_currentPhase + 1;
    for (int phaseIdx = 0; nextPhaseItr != turnPhases.end(); ++nextPhaseItr, ++phaseIdx) {
        if (phaseIdx != desiredPhaseIdx) continue;
        {
            const auto nextPhase =
                static_cast<GameCore::TurnSegmentTypes>((*nextPhaseItr)->GetActiveSegmentTypeHash());
            if (!IsTurnSegmentDisabled(nextPhase)) break;
        }
        ++desiredPhaseIdx;
    }

    if (nextPhaseItr == turnPhases.end()) {
        uint64 globalTimestampEnable = 1;
        uint64 globalDisplayAssertEnable = 1;
        char szTmp[0x117];
        const uint uiMaxBufferSize = 0x117;
        Platform::DateTime time;
        Platform::GetLoggingOptions(globalTimestampEnable, globalDisplayAssertEnable);
        if (globalTimestampEnable) {
            Platform::LocalTimeFromEpoch(&time, Platform::GetSecondsSinceEpoch());
            const uint uiLen = Platform::vscprintf_dargs("Turn Phase: End of Game Turn\r\n");
            const uint uiTimestampLength = Platform::snprintf(
                szTmp, 0x17, "[%04d-%02d-%02d %02d:%02d:%02d]\t",
                time.Year, time.Month, time.Day, time.Hour, time.Minute, time.Second);
            const uint uiTotalLength = uiLen + uiTimestampLength;
            if (uiTotalLength >= 0x118) {
                const uint uiFullLength = uiTotalLength + 1;
                const char* const allocationPath =
                    C6_SRC_CORE_COMMON("Phase_Processor.cpp");
                char* szHeapTmp = static_cast<char*>(Platform::Malloc(
                    uiFullLength, allocationPath, 0xad, 3, 0));
                char* szHeapTmp2 = static_cast<char*>(Platform::Malloc(
                    uiFullLength, allocationPath, 0xad, 3, 0));
                Platform::memset(szHeapTmp, 0, uiFullLength);
                Platform::memset(szHeapTmp2, 0, uiFullLength);
                Platform::snprintf(szHeapTmp, uiTotalLength, "Turn Phase: End of Game Turn\r\n");
                Platform::strncat(szHeapTmp2, szTmp, uiTotalLength);
                Platform::strncat(szHeapTmp2, szHeapTmp, uiTotalLength);
                Platform::LogEvent(L"net_message_debug.log", szHeapTmp2, uiTotalLength);
                Platform::Free(szHeapTmp);
                Platform::Free(szHeapTmp2);
            } else {
                char szTmp2[0x100];
                Platform::snprintf(szTmp2, 0x100, "Turn Phase: End of Game Turn\r\n");
                Platform::strncat(szTmp, szTmp2, uiMaxBufferSize - uiTimestampLength);
                Platform::LogEvent(L"net_message_debug.log", szTmp, uiTotalLength);
            }
        } else {
            const uint uiLen = Platform::snprintf(szTmp, uiMaxBufferSize,
                "Turn Phase: End of Game Turn\r\n");
            Platform::LogEvent(L"net_message_debug.log", szTmp, uiLen);
        }
        return false;
    }

    ms_currentPhase = desiredPhaseIdx;
    uint64 globalTimestampEnable = 1;
    uint64 globalDisplayAssertEnable = 1;
    char szTmp[0x117];
    const uint uiMaxBufferSize = 0x117;
    Platform::DateTime time;
    Platform::GetLoggingOptions(globalTimestampEnable, globalDisplayAssertEnable);
    if (globalTimestampEnable) {
        Platform::LocalTimeFromEpoch(&time, Platform::GetSecondsSinceEpoch());
        const uint uiLen = Platform::vscprintf_dargs(
            "Turn Phase: %s\r\n", GetPhaseName());
        const uint uiTimestampLength = Platform::snprintf(
            szTmp, 0x17, "[%04d-%02d-%02d %02d:%02d:%02d]\t",
            time.Year, time.Month, time.Day, time.Hour, time.Minute, time.Second);
        const uint uiTotalLength = uiLen + uiTimestampLength;
        if (uiTotalLength >= 0x118) {
            const uint uiFullLength = uiTotalLength + 1;
            const char* const allocationPath =
                C6_SRC_CORE_COMMON("Phase_Processor.cpp");
            char* szHeapTmp = static_cast<char*>(Platform::Malloc(
                uiFullLength, allocationPath, 0xb4, 3, 0));
            char* szHeapTmp2 = static_cast<char*>(Platform::Malloc(
                uiFullLength, allocationPath, 0xb4, 3, 0));
            Platform::memset(szHeapTmp, 0, uiFullLength);
            Platform::memset(szHeapTmp2, 0, uiFullLength);
            Platform::snprintf(szHeapTmp, uiTotalLength,
                "Turn Phase: %s\r\n", GetPhaseName());
            Platform::strncat(szHeapTmp2, szTmp, uiTotalLength);
            Platform::strncat(szHeapTmp2, szHeapTmp, uiTotalLength);
            Platform::LogEvent(L"net_message_debug.log", szHeapTmp2, uiTotalLength);
            Platform::Free(szHeapTmp);
            Platform::Free(szHeapTmp2);
        } else {
            char szTmp2[0x100];
            Platform::snprintf(szTmp2, 0x100,
                "Turn Phase: %s\r\n", GetPhaseName());
            Platform::strncat(szTmp, szTmp2, uiMaxBufferSize - uiTimestampLength);
            Platform::LogEvent(L"net_message_debug.log", szTmp, uiTotalLength);
        }
    } else {
        const uint uiLen = Platform::snprintf(szTmp, uiMaxBufferSize,
            "Turn Phase: %s\r\n", GetPhaseName());
        Platform::LogEvent(L"net_message_debug.log", szTmp, uiLen);
    }

    ms_phaseTimeLimit = CalcPhaseTimeLimit();
    GameCore::Game::Processor::BeginPhase(static_cast<int>(ms_lastValidPhase));
    return true;
}

// Linux XP2 RVA 0x2a54f20
const TurnPhaseReferenceVec& Processor::GetTurnPhases() {
    return ms_phaseDefinitions;
}

// Linux XP2 RVA 0x2a54f30
bool Processor::IsAllowTacticalCommands(GameCore::PlayerTypes) {
    const auto* phase = GetCurrentPhaseDefinition();
    if (!phase) return true;
    const auto* segment = phase->GetActiveSegment();
    if (segment) return segment->IsAllowTacticalCommands();
    return true;
}

// Linux XP2 RVA 0x2a54f60
GameCore::TurnSegmentTypes Processor::GetCurrentTurnSegment() {
    const auto* phase = GetCurrentPhaseDefinition();
    if (phase) {
        if (const auto* segment = phase->GetActiveSegment())
            return static_cast<GameCore::TurnSegmentTypes>(segment->GetTurnSegmentTypeHash());
    }
    return static_cast<GameCore::TurnSegmentTypes>(-1);
}

// Linux XP2 RVA 0x2a54f90
bool Processor::IsTurnSegmentDisabled(GameCore::TurnSegmentTypes segment) {
    const int index = static_cast<int>(GameCore::Types::GetIndex(segment));
    bool disabled = true;
    if (index >= 0 && static_cast<uint32>(index) < ms_TurnSegmentsDisabled.get().size())
        disabled = ms_TurnSegmentsDisabled[index];
    return disabled;
}

// Linux XP2 RVA 0x2a54fe0
const char* Processor::GetPhaseName() {
    const auto* phase = GetCurrentPhaseDefinition();
    if (!phase) return nullptr;
    const auto* segment = phase->GetActiveSegment();
    return segment ? segment->GetName() : nullptr;
}

// Linux XP2 RVA 0x2a55010
uint32 Processor::CalcPhaseTimeLimit() {
    const auto& currentPhase = GetCurrentPhaseDefinition();
    if (currentPhase) {
        const auto& segmentData = currentPhase->GetActiveSegment();
        if (segmentData) {
            uint32 maxCities = 0;
            uint32 maxUnits = 0;
            bool civicsChange = false;
            for (GameCore::Player::Instance* pkLoopPlayer :
                 GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
                if (pkLoopPlayer->IsHuman()) {
                    if (maxCities < pkLoopPlayer->GetCities().GetCount())
                        maxCities = pkLoopPlayer->GetCities().GetCount();
                    if (pkLoopPlayer->GetUnits().GetCount() > maxUnits)
                        maxUnits = pkLoopPlayer->GetUnits().GetCount();
                    if (IsAllowStrategicCommands(pkLoopPlayer->GetID()) &&
                        (GameCore::Reporting::Notification::Manager::Get().HasEndTurnBlocking(
                             static_cast<GameCore::EndTurnBlockingTypes>(0xa0064eea), pkLoopPlayer->GetID()) ||
                         GameCore::Reporting::Notification::Manager::Get().HasEndTurnBlocking(
                             GameCore::EndTurnBlockingTypes::ENDTURN_BLOCKING_CONSIDER_GOVERNMENT_CHANGE,
                             pkLoopPlayer->GetID()) ||
                         GameCore::Reporting::Notification::Manager::Get().HasEndTurnBlocking(
                             GameCore::EndTurnBlockingTypes::ENDTURN_BLOCKING_CIVIC,
                             pkLoopPlayer->GetID()))) {
                        civicsChange = true;
                    }
                }
            }
            uint32 phaseTurnTime = segmentData->GetTimeLimit_Base();
            phaseTurnTime += maxCities * segmentData->GetTimeLimit_PerCity();
            phaseTurnTime += maxUnits * segmentData->GetTimeLimit_PerUnit();
            phaseTurnTime += civicsChange ? 30u : 0u;
            return phaseTurnTime;
        }
    }
    return 0;
}

// Linux XP2 RVA 0x2a55220
int Processor::GetCurrentPhase() {
    return ms_currentPhase;
}

// Linux XP2 RVA 0x2a55230
const GameCore::Definition::TurnPhaseReference Processor::GetCurrentPhaseDefinition() {
    return ms_currentPhase == -1 ? nullptr : ms_phaseDefinitions[ms_currentPhase];
}

// Linux XP2 RVA 0x2a55260
bool Processor::IsAllowStrategicCommands(GameCore::PlayerTypes) {
    const auto* phase = GetCurrentPhaseDefinition();
    if (!phase) return true;
    const auto* segment = phase->GetActiveSegment();
    if (segment) return segment->IsAllowStrategicCommands();
    return true;
}

// Linux XP2 RVA 0x2a55290
bool Processor::IsAllowTurnUnready(GameCore::PlayerTypes) {
    const auto* phase = GetCurrentPhaseDefinition();
    if (!phase) return true;
    const auto* segment = phase->GetActiveSegment();
    if (segment) return segment->IsAllowTurnUnready();
    return true;
}

// Linux XP2 RVA 0x2a552c0
bool Processor::HasDynamicTurnPhases() {
    const auto& phaseDefinitions = ms_phaseDefinitions;
    auto phase = phaseDefinitions.begin();
    const auto end = phaseDefinitions.end();
    for (; phase != end; ++phase) {
        if (*phase && (*phase)->GetTurnModeHash() == 0xbe9088c4) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a55320
GameCore::TurnModeTypes Processor::GetPhaseTurnMode() {
    const auto* phase = GetCurrentPhaseDefinition();
    return phase ? static_cast<GameCore::TurnModeTypes>(phase->GetTurnModeHash())
                 : GameCore::TurnModeTypes::TURNMODE_SEQUENTIAL;
}

// Linux XP2 RVA 0x2a55340
const char* Processor::GetPhaseSound() {
    const auto* phase = GetCurrentPhaseDefinition();
    if (!phase) return nullptr;
    const auto* segment = phase->GetActiveSegment();
    return segment ? segment->GetSound() : nullptr;
}

// Linux XP2 RVA 0x2a55370
uint32 Processor::GetPhaseTimeLimit() {
    return ms_phaseTimeLimit;
}

// Linux XP2 RVA 0x2a55380
void Processor::SetTurnSegmentDisabled(GameCore::TurnSegmentTypes segment, bool disabled) {
    const int index = static_cast<int>(GameCore::Types::GetIndex(segment));
    if (index > 0 && static_cast<uint32>(index) < ms_TurnSegmentsDisabled.get().size())
        ms_TurnSegmentsDisabled[index] = disabled;
}

// Linux XP2 RVA 0x2a553c0
bool Processor::IsCurrentTurnSegment(GameCore::TurnSegmentTypes segment) {
    return GetCurrentTurnSegment() == segment;
}

// Linux XP2 RVA 0x2a553d0
const char* Processor::GetCurrentTurnSegmentName() {
    const auto* phase = GetCurrentPhaseDefinition();
    if (!phase) return nullptr;
    const auto* segment = phase->GetActiveSegment();
    return segment ? segment->GetName() : nullptr;
}

} // namespace GameCore::Phase
