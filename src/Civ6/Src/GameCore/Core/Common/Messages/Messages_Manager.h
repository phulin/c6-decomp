#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Messages { class BaseMessage; }

#include "CivTech/Libs/Types/Types_FastDelegate.h"

namespace GameCore::Messages {

using messageSendFunction = fastdelegate::FastDelegate1<GameCore::Messages::BaseMessage &, void>;

} // namespace GameCore::Messages

namespace Data { class TypedVariantKeyedContainer; }
namespace GameCore::Game { class Instance; }
namespace GameCore::Messages { class BaseMessage; }
namespace Serialization { class IStream; }
namespace Serialization { class MemoryIStream; }
namespace Serialization { class OStream; }

namespace GameCore::Messages {

class Manager {
public:
    // XP2 declaration 0x2d23910
    static void Initialize(GameCore::Game::Instance * pkParent);
    // XP2 declaration 0x2d23c80
    static void Uninitialize();
    // XP2 declaration 0x2d23d60
    static void RegisterMessage(const GameCore::Messages::BaseMessage & newMessage);
    // XP2 declaration 0x2d23df0
    static void BroadcastMessage(GameCore::Messages::BaseMessage & msg);
    // XP2 declaration 0x2d24120
    static void SendMessageToLocal(GameCore::Messages::BaseMessage & msg);
    // XP2 declaration 0x2d243c0
    static void ReceiveMessage(int sender, ::Serialization::MemoryIStream & inStream);
    // XP2 declaration 0x2d246a0
    static void QueueMessage(int sender, ::Serialization::MemoryIStream & inStream);
    // XP2 declaration 0x2d248a0
    static void ProcessMessages();
    // XP2 declaration 0x2d24980
    static bool HasPendingMessages();
    // XP2 declaration 0x2d249c0
    static bool IsExecutingMessage();
    // XP2 declaration 0x2d249d0
    static bool IsRecording();
    // XP2 declaration 0x2d249e0
    static void SetRecording(bool bState);
    // XP2 declaration 0x2d24a20
    static void ClearRecordingQueue();
    // XP2 declaration 0x2d24a30
    static bool IsPlayback();
    // XP2 declaration 0x2d24a40
    static bool SetPlayback(bool bState);
    // XP2 declaration 0x2d24ae0
    static bool HasPlayback();
    // XP2 declaration 0x2d24b10
    static bool WriteRecordQueue(::Serialization::OStream & out);
    // XP2 declaration 0x2d24840
    static bool WriteRecordQueueHeader(::Serialization::OStream & out);
    // XP2 declaration 0x2d24880
    static bool WriteLastRecordQueueEntry(::Serialization::OStream & out);
    // XP2 declaration 0x2d24c60
    static bool ReadRecordQueue(::Serialization::IStream & in);
    // XP2 declaration 0x2d24e40
    static void OnSaveComplete(int eResult, int eType, int eStateType, bool bIsAutosave, ::Data::TypedVariantKeyedContainer * pkValues);
private:
    // XP2 declaration 0x2d24090
    static bool HandleSendTurnUnready(GameCore::Messages::BaseMessage & msg, GameCore::Messages::messageSendFunction sendFunction);
};

} // namespace GameCore::Messages
