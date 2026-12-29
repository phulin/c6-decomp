#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"

namespace GameCore::Messages {

class UnitCommand : public GameCore::Messages::BaseMessage {
    enum  { HashValue = 1228419247, };
protected:
    GameCore::Player::ComponentID m_kUnit;
    GameCore::Unit::Commands::Request m_kRequest;
    static const char * ms_szIntanceName;
public:
    // XP2 declaration 0x2d28800
    virtual GameCore::Messages::BaseMessage * CreateMessage();
    // XP2 declaration 0x2d285c0
    UnitCommand();
    // XP2 declaration 0x2d28620
    void Init(const GameCore::Player::ComponentID & kUnit, const GameCore::Unit::Commands::Request & kCommandRequest);
    // XP2 declaration 0x2d28870
    virtual bool GetUnreadiesTurn() const;
    // XP2 declaration 0x2d28650
    virtual void Execute() const;
    // XP2 declaration 0x2d287d0
    static const char * GetInstanceName();
protected:
    // XP2 declaration 0x2d28710
    virtual void PutInBufferBody(::Serialization::OStream & kStream) const;
    // XP2 declaration 0x2d28740
    virtual void SetFromBufferBody(::Serialization::IStream & kStream);
    // XP2 declaration 0x2d28770
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
};

} // namespace GameCore::Messages

#include "CivTech/Libs/Platform/Common/Platform_String.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
namespace GameCore::Messages {
inline const char * UnitCommand::GetInstanceName() { return ms_szIntanceName; }
}
namespace GameCore::Messages {
inline BaseMessage* UnitCommand::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                C6_BUILD_PATH(R"(g:\buildagent\work\26d31e7d2eca7bbe\civ6\src\gamecore\core\common\messages\Messages_UnitCommand.h)", "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_UnitCommand.h"),
                29, 51, 0) UnitCommand();
}
}

// Linux XP2 RVA 0x2d28870
inline bool GameCore::Messages::UnitCommand::GetUnreadiesTurn() const {
    return true;
}
