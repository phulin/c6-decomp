#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Messages/BaseMessage.hpp"

namespace xp2::GameCore::Messages {

class DiplomacyDeal : public GameCore::Messages::BaseMessage {
public:
    // XP2 declaration 0x2c76110
    // XP2 declaration 0x2d227b0
    virtual ~DiplomacyDeal();
protected:
    // XP2 declaration 0x2d22730
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
private:
    GameCore::Diplomacy::Deal::ProposalAction m_eActionType;  // 0x18
    GameCore::PlayerTypes m_eFromPlayer;  // 0x1c
    GameCore::PlayerTypes m_eToPlayer;  // 0x20
    GameCore::Diplomacy::Deal::Instance m_kDeal;  // 0x28
    const char * ms_szIntanceName;
};

} // namespace xp2::GameCore::Messages
