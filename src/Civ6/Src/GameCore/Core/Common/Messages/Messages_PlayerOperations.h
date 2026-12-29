#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Messages {

class PlayerOperation : public GameCore::Messages::BaseMessage {
    enum  { HashValue = -1000480465, };
protected:
    GameCore::PlayerTypes m_ePlayer;
    GameCore::Player::Operations::Request m_kRequest;
    static const char * ms_szIntanceName;
public:
    // XP2 declaration 0x2d26f30
    virtual GameCore::Messages::BaseMessage * CreateMessage();
    // XP2 declaration 0x2d26c90
    PlayerOperation();
    // XP2 declaration 0x2d26ce0
    PlayerOperation(GameCore::PlayerTypes ePlayer, const GameCore::Player::Operations::Request & kRequest);
    // XP2 declaration 0x2d26d60
    void Init(GameCore::PlayerTypes ePlayer, const GameCore::Player::Operations::Request & kRequest);
    // XP2 declaration 0x2d26fa0
    virtual bool GetUnreadiesTurn() const;
    // XP2 declaration 0x2d26d70
    virtual void Execute() const;
    // XP2 declaration 0x2d26ee0
    static const char * GetInstanceName();
protected:
    // XP2 declaration 0x2d26d80
    virtual void PutInBufferBody(::Serialization::OStream & kStream) const;
    // XP2 declaration 0x2d26db0
    virtual void SetFromBufferBody(::Serialization::IStream & kStream);
    // XP2 declaration 0x2d26de0
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
};

} // namespace GameCore::Messages

#include "CivTech/Libs/Platform/Common/Platform_String.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

namespace GameCore::Messages {
inline const char * PlayerOperation::GetInstanceName() { return ms_szIntanceName; }
}
namespace GameCore::Messages {
inline BaseMessage* PlayerOperation::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                C6_BUILD_PATH(R"(g:\buildagent\work\26d31e7d2eca7bbe\civ6\src\gamecore\core\common\messages\Messages_PlayerOperations.h)", "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerOperations.h"),
                28, 51, 0) PlayerOperation();
}
}

// Linux XP2 RVA 0x2d26fa0
inline bool GameCore::Messages::PlayerOperation::GetUnreadiesTurn() const {
    return true;
}
