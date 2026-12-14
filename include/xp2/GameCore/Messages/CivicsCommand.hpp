#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Messages/BaseMessage.hpp"

namespace xp2::GameCore::Messages {

class CivicsCommand : public GameCore::Messages::BaseMessage {
public:
    // XP2 declaration 0x203baa0
    // XP2 declaration 0x2d220f0
    virtual ~CivicsCommand();
protected:
    // XP2 declaration 0x2d21f50
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
private:
    GameCore::PlayerTypes m_ePlayer;  // 0x18
    xp2::Type<"GameCore::Messages::CivicsCommand::CivicsCommandType"> m_eCommand;  // 0x1c
    int32_t m_iData1;  // 0x20
    int32_t m_iData2;  // 0x24
    xp2::Type<"GameCore::Messages::CivicsCommand::SlotArray"> m_kClear;  // 0x28
    xp2::Type<"GameCore::Messages::CivicsCommand::SlotValueArray"> m_kAdd;  // 0x40
    const char * ms_szIntanceName;
};

} // namespace xp2::GameCore::Messages
