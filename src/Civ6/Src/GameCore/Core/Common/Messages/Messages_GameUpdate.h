#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Messages {

class GameUpdate : public GameCore::Messages::BaseMessage {
    enum  { HashValue = 1481755707, };
protected:
    GameCore::PlayerTypes m_eFrom;
    uint m_uiPasses;
    bool m_bInitialTurnProcessing;
    static const char * ms_szIntanceName;
public:
    // XP2 declaration 0x2d23790
    virtual GameCore::Messages::BaseMessage * CreateMessage();
    // XP2 declaration 0x2d233d0
    GameUpdate();
    // XP2 declaration 0x2d23400
    GameUpdate(GameCore::PlayerTypes eFrom, bool m_bInitialTurnProcessing, uint uiPasses);
    // XP2 declaration 0x2d23450
    void Init(GameCore::PlayerTypes eFrom, bool bInitialTurnProcessing, uint uiPasses);
    // XP2 declaration 0x2d237d0
    virtual bool GetUnreadiesTurn() const;
    // XP2 declaration 0x2d23470
    virtual void Execute() const;
    // XP2 declaration 0x2d23760
    static const char * GetInstanceName();
protected:
    // XP2 declaration 0x2d236b0
    virtual void PutInBufferBody(::Serialization::OStream & kStream) const;
    // XP2 declaration 0x2d236f0
    virtual void SetFromBufferBody(::Serialization::IStream & kStream);
    // XP2 declaration 0x2d23730
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
};

} // namespace GameCore::Messages
