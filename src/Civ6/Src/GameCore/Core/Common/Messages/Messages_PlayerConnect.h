#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Messages {

class PlayerConnectionChange : public GameCore::Messages::BaseMessage {
    enum  { HashValue = -812143399, };
protected:
    GameCore::PlayerTypes m_ePlayer;
    bool m_bConnecting;
    bool m_bkicked;
    static const char * ms_szIntanceName;
public:
    // XP2 declaration 0x2d26bc0
    virtual GameCore::Messages::BaseMessage * CreateMessage();
    // XP2 declaration 0x2d264f0
    PlayerConnectionChange();
    // XP2 declaration 0x2d26530
    PlayerConnectionChange(GameCore::PlayerTypes ePlayer, bool connecting, bool kicked);
    // XP2 declaration 0x2d26c00
    virtual bool GetUnreadiesTurn() const;
    // XP2 declaration 0x2d26580
    virtual void Execute() const;
    // XP2 declaration 0x2d26b90
    static const char * GetInstanceName();
protected:
    // XP2 declaration 0x2d26ae0
    virtual void PutInBufferBody(::Serialization::OStream & kStream) const;
    // XP2 declaration 0x2d26b20
    virtual void SetFromBufferBody(::Serialization::IStream & kStream);
    // XP2 declaration 0x2d26b60
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
    // XP2 declaration 0x2d26ac0
    void TriggerAIUpdate() const;
};

} // namespace GameCore::Messages

#include "CivTech/Libs/Platform/Common/Platform_String.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Calendar.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Definitions.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_DiplomacyManager.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

namespace GameCore::Messages {
inline const char * PlayerConnectionChange::GetInstanceName() { return ms_szIntanceName; }
}
namespace GameCore::Messages {
inline BaseMessage* PlayerConnectionChange::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                C6_BUILD_PATH(R"(g:\buildagent\work\26d31e7d2eca7bbe\civ6\src\gamecore\core\common\messages\Messages_PlayerConnect.h)", "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerConnect.h"),
                30, 51, 0) PlayerConnectionChange();
}
}

// Linux XP2 RVA 0x2d26c00
inline bool GameCore::Messages::PlayerConnectionChange::GetUnreadiesTurn() const {
    return false;
}
