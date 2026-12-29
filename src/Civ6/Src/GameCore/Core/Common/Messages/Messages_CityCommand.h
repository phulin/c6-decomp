#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

namespace GameCore::Messages {

class CityCommand : public GameCore::Messages::BaseMessage {
    enum  { HashValue = 879430163, };
protected:
    GameCore::Player::ComponentID m_kCityOrDistrict;
    GameCore::City::Commands::Request m_kRequest;
    static const char * ms_szIntanceName;
public:
    // XP2 declaration 0x2d213d0
    virtual GameCore::Messages::BaseMessage * CreateMessage();
    // XP2 declaration 0x2d21010
    CityCommand();
    // XP2 declaration 0x2d21070
    CityCommand(const GameCore::Player::ComponentID & kCityOrDistrict, const GameCore::City::Commands::Request & kRequest);
    // XP2 declaration 0x2d210e0
    void Init(const GameCore::Player::ComponentID & kCityOrDistrict, const GameCore::City::Commands::Request & kRequest);
    // XP2 declaration 0x2d21440
    virtual bool GetUnreadiesTurn() const;
    // XP2 declaration 0x2d21110
    virtual void Execute() const;
    // XP2 declaration 0x2d21350
    static const char * GetInstanceName();
protected:
    // XP2 declaration 0x2d21230
    virtual void PutInBufferBody(::Serialization::OStream & kStream) const;
    // XP2 declaration 0x2d21260
    virtual void SetFromBufferBody(::Serialization::IStream & kStream);
    // XP2 declaration 0x2d21290
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
};

} // namespace GameCore::Messages

#include "Reconstruction/src/Platform/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
namespace GameCore::Messages {
inline CityCommand::CityCommand(
    const GameCore::Player::ComponentID& kCityOrDistrict,
    const GameCore::City::Commands::Request& kRequest)
    : BaseMessage(HashValue, GetInstanceName()) {
    Init(kCityOrDistrict, kRequest);
}
}
namespace GameCore::Messages {
inline const char * CityCommand::GetInstanceName() { return ms_szIntanceName; }
}
namespace GameCore::Messages {
inline BaseMessage* CityCommand::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                C6_SRC_CORE_COMMON_MESSAGES("Messages_CityCommand.h"),
                28, 51, 0) CityCommand();
}
}
