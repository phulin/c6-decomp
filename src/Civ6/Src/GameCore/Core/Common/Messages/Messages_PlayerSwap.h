#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Messages {

class PlayerSwap : public GameCore::Messages::BaseMessage {
    enum  { HashValue = 88706729, };
protected:
    GameCore::PlayerTypes m_firstPlayer;
    GameCore::PlayerTypes m_secondPlayer;
    static const char * ms_szIntanceName;
public:
    // XP2 declaration 0x2d27a30
    virtual GameCore::Messages::BaseMessage * CreateMessage();
    // XP2 declaration 0x2d27770
    PlayerSwap();
    // XP2 declaration 0x2d277b0
    PlayerSwap(GameCore::PlayerTypes eFirstPlayer, GameCore::PlayerTypes eSecondPlayer);
    // XP2 declaration 0x2d27a70
    virtual bool GetUnreadiesTurn() const;
    // XP2 declaration 0x2d277f0
    virtual void Execute() const;
    // XP2 declaration 0x2d27a00
    static const char * GetInstanceName();
protected:
    // XP2 declaration 0x2d27980
    virtual void PutInBufferBody(::Serialization::OStream & kStream) const;
    // XP2 declaration 0x2d279b0
    virtual void SetFromBufferBody(::Serialization::IStream & kStream);
    // XP2 declaration 0x2d279e0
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
inline const char * PlayerSwap::GetInstanceName() { return ms_szIntanceName; }
}
namespace GameCore::Messages {
inline BaseMessage* PlayerSwap::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                C6_BUILD_PATH(R"(g:\buildagent\work\26d31e7d2eca7bbe\civ6\src\gamecore\core\common\messages\Messages_PlayerSwap.h)", "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerSwap.h"),
                29, 51, 0) PlayerSwap();
}
}

// Linux XP2 RVA 0x2d27a70
inline bool GameCore::Messages::PlayerSwap::GetUnreadiesTurn() const {
    return false;
}
