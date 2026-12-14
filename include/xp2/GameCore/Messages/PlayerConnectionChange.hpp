#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Messages/BaseMessage.hpp"

namespace xp2::GameCore::Messages {

class PlayerConnectionChange : public GameCore::Messages::BaseMessage {
protected:
    // XP2 declaration 0x2d26b60
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
public:
    // XP2 declaration 0x2d26ba0
    virtual ~PlayerConnectionChange();
private:
    GameCore::PlayerTypes m_ePlayer;  // 0x18
    bool m_bConnecting;  // 0x1c
    bool m_bkicked;  // 0x1d
    const char * ms_szIntanceName;
};

} // namespace xp2::GameCore::Messages
