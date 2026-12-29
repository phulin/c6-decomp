#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Messages { class BaseMessage; }

namespace GameCore::Messages {

using MessageMap = eastl::map<unsigned int, GameCore::Messages::BaseMessage *, eastl::less<unsigned int>, eastl::allocator>;

} // namespace GameCore::Messages

namespace GameCore::Messages { struct MessageEntry; }

namespace GameCore::Messages {

using MessageQueue = eastl::list<GameCore::Messages::MessageEntry, eastl::allocator>;

} // namespace GameCore::Messages

#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.parts/MessageEntry.hpp"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerRetire.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerTurnComplete.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_GameTurnComplete.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerTurnUnready.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_UnitOperation.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_UnitCommand.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityOperation.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityCommand.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerOperations.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CivicsCommand.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyStatement.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacySession.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyAction.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyDeal.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerConnect.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerSwap.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerSnapshotStatus.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_GameUpdate.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_GamePaused.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/HeapAllocator.inl"
#include "Reconstruction/src/Platform/Logging.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Platform/String.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "Reconstruction/inc/Serialization/MemoryIStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_MemoryStreams.h"
#include "Reconstruction/src/Serialization/MemoryOStream.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstanceProposal.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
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
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Request.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.parts/Command.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.parts/Request.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/CacheEventStreamID.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/HashID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Reconstruction/auto/GameCore/Interfaces/IEngineUtility1.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.parts/Command.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.parts/Request.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Request.auto.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/Allocator.auto.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace Platform { void* memcpy(void*, const void*, size_t); }

namespace GameCore::Messages {
static void WriteRecordQueueEntry(Serialization::OStream&, const GameCore::Messages::MessageEntry&);
static MessageMap ms_MessageMap;
static MessageQueue ms_kMessageQueue;
static MessageQueue ms_kMessageRecordQueue;
static bool ms_bIsExecutingMessage = false;
static bool ms_bRecording = false;
static bool ms_bPlayback = false;
static bool ms_bHasDoneInitialRecordingWrite = false;
static bool ms_bRecordQueueCanPlayback = false;
static const uint RECORD_STREAM_VERSION = 1;
static Platform::HeapAllocator<51, 0> ms_outMsgAlloc;

// Linux XP2 RVA 0x2d23910
void Manager::Initialize(GameCore::Game::Instance*) {
    Uninitialize();
    RegisterMessage(PlayerRetire{});
    RegisterMessage(PlayerTurnComplete{});
    RegisterMessage(GameTurnComplete{});
    RegisterMessage(PlayerTurnUnready{});
    RegisterMessage(UnitOperation{});
    RegisterMessage(UnitCommand{});
    RegisterMessage(CityOperation{});
    RegisterMessage(CityCommand{});
    RegisterMessage(PlayerOperation{});
    RegisterMessage(CivicsCommand{});
    RegisterMessage(DiplomacyStatement{});
    RegisterMessage(DiplomacySession{});
    RegisterMessage(DiplomacyAction{});
    RegisterMessage(DiplomacyDeal{});
    RegisterMessage(PlayerConnectionChange{});
    RegisterMessage(PlayerSwap{});
    RegisterMessage(PlayerSnapshotStatus{});
    RegisterMessage(GameUpdate{});
    RegisterMessage(GamePaused{});
}

// Linux XP2 RVA 0x2d23c80
void Manager::Uninitialize() {
    for (auto iter = ms_MessageMap.begin(); iter != ms_MessageMap.end(); ++iter) {
        GameCore::Messages::BaseMessage* message = iter->second;
        if (message) delete message;
    }
    ms_MessageMap.clear();
    ms_bIsExecutingMessage = false;
    ms_kMessageQueue.clear();
    ms_kMessageRecordQueue.clear();
    ms_bRecording = false;
    ms_bPlayback = false;
    ms_bHasDoneInitialRecordingWrite = false;
    ms_bRecordQueueCanPlayback = false;
}

// Linux XP2 RVA 0x2d23d60
void Manager::RegisterMessage(const GameCore::Messages::BaseMessage& newMessage) {
    GameCore::Messages::BaseMessage& ourNewMessage =
        const_cast<GameCore::Messages::BaseMessage&>(newMessage);
    auto iter = ms_MessageMap.find(ourNewMessage.GetHash());
    if (iter != ms_MessageMap.end()) return;
    GameCore::Messages::BaseMessage* newMessageType = ourNewMessage.CreateMessage();
    uint hash = newMessageType->GetHash();
    ms_MessageMap[hash] = newMessageType;
}

// Linux XP2 RVA 0x2d23df0
void Manager::BroadcastMessage(GameCore::Messages::BaseMessage& msg) {
    HandleSendTurnUnready(msg, messageSendFunction(&Manager::BroadcastMessage));

    const int debugLogSize = 1024;
    char szDebugLog[debugLogSize];
    msg.DebugPrint(szDebugLog, debugLogSize);
    {
        std::uint64_t globalTimestampEnable = 1;
        std::uint64_t globalDisplayAssertEnable = 1;
        Platform::GetLoggingOptions(globalTimestampEnable, globalDisplayAssertEnable);
        char szTmp[0x117];
        if (globalTimestampEnable) {
            Platform::DateTime time;
            Platform::LocalTimeFromEpoch(&time, Platform::GetSecondsSinceEpoch());
            uint uiLen = Platform::vscprintf_dargs("GameCore SEND: %s\r\n", szDebugLog);
            const uint uiMaxBufferSize = 0x17;
            const uint uiTimestampLength = Platform::snprintf(
                szTmp, uiMaxBufferSize, "[%04d-%02d-%02d %02d:%02d:%02d]\t",
                time.Year, time.Month, time.Day, time.Hour, time.Minute, time.Second);
            uiLen += uiTimestampLength;
            if (uiLen >= 0x118) {
                const uint uiTotalLength = uiLen + 1;
                const std::uint64_t bufferSize = uiTotalLength;
                char* szHeapTmp = static_cast<char*>(Platform::Malloc(
                    bufferSize,
                    "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.cpp",
                    0x99, 3, 0));
                char* szHeapTmp2 = static_cast<char*>(Platform::Malloc(
                    bufferSize,
                    "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.cpp",
                    0x99, 3, 0));
                Platform::memset(szHeapTmp, 0, bufferSize);
                Platform::memset(szHeapTmp2, 0, bufferSize);
                const uint uiFullLength = uiLen;
                Platform::snprintf(szHeapTmp, uiFullLength, "GameCore SEND: %s\r\n", szDebugLog);
                Platform::strncat(szHeapTmp2, szTmp, uiFullLength);
                Platform::strncat(szHeapTmp2, szHeapTmp, uiFullLength);
                Platform::LogEvent(L"net_message_debug.log", szHeapTmp2, uiLen);
                Platform::Free(szHeapTmp);
                Platform::Free(szHeapTmp2);
            } else {
                char szTmp2[0x100];
                Platform::snprintf(szTmp2, sizeof(szTmp2), "GameCore SEND: %s\r\n", szDebugLog);
                Platform::strncat(szTmp, szTmp2, 0x117 - uiTimestampLength);
                Platform::LogEvent(L"net_message_debug.log", szTmp, uiLen);
            }
        } else {
            const int uiLen = Platform::snprintf(
                szTmp, 0x117, "GameCore SEND: %s\r\n", szDebugLog);
            Platform::LogEvent(L"net_message_debug.log", szTmp,
                               static_cast<unsigned int>(uiLen));
        }
    }

    Serialization::MemoryOStream outStream(ms_outMsgAlloc, 0x400);
    msg.PutInBuffer(outStream);
    GameCore::Context::Globals::GetEngineUtility()->SendMessage(outStream);
}

// Linux XP2 RVA 0x2d24090
bool Manager::HandleSendTurnUnready(
    GameCore::Messages::BaseMessage& msg,
    GameCore::Messages::messageSendFunction sendFunction) {
    if (!msg.GetUnreadiesTurn()) return false;
    GameCore::PlayerTypes localPlayerID = GameCore::Context::Globals::GetLocalPlayer();
    if (localPlayerID != GameCore::PlayerTypes::NO_PLAYER) {
        GameCore::Player::Instance& localPlayer =
            GameCore::Context::Globals::GetPlayer(localPlayerID);
        if (!localPlayer.CanUnreadyTurn() || !GameCore::Player::Processor::RequestTurnUnready(
                localPlayer, GameCore::Events::TurnRequest::RequestSubTypes::APP_UI)) return false;
        GameCore::Messages::PlayerTurnUnready unreadyMsg(localPlayerID);
        sendFunction(unreadyMsg);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d24120
void Manager::SendMessageToLocal(GameCore::Messages::BaseMessage& msg) {
    HandleSendTurnUnready(msg, messageSendFunction(&Manager::SendMessageToLocal));

    const int debugLogSize = 1024;
    char szDebugLog[debugLogSize];
    msg.DebugPrint(szDebugLog, debugLogSize);
    {
        std::uint64_t globalTimestampEnable = 1;
        std::uint64_t globalDisplayAssertEnable = 1;
        Platform::GetLoggingOptions(globalTimestampEnable, globalDisplayAssertEnable);
        char szTmp[0x117];
        if (globalTimestampEnable) {
            Platform::DateTime time;
            Platform::LocalTimeFromEpoch(&time, Platform::GetSecondsSinceEpoch());
            uint uiLen = Platform::vscprintf_dargs("GameCore SEND To LOCAL: %s\r\n", szDebugLog);
            const uint uiMaxBufferSize = 0x17;
            const uint uiTimestampLength = Platform::snprintf(
                szTmp, uiMaxBufferSize, "[%04d-%02d-%02d %02d:%02d:%02d]\t",
                time.Year, time.Month, time.Day, time.Hour, time.Minute, time.Second);
            uiLen += uiTimestampLength;
            if (uiLen >= 0x118) {
                const uint uiTotalLength = uiLen + 1;
                const std::uint64_t bufferSize = uiTotalLength;
                char* szHeapTmp = static_cast<char*>(Platform::Malloc(
                    bufferSize,
                    "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.cpp",
                    0xab, 3, 0));
                char* szHeapTmp2 = static_cast<char*>(Platform::Malloc(
                    bufferSize,
                    "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.cpp",
                    0xab, 3, 0));
                Platform::memset(szHeapTmp, 0, bufferSize);
                Platform::memset(szHeapTmp2, 0, bufferSize);
                const uint uiFullLength = uiLen;
                Platform::snprintf(szHeapTmp, uiFullLength,
                                   "GameCore SEND To LOCAL: %s\r\n", szDebugLog);
                Platform::strncat(szHeapTmp2, szTmp, uiFullLength);
                Platform::strncat(szHeapTmp2, szHeapTmp, uiFullLength);
                Platform::LogEvent(L"net_message_debug.log", szHeapTmp2, uiLen);
                Platform::Free(szHeapTmp);
                Platform::Free(szHeapTmp2);
            } else {
                char szTmp2[0x100];
                Platform::snprintf(szTmp2, sizeof(szTmp2),
                                   "GameCore SEND To LOCAL: %s\r\n", szDebugLog);
                Platform::strncat(szTmp, szTmp2, 0x117 - uiTimestampLength);
                Platform::LogEvent(L"net_message_debug.log", szTmp, uiLen);
            }
        } else {
            const int uiLen = Platform::snprintf(
                szTmp, 0x117, "GameCore SEND To LOCAL: %s\r\n", szDebugLog);
            Platform::LogEvent(L"net_message_debug.log", szTmp,
                               static_cast<unsigned int>(uiLen));
        }
    }

    Serialization::MemoryOStream outStream(ms_outMsgAlloc, 0x400);
    msg.PutInBuffer(outStream);
    GameCore::Context::Globals::GetEngineUtility()->SendMessageToLocal(outStream);
}

// Linux XP2 RVA 0x2d243c0
void Manager::ReceiveMessage(int sender, Serialization::MemoryIStream& inStream) {
    uint msgHashType;
    inStream >> msgHashType;
    inStream.SetOffset(0);
    auto msgIter = ms_MessageMap.find(msgHashType);
    if (msgIter == ms_MessageMap.end()) return;
    msgIter->second->SetFromBuffer(inStream);

    char szDebugLog[1024];
    msgIter->second->DebugPrint(szDebugLog, 1024);
    std::uint64_t globalTimestampEnable = 1;
    std::uint64_t globalDisplayAssertEnable = 1;
    Platform::GetLoggingOptions(globalTimestampEnable, globalDisplayAssertEnable);
    char szTmp[0x117];
    if (globalTimestampEnable) {
        Platform::DateTime time;
        Platform::LocalTimeFromEpoch(&time, Platform::GetSecondsSinceEpoch());
        uint uiLen = Platform::vscprintf_dargs(
            "GameCore RECV (%i): %s\r\n", sender, szDebugLog);
        const uint uiMaxBufferSize = 0x17;
        const uint uiTimestampLength = Platform::snprintf(
            szTmp, uiMaxBufferSize, "[%04d-%02d-%02d %02d:%02d:%02d]\t",
            time.Year, time.Month, time.Day, time.Hour, time.Minute, time.Second);
        uiLen += uiTimestampLength;
        if (uiLen >= 0x118) {
            const uint uiTotalLength = uiLen + 1;
            const std::uint64_t bufferSize = uiTotalLength;
            char* szHeapTmp = static_cast<char*>(Platform::Malloc(
                bufferSize,
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.cpp",
                0xcc, 3, 0));
            char* szHeapTmp2 = static_cast<char*>(Platform::Malloc(
                bufferSize,
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.cpp",
                0xcc, 3, 0));
            Platform::memset(szHeapTmp, 0, bufferSize);
            Platform::memset(szHeapTmp2, 0, bufferSize);
            const uint uiFullLength = uiLen;
            Platform::snprintf(szHeapTmp, uiFullLength,
                               "GameCore RECV (%i): %s\r\n", sender, szDebugLog);
            Platform::strncat(szHeapTmp2, szTmp, uiFullLength);
            Platform::strncat(szHeapTmp2, szHeapTmp, uiFullLength);
            Platform::LogEvent(L"net_message_debug.log", szHeapTmp2, uiLen);
            Platform::Free(szHeapTmp);
            Platform::Free(szHeapTmp2);
        } else {
            char szTmp2[0x100];
            Platform::snprintf(szTmp2, sizeof(szTmp2),
                               "GameCore RECV (%i): %s\r\n", sender, szDebugLog);
            Platform::strncat(szTmp, szTmp2, 0x117 - uiTimestampLength);
            Platform::LogEvent(L"net_message_debug.log", szTmp, uiLen);
        }
    } else {
        const int uiLen = Platform::snprintf(
            szTmp, 0x117, "GameCore RECV (%i): %s\r\n", sender, szDebugLog);
        Platform::LogEvent(L"net_message_debug.log", szTmp,
                           static_cast<unsigned int>(uiLen));
    }

    ms_bIsExecutingMessage = true;
    msgIter->second->Execute();
    ms_bIsExecutingMessage = false;
}

// Linux XP2 RVA 0x2d246a0
void Manager::QueueMessage(int sender, Serialization::MemoryIStream& inStream) {
    const size_t uiSize = inStream.GetSize();
    if (!uiSize) return;
    GameCore::Messages::MessageEntry& kEntry = ms_kMessageQueue.push_back();
    kEntry.m_iSender = sender;
    kEntry.m_kData.resize(uiSize);
    Platform::memcpy(kEntry.m_kData.data(), inStream.GetBytes(), uiSize);
    ms_bRecordQueueCanPlayback = false;
    if (!ms_bRecording) return;

    GameCore::Messages::MessageEntry& kEntry2 = ms_kMessageRecordQueue.push_back();
    kEntry2.m_iSender = sender;
    kEntry2.m_kData.resize(uiSize);
    Platform::memcpy(kEntry2.m_kData.data(), inStream.GetBytes(), uiSize);

    Platform::HeapAllocator<45, 0> kAllocator;
    Serialization::MemoryOStream kStream(kAllocator, 0x400);
    if (!ms_bHasDoneInitialRecordingWrite) {
        WriteRecordQueueHeader(kStream);
        ms_bHasDoneInitialRecordingWrite = true;
    }
    WriteLastRecordQueueEntry(kStream);
    Data::TypedVariantVectorMap kEventData;
    kEventData.SetVariant(0xa1e5a149, static_cast<uint>(0x75c04710));
    kEventData.SetVariant(0x82966bf0, kStream.GetBytes(), kStream.GetOffset());
    GameCore::Reporting::Event::Send(0xef48b524, kEventData);
}

// Linux XP2 RVA 0x2d24840
bool Manager::WriteRecordQueueHeader(Serialization::OStream& out) {
    out << RECORD_STREAM_VERSION;
    uint uiQueueSize = static_cast<uint>(-1);
    out << uiQueueSize;
    return true;
}

// Linux XP2 RVA 0x2d24880
bool Manager::WriteLastRecordQueueEntry(Serialization::OStream& out) {
    WriteRecordQueueEntry(out, ms_kMessageRecordQueue.back());
    return true;
}

// Linux XP2 RVA 0x2d248a0
void Manager::ProcessMessages() {
    while (ms_kMessageQueue.size()) {
        GameCore::Messages::MessageEntry& kEntry = ms_kMessageQueue.front();
        Serialization::MemoryIStream kStream(kEntry.m_kData.data(), kEntry.m_kData.size());
        ReceiveMessage(kEntry.m_iSender, kStream);
        ms_kMessageQueue.pop_front();
        GameCore::Reporting::Event::Send(0x9ea4c222);
    }
}

// Linux XP2 RVA 0x2d24980
bool Manager::HasPendingMessages() {
    if (ms_kMessageQueue.size()) return true;
    if (ms_bPlayback) return ms_kMessageRecordQueue.size();
    return false;
}

// Linux XP2 RVA 0x2d249c0
bool Manager::IsExecutingMessage() {
    return ms_bIsExecutingMessage;
}

// Linux XP2 RVA 0x2d249d0
bool Manager::IsRecording() {
    return ms_bRecording;
}

// Linux XP2 RVA 0x2d249e0
void Manager::SetRecording(bool bState) {
    if (ms_bRecording == bState) return;
    ms_bRecording = bState;
    if (ms_bRecording) {
        GameCore::Reporting::Event::Send(
            0xc43968ee,
            GameCore::Game::GetInstance().GetCurrentGameTurn());
    }
}

// Linux XP2 RVA 0x2d24a20
void Manager::ClearRecordingQueue() {
    ms_kMessageRecordQueue.clear();
}

// Linux XP2 RVA 0x2d24a30
bool Manager::IsPlayback() {
    return ms_bPlayback;
}

// Linux XP2 RVA 0x2d24a40
bool Manager::SetPlayback(bool bState) {
    if (bState != ms_bPlayback) {
        ms_bPlayback = bState;
        if (ms_bPlayback) {
            ms_kMessageQueue.insert(ms_kMessageQueue.end(),
                                    ms_kMessageRecordQueue.begin(),
                                    ms_kMessageRecordQueue.end());
            ms_kMessageRecordQueue.clear();
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d24ae0
bool Manager::HasPlayback() {
    if (!ms_bRecordQueueCanPlayback) return false;
    if (ms_kMessageRecordQueue.size() != 0) return true;
    return false;
}

// Linux XP2 RVA 0x2d24b10
bool Manager::WriteRecordQueue(Serialization::OStream& out) {
    bool bResult = true;
    out << RECORD_STREAM_VERSION;
    out << ms_kMessageRecordQueue.size();
    MessageQueue::const_iterator itr = ms_kMessageRecordQueue.begin();
    while (itr != ms_kMessageRecordQueue.end()) {
        WriteRecordQueueEntry(out, *itr);
        ++itr;
    }
    return bResult;
}

// Linux XP2 RVA 0x2d24c60
bool Manager::ReadRecordQueue(Serialization::IStream& in) {
    bool bResult = false;
    uint uiVersion;
    in >> uiVersion;
    if (uiVersion > RECORD_STREAM_VERSION) return bResult;
    uint uiDataSize;
    uint uiQueueSize = 0;
    in >> uiQueueSize;
    if (uiQueueSize != static_cast<uint>(-1)) {
        while (uiQueueSize--) {
            GameCore::Messages::MessageEntry& kEntry =
                ms_kMessageRecordQueue.push_back();
            in >> kEntry.m_iSender;
            in >> kEntry.m_uiTimestamp;
            in >> uiDataSize;
            kEntry.m_kData.resize(uiDataSize);
            Serialization::IStream::ReadRequest kRequest(
                kEntry.m_kData.size(), 0x10);
            in.Read(kRequest, kEntry.m_kData.data(), kEntry.m_kData.size());
        }
    } else {
        uint uiSizeLeft = in.GetSizeLeft();
        while (uiSizeLeft) {
            GameCore::Messages::MessageEntry& kEntry =
                ms_kMessageRecordQueue.push_back();
            in >> kEntry.m_iSender;
            in >> kEntry.m_uiTimestamp;
            in >> uiDataSize;
            kEntry.m_kData.resize(uiDataSize);
            Serialization::IStream::ReadRequest kRequest(
                kEntry.m_kData.size(), 0x10);
            in.Read(kRequest, kEntry.m_kData.data(), kEntry.m_kData.size());
            const uint uiEntrySize = uiDataSize + 0xc;
            uiSizeLeft = uiSizeLeft < uiEntrySize ? 0 : uiSizeLeft - uiEntrySize;
        }
    }
    ms_bRecordQueueCanPlayback = true;
    bResult = true;
    return bResult;
}

// Linux XP2 RVA 0x2d24e40
void Manager::OnSaveComplete(
    int, int, int, bool bIsAutosave, Data::TypedVariantKeyedContainer*) {
    if (bIsAutosave) {
        ms_bHasDoneInitialRecordingWrite = false;
        ClearRecordingQueue();
    }
}

// Static in the original message manager translation unit.
static void WriteRecordQueueEntry(
    Serialization::OStream& out,
    const GameCore::Messages::MessageEntry& entry) {
    out << entry.m_iSender;
    out << entry.m_uiTimestamp;
    uint uiSize = entry.m_kData.size();
    out << uiSize;
    out.Write(entry.m_kData.data(), entry.m_kData.size());
}

} // namespace GameCore::Messages
