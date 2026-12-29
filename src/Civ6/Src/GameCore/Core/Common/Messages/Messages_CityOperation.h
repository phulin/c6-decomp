#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

namespace GameCore::Messages {

class CityOperation : public GameCore::Messages::BaseMessage {
    enum  { HashValue = 2095689154, };
protected:
    GameCore::Player::ComponentID m_kCity;
    GameCore::City::Operations::Request m_kRequest;
    static const char * ms_szIntanceName;
public:
    // XP2 declaration 0x2d218a0
    virtual GameCore::Messages::BaseMessage * CreateMessage();
    // XP2 declaration 0x2d215b0
    CityOperation();
    // XP2 declaration 0x2d21610
    CityOperation(const GameCore::Player::ComponentID & kCity, const GameCore::City::Operations::Request & kRequest);
    // XP2 declaration 0x2d21680
    void Init(const GameCore::Player::ComponentID & kCity, const GameCore::City::Operations::Request & kRequest);
    // XP2 declaration 0x2d21910
    virtual bool GetUnreadiesTurn() const;
    // XP2 declaration 0x2d216b0
    virtual void Execute() const;
    // XP2 declaration 0x2d21840
    static const char * GetInstanceName();
protected:
    // XP2 declaration 0x2d21750
    virtual void PutInBufferBody(::Serialization::OStream & kStream) const;
    // XP2 declaration 0x2d21780
    virtual void SetFromBufferBody(::Serialization::IStream & kStream);
    // XP2 declaration 0x2d217b0
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
};

} // namespace GameCore::Messages

#include "Reconstruction/src/Platform/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
namespace GameCore::Messages {
inline CityOperation::CityOperation(
    const GameCore::Player::ComponentID& kCity,
    const GameCore::City::Operations::Request& kRequest)
    : BaseMessage(HashValue, GetInstanceName()) {
    Init(kCity, kRequest);
}
}
namespace GameCore::Messages {
inline const char * CityOperation::GetInstanceName() { return ms_szIntanceName; }
}
namespace GameCore::Messages {
inline BaseMessage* CityOperation::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                C6_SRC_CORE_COMMON_MESSAGES("Messages_CityOperation.h"),
                28, 51, 0) CityOperation();
}
}
