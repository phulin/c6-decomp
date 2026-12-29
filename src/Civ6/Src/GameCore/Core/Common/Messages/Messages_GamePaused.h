#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"

namespace GameCore::Messages {

class GamePaused : public GameCore::Messages::BaseMessage {
    enum  { HashValue = 1236542097, };
protected:
    bool m_gamePaused;
    static const char * ms_szIntanceName;
public:
    // XP2 declaration 0x2d231e0
    virtual GameCore::Messages::BaseMessage * CreateMessage();
    // XP2 declaration 0x2d230d0
    GamePaused();
    // XP2 declaration 0x2d23100
    GamePaused(bool gamePaused);
    // XP2 declaration 0x2d23220
    virtual bool GetUnreadiesTurn() const;
    // XP2 declaration 0x2d23140
    virtual void Execute() const;
    // XP2 declaration 0x2d231b0
    static const char * GetInstanceName();
protected:
    // XP2 declaration 0x2d23170
    virtual void PutInBufferBody(::Serialization::OStream & kStream) const;
    // XP2 declaration 0x2d23180
    virtual void SetFromBufferBody(::Serialization::IStream & kStream);
    // XP2 declaration 0x2d23190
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
inline const char * GamePaused::GetInstanceName() { return ms_szIntanceName; }
}
namespace GameCore::Messages {
inline BaseMessage* GamePaused::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                C6_BUILD_PATH(R"(g:\buildagent\work\26d31e7d2eca7bbe\civ6\src\gamecore\core\common\messages\Messages_GamePaused.h)", "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_GamePaused.h"),
                28, 51, 0) GamePaused();
}
}

// Linux XP2 RVA 0x2d23220
inline bool GameCore::Messages::GamePaused::GetUnreadiesTurn() const {
    return false;
}
