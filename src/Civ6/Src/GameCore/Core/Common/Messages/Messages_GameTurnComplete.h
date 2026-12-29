#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Messages {

class GameTurnComplete : public GameCore::Messages::BaseMessage {
    enum  { HashValue = 467357532, };
protected:
    GameCore::PlayerTypes m_ePlayer;
    static const char * ms_szIntanceName;
public:
    // XP2 declaration 0x2d23380
    virtual GameCore::Messages::BaseMessage * CreateMessage();
    // XP2 declaration 0x2d23230
    GameTurnComplete();
    // XP2 declaration 0x2d23260
    GameTurnComplete(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d232a0
    void Init(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d233c0
    virtual bool GetUnreadiesTurn() const;
    // XP2 declaration 0x2d232b0
    virtual void Execute() const;
    // XP2 declaration 0x2d23350
    static const char * GetInstanceName();
protected:
    // XP2 declaration 0x2d23310
    virtual void PutInBufferBody(::Serialization::OStream & kStream) const;
    // XP2 declaration 0x2d23320
    virtual void SetFromBufferBody(::Serialization::IStream & kStream);
    // XP2 declaration 0x2d23330
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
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
inline const char * GameTurnComplete::GetInstanceName() { return ms_szIntanceName; }
}
namespace GameCore::Messages {
inline BaseMessage* GameTurnComplete::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                C6_BUILD_PATH(R"(g:\buildagent\work\26d31e7d2eca7bbe\civ6\src\gamecore\core\common\messages\Messages_GameTurnComplete.h)", "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_GameTurnComplete.h"),
                28, 51, 0) GameTurnComplete();
}
}

// Linux XP2 RVA 0x2d233c0
inline bool GameCore::Messages::GameTurnComplete::GetUnreadiesTurn() const {
    return false;
}
