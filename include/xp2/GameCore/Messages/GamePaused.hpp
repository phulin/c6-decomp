#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Messages/BaseMessage.hpp"

namespace xp2::GameCore::Messages {

class GamePaused : public GameCore::Messages::BaseMessage {
protected:
    // XP2 declaration 0x2d23190
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
public:
    // XP2 declaration 0x2d231c0
    virtual ~GamePaused();
private:
    bool m_gamePaused;  // 0x18
    const char * ms_szIntanceName;
};

} // namespace xp2::GameCore::Messages
