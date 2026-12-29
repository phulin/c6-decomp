#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Messages {

class CivicsCommand : public GameCore::Messages::BaseMessage {
    using SlotArray = GameCore::PlayerCulture::Reflection::SlotArray;
    using SlotValueArray = GameCore::PlayerCulture::Reflection::SlotValueArray;
    enum  { HashValue = -445087057, };
public:
    enum CivicsCommandType { ENACT_POLICY = 0, CHANGE_GOVERNMENT = 1, CLEAR_POLICY_SLOT = 2, MULTI_POLICY_CHANGE = 3, };
protected:
    GameCore::PlayerTypes m_ePlayer;
    GameCore::Messages::CivicsCommand::CivicsCommandType m_eCommand;
    int32 m_iData1;
    int32 m_iData2;
    GameCore::Messages::CivicsCommand::SlotArray m_kClear;
    GameCore::Messages::CivicsCommand::SlotValueArray m_kAdd;
    static const char * ms_szIntanceName;
public:
    // XP2 declaration 0x2d22110
    virtual GameCore::Messages::BaseMessage * CreateMessage();
    // XP2 declaration 0x2d21990
    CivicsCommand();
    // XP2 declaration 0x2d21a00
    CivicsCommand(GameCore::PlayerTypes ePlayer, GameCore::Messages::CivicsCommand::CivicsCommandType eCivicsCommand, int Data1, int Data2);
    // XP2 declaration 0x2d21a90
    CivicsCommand(GameCore::PlayerTypes ePlayer, GameCore::Messages::CivicsCommand::CivicsCommandType eCivicsCommand, const GameCore::Messages::CivicsCommand::SlotArray & kClear, const GameCore::Messages::CivicsCommand::SlotValueArray & kAdd);
    // XP2 declaration 0x2d22180
    virtual bool GetUnreadiesTurn() const;
    // XP2 declaration 0x2d21b20
    virtual void Execute() const;
    // XP2 declaration 0x2d21fd0
    static const char * GetInstanceName();
protected:
    // XP2 declaration 0x2d21cc0
    virtual void PutInBufferBody(::Serialization::OStream & kStream) const;
    // XP2 declaration 0x2d21de0
    virtual void SetFromBufferBody(::Serialization::IStream & kStream);
    // XP2 declaration 0x2d21f50
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
};

} // namespace GameCore::Messages

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/Libs/Platform/Common/Platform_String.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
namespace GameCore::Messages {
inline const char * CivicsCommand::GetInstanceName() { return ms_szIntanceName; }
}
namespace GameCore::Messages {
inline BaseMessage* CivicsCommand::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                C6_BUILD_PATH(R"(g:\buildagent\work\26d31e7d2eca7bbe\civ6\src\gamecore\core\common\messages\Messages_CivicsCommand.h)", "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_CivicsCommand.h"),
                41, 51, 0) CivicsCommand();
}
}

// Linux XP2 RVA 0x2d22180
inline bool GameCore::Messages::CivicsCommand::GetUnreadiesTurn() const {
    return true;
}
