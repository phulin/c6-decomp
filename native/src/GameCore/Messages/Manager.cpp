#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Messages/MessageMap.hpp"
#include "GameCore/Messages/MessageQueue.hpp"
#include "GameCore/Messages/MessageEntry.hpp"
#include "GameCore/Messages/BaseMessage.hpp"
#include "GameCore/Messages/BaseMessage.inl"
#include "GameCore/Messages/PlayerRetire.hpp"
#include "GameCore/Messages/PlayerTurnComplete.hpp"
#include "GameCore/Messages/GameTurnComplete.hpp"
#include "GameCore/Messages/PlayerTurnUnready.hpp"
#include "GameCore/Messages/UnitOperation.hpp"
#include "GameCore/Messages/UnitCommand.hpp"
#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Messages/CityCommand.hpp"
#include "GameCore/Messages/PlayerOperation.hpp"
#include "GameCore/Messages/CivicsCommand.hpp"
#include "GameCore/Messages/DiplomacyStatement.hpp"
#include "GameCore/Messages/DiplomacySession.hpp"
#include "GameCore/Messages/DiplomacyAction.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
#include "GameCore/Messages/PlayerConnectionChange.hpp"
#include "GameCore/Messages/PlayerSwap.hpp"
#include "GameCore/Messages/PlayerSnapshotStatus.hpp"
#include "GameCore/Messages/GameUpdate.hpp"
#include "GameCore/Messages/GamePaused.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Events/TurnRequest/RequestSubTypes.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "Data/TypedVariantVectorMap.hpp"
#include "Platform/HeapAllocator.hpp"
#include "Platform/HeapAllocator.inl"
#include "Platform/Logging.hpp"
#include "Platform/Memory.hpp"
#include "Platform/String.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.hpp"
#include "Serialization/OStream.inl"
#include "Serialization/MemoryIStream.hpp"
#include "Serialization/MemoryOStream.hpp"

namespace Platform { void* memcpy(void*, const void*, size_t); }

namespace GameCore::Messages {
static void WriteRecordQueueEntry(Serialization::OStream&, const GameCore::Messages::MessageEntry&);
namespace {
MessageMap ms_MessageMap;
MessageQueue ms_kMessageQueue;
MessageQueue ms_kMessageRecordQueue;
bool ms_bIsExecutingMessage = false;
bool ms_bRecording = false;
bool ms_bPlayback = false;
bool ms_bHasDoneInitialRecordingWrite = false;
bool ms_bRecordQueueCanPlayback = false;
const uint RECORD_STREAM_VERSION = 1;
}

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
        if (iter->second) delete iter->second;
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
    const uint hash = ourNewMessage.GetHash();
    auto iter = ms_MessageMap.find(hash);
    if (iter == ms_MessageMap.end()) {
        GameCore::Messages::BaseMessage* newMessageType = ourNewMessage.CreateMessage();
        ms_MessageMap[newMessageType->GetHash()] = newMessageType;
    }
}

// Linux XP2 RVA 0x2d23df0
void Manager::BroadcastMessage(GameCore::Messages::BaseMessage& msg) {
    messageSendFunction sendFunction(&Manager::BroadcastMessage);
    HandleSendTurnUnready(msg, sendFunction);

    char szDebugLog[1024];
    const int debugLogSize = 1024;
    msg.DebugPrint(szDebugLog, debugLogSize);
    char szTmp[0x117];
    unsigned long globalTimestampEnable = 1;
    unsigned long globalDisplayAssertEnable = 1;
    Platform::GetLoggingOptions(globalTimestampEnable, globalDisplayAssertEnable);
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
            const unsigned long bufferSize = uiTotalLength;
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

    Platform::HeapAllocator<51, 0> allocator;
    Serialization::MemoryOStream outStream(allocator, 0x400);
    msg.PutInBuffer(outStream);
    GameCore::Context::Globals::GetEngineUtility()->SendMessage(outStream);
}

// Linux XP2 RVA 0x2d24090
bool Manager::HandleSendTurnUnready(
    GameCore::Messages::BaseMessage& msg,
    GameCore::Messages::messageSendFunction sendFunction) {
    if (!msg.GetUnreadiesTurn()) return false;
    GameCore::PlayerTypes localPlayerID = GameCore::Context::Globals::GetLocalPlayer();
    if (localPlayerID == GameCore::PlayerTypes::NO_PLAYER) return false;
    GameCore::Player::Instance& localPlayer =
        GameCore::Context::Globals::GetPlayer(localPlayerID);
    if (!localPlayer.CanUnreadyTurn()) return false;
    if (!GameCore::Player::Processor::RequestTurnUnready(
            localPlayer, GameCore::Events::TurnRequest::RequestSubTypes::APP_UI)) {
        return false;
    }
    GameCore::Messages::PlayerTurnUnready unreadyMsg(localPlayerID);
    sendFunction(unreadyMsg);
    return true;
}

// Linux XP2 RVA 0x2d24120
void Manager::SendMessageToLocal(GameCore::Messages::BaseMessage& msg) {
    messageSendFunction sendFunction(&Manager::SendMessageToLocal);
    HandleSendTurnUnready(msg, sendFunction);

    char szDebugLog[1024];
    const int debugLogSize = 1024;
    msg.DebugPrint(szDebugLog, debugLogSize);
    char szTmp[0x117];
    unsigned long globalTimestampEnable = 1;
    unsigned long globalDisplayAssertEnable = 1;
    Platform::GetLoggingOptions(globalTimestampEnable, globalDisplayAssertEnable);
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
            const unsigned long bufferSize = uiTotalLength;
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

    Platform::HeapAllocator<51, 0> allocator;
    Serialization::MemoryOStream outStream(allocator, 0x400);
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
    GameCore::Messages::BaseMessage* newMessageType = msgIter->second;
    newMessageType->SetFromBuffer(inStream);

    char szDebugLog[1024];
    newMessageType->DebugPrint(szDebugLog, 1024);
    unsigned long globalTimestampEnable = 1;
    unsigned long globalDisplayAssertEnable = 1;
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
            const unsigned long bufferSize = uiTotalLength;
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
    newMessageType->Execute();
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
    kEventData.SetVariant(0xa1e5a149, 0x75c04710);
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
    if (!ms_kMessageQueue.size()) return;
    do {
        GameCore::Messages::MessageEntry& kEntry = ms_kMessageQueue.front();
        Serialization::MemoryIStream kStream(kEntry.m_kData.data(), kEntry.m_kData.size());
        ReceiveMessage(kEntry.m_iSender, kStream);
        ms_kMessageQueue.pop_front();
        GameCore::Reporting::Event::Type kEvent(0x9ea4c222);
        GameCore::Reporting::Event::Send(kEvent);
    } while (ms_kMessageQueue.size());
}

// Linux XP2 RVA 0x2d24980
bool Manager::HasPendingMessages() {
    if (ms_kMessageQueue.size()) return true;
    return ms_bPlayback && ms_kMessageRecordQueue.size();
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
        GameCore::Reporting::Event::Type kEvent(0xc43968ee);
        GameCore::Reporting::Event::Send(
            kEvent, GameCore::Game::GetInstance().GetCurrentGameTurn());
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
    if (ms_bPlayback == bState) return false;
    ms_bPlayback = bState;
    if (ms_bPlayback) {
        ms_kMessageQueue.insert(ms_kMessageQueue.end(),
                                ms_kMessageRecordQueue.begin(),
                                ms_kMessageRecordQueue.end());
        ms_kMessageRecordQueue.clear();
    }
    return true;
}

// Linux XP2 RVA 0x2d24ae0
bool Manager::HasPlayback() {
    return ms_bRecordQueueCanPlayback && ms_kMessageRecordQueue.size();
}

// Linux XP2 RVA 0x2d24b10
bool Manager::WriteRecordQueue(Serialization::OStream& out) {
    out << RECORD_STREAM_VERSION;
    uint uiSize = ms_kMessageRecordQueue.size();
    out << uiSize;
    MessageQueue::const_iterator itr = ms_kMessageRecordQueue.begin();
    while (itr != ms_kMessageRecordQueue.end()) {
        WriteRecordQueueEntry(out, *itr);
        ++itr;
    }
    return true;
}

// Linux XP2 RVA 0x2d24c60
bool Manager::ReadRecordQueue(Serialization::IStream& in) {
    uint uiVersion;
    in >> uiVersion;
    if (uiVersion > RECORD_STREAM_VERSION) return false;
    uint uiQueueSize;
    in >> uiQueueSize;
    if (uiQueueSize != static_cast<uint>(-1)) {
        while (uiQueueSize--) {
            GameCore::Messages::MessageEntry& kEntry =
                ms_kMessageRecordQueue.push_back();
            in >> kEntry.m_iSender;
            in >> kEntry.m_uiTimestamp;
            uint uiDataSize;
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
            uint uiDataSize;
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
    return true;
}

// Linux XP2 RVA 0x2d24e40
void Manager::OnSaveComplete(
    int eResult, int, int, bool, Data::TypedVariantKeyedContainer*) {
    if (eResult) {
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
