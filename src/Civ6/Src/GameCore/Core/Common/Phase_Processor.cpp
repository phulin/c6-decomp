#include "CivTech/Libs/Types/Types_Vector.h"

#include <EASTL/sort.h>

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnSegment.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/Core/Common/Game_Processor.h"

#include "Civ6/Src/GameCore/Core/Common/Phase_Processor.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"

#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"

#include "CivTech/Libs/Platform/Common/Platform_Assert.h"

#include "CivTech/Libs/Platform/Common/Platform_dprintf.h"

#include "CivTech/Libs/Platform/Common/Platform_Log.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

static constexpr const char* kSourceFile = C6_GAME_FILE(R"(Core\Common\Phase_Processor.cpp)", "Core/Common/Phase_Processor.cpp");

#include "CivTech/Libs/Platform/Common/Platform_String.h"

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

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

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/String/Common/String_Base.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_Buffer.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

#include "CivTech/Libs/Database/include/Database_Interfaces.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"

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
            LOG_EVENT(L"net_message_debug.log", kSourceFile, 129,
                      "Performing End-of-Tactical Phase Unit Automation.\r\n");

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
        if (phaseIdx == desiredPhaseIdx) {
            {
                const auto nextPhase =
                    static_cast<GameCore::TurnSegmentTypes>((*nextPhaseItr)->GetActiveSegmentTypeHash());
                if (!IsTurnSegmentDisabled(nextPhase)) break;
            }
            ++desiredPhaseIdx;
        }
    }

    if (nextPhaseItr == turnPhases.end()) {
        LOG_EVENT(L"net_message_debug.log", kSourceFile, 173,
                  "Turn Phase: End of Game Turn\r\n");
        return false;
    }

    ms_currentPhase = desiredPhaseIdx;
    LOG_EVENT(L"net_message_debug.log", kSourceFile, 180,
              "Turn Phase: %s\r\n", GetPhaseName());

    ms_phaseTimeLimit = CalcPhaseTimeLimit();
    GameCore::Game::Processor::BeginPhase(static_cast<int>(ms_lastValidPhase));
    return true;
}

// Linux XP2 RVA 0x2a55220
int Processor::GetCurrentPhase() {
    return ms_currentPhase;
}

// Linux XP2 RVA 0x2a54f20
const TurnPhaseReferenceVec& Processor::GetTurnPhases() {
    return ms_phaseDefinitions;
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

// Linux XP2 RVA 0x2a54f30
bool Processor::IsAllowTacticalCommands(GameCore::PlayerTypes) {
    const auto* phase = GetCurrentPhaseDefinition();
    if (!phase) return true;
    const auto* segment = phase->GetActiveSegment();
    if (segment) return segment->IsAllowTacticalCommands();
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

// Linux XP2 RVA 0x2a54fe0
const char* Processor::GetPhaseName() {
    const auto* phase = GetCurrentPhaseDefinition();
    if (!phase) return nullptr;
    const auto* segment = phase->GetActiveSegment();
    return segment ? segment->GetName() : nullptr;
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

// Linux XP2 RVA 0x2a54f90
bool Processor::IsTurnSegmentDisabled(GameCore::TurnSegmentTypes segment) {
    const int index = static_cast<int>(GameCore::Types::GetIndex(segment));
    bool disabled = true;
    if (index >= 0 && static_cast<uint32>(index) < ms_TurnSegmentsDisabled.get().size())
        disabled = ms_TurnSegmentsDisabled[index];
    return disabled;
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
                    if (pkLoopPlayer->GetCities().GetCount() > maxCities)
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

// Linux XP2 RVA 0x2a54700
void Processor::InitializeTurnPhaseData() {
    const auto& kConfiguration = *GameCore::Context::Globals::GetConfiguration();
    ms_phaseDefinitions.clear();
    const auto& turnPhases = GameCore::Definitions::GetTurnPhaseDefinitions();
    for (const auto& turnPhase : turnPhases) {
        if (static_cast<GameCore::TurnPhaseTypes>(turnPhase->GetTurnPhaseTypeHash()) ==
            kConfiguration.GetTurnPhaseType()) {
            ms_phaseDefinitions.push_back(turnPhase);
        }
    }
    // Linux XP2 RVA 0x2a55800
    auto sortOnPhaseOrder = [](const GameCore::Definition::TurnPhase* const& left,
                               const GameCore::Definition::TurnPhase* const& right) {
        return left->GetPhaseOrder() < right->GetPhaseOrder();
    };
    eastl::sort(ms_phaseDefinitions.begin(), ms_phaseDefinitions.end(), sortOnPhaseOrder);
}

} // namespace GameCore::Phase
