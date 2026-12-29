#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Messages {

class PlayerRetire : public GameCore::Messages::BaseMessage {
    enum  { HashValue = -262665608, };
protected:
    GameCore::PlayerTypes m_ePlayer;
    static const char * ms_szIntanceName;
public:
    // XP2 declaration 0x2d270d0
    virtual GameCore::Messages::BaseMessage * CreateMessage();
    // XP2 declaration 0x2d26fb0
    PlayerRetire();
    // XP2 declaration 0x2d26fe0
    PlayerRetire(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d27020
    void Init(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d27110
    virtual bool GetUnreadiesTurn() const;
    // XP2 declaration 0x2d27030
    virtual void Execute() const;
    // XP2 declaration 0x2d270a0
    static const char * GetInstanceName();
protected:
    // XP2 declaration 0x2d27060
    virtual void PutInBufferBody(::Serialization::OStream & kStream) const;
    // XP2 declaration 0x2d27070
    virtual void SetFromBufferBody(::Serialization::IStream & kStream);
    // XP2 declaration 0x2d27080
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
inline const char * PlayerRetire::GetInstanceName() { return ms_szIntanceName; }
}
namespace GameCore::Messages {
inline BaseMessage* PlayerRetire::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                C6_BUILD_PATH(R"(g:\buildagent\work\26d31e7d2eca7bbe\civ6\src\gamecore\core\common\messages\Messages_PlayerRetire.h)", "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerRetire.h"),
                28, 51, 0) PlayerRetire();
}
}

// Linux XP2 RVA 0x2d27110
inline bool GameCore::Messages::PlayerRetire::GetUnreadiesTurn() const {
    return false;
}
