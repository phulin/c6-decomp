#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Messages {

class PlayerSnapshotStatus : public GameCore::Messages::BaseMessage {
    enum  { HashValue = -406909569, };
protected:
    GameCore::PlayerTypes m_ePlayer;
    bool m_snapShotProcessed;
    GameCore::SnapshotTypes m_snapShotType;
    bool m_isHost;
    static const char * ms_szIntanceName;
public:
    // XP2 declaration 0x2d27720
    virtual GameCore::Messages::BaseMessage * CreateMessage();
    // XP2 declaration 0x2d27120
    PlayerSnapshotStatus();
    // XP2 declaration 0x2d27160
    PlayerSnapshotStatus(GameCore::PlayerTypes ePlayer, bool snapshotProcessed, GameCore::SnapshotTypes snapshotType, bool isHost);
    // XP2 declaration 0x2d27760
    virtual bool GetUnreadiesTurn() const;
    // XP2 declaration 0x2d271c0
    virtual void Execute() const;
    // XP2 declaration 0x2d276b0
    static const char * GetInstanceName();
protected:
    // XP2 declaration 0x2d275e0
    virtual void PutInBufferBody(::Serialization::OStream & kStream) const;
    // XP2 declaration 0x2d27630
    virtual void SetFromBufferBody(::Serialization::IStream & kStream);
    // XP2 declaration 0x2d27680
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
};

} // namespace GameCore::Messages

// Linux XP2 RVA 0x2d27760
inline bool GameCore::Messages::PlayerSnapshotStatus::GetUnreadiesTurn() const {
    return false;
}

namespace GameCore::Messages {

inline const char * PlayerSnapshotStatus::GetInstanceName() { return ms_szIntanceName; }

inline BaseMessage* PlayerSnapshotStatus::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                C6_SRC_CORE_COMMON_MESSAGES("Messages_PlayerSnapshotStatus.h"),
                29, 51, 0) PlayerSnapshotStatus();
}

} // namespace GameCore::Messages
