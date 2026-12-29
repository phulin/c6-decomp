#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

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

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/Libs/Platform/Common/Platform_Log.h"
#include "CivTech/Libs/Platform/Common/Platform_String.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Calendar.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Definitions.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_DiplomacyManager.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

namespace GameCore::Messages {
inline const char * GameUpdate::GetInstanceName() { return ms_szIntanceName; }
}
namespace GameCore::Messages {
inline BaseMessage* GameUpdate::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                C6_BUILD_PATH(R"(g:\buildagent\work\26d31e7d2eca7bbe\civ6\src\gamecore\core\common\messages\Messages_GameUpdate.h)", "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_GameUpdate.h"),
                27, 51, 0) GameUpdate();
}
}

// Linux XP2 RVA 0x2d237d0
inline bool GameCore::Messages::GameUpdate::GetUnreadiesTurn() const {
    return false;
}
