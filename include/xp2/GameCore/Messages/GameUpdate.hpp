#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Messages/BaseMessage.hpp"

namespace xp2::GameCore::Messages {

class GameUpdate : public GameCore::Messages::BaseMessage {
protected:
    // XP2 declaration 0x2d23730
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
public:
    // XP2 declaration 0x2d23770
    virtual ~GameUpdate();
private:
    GameCore::PlayerTypes m_eFrom;  // 0x18
    unsigned int m_uiPasses;  // 0x1c
    bool m_bInitialTurnProcessing;  // 0x20
    const char * ms_szIntanceName;
};

} // namespace xp2::GameCore::Messages
