#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Messages/BaseMessage.hpp"

namespace xp2::GameCore::Messages {

class PlayerSnapshotStatus : public GameCore::Messages::BaseMessage {
protected:
    // XP2 declaration 0x2d27680
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
public:
    // XP2 declaration 0x2d27700
    virtual ~PlayerSnapshotStatus();
private:
    GameCore::PlayerTypes m_ePlayer;  // 0x18
    bool m_snapShotProcessed;  // 0x1c
    GameCore::SnapshotTypes m_snapShotType;  // 0x20
    bool m_isHost;  // 0x24
    const char * ms_szIntanceName;
};

} // namespace xp2::GameCore::Messages
