#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"

namespace GameCore::Messages {

class UnitOperation : public GameCore::Messages::BaseMessage {
    enum  { HashValue = -1945157834, };
protected:
    GameCore::Player::ComponentID m_kUnit;
    GameCore::Unit::Operations::Request m_kRequest;
    GameCore::Unit::Operations::InsertMode m_eInsertMode;
    static const char * ms_szIntanceName;
public:
    // XP2 declaration 0x2d28d90
    virtual GameCore::Messages::BaseMessage * CreateMessage();
    // XP2 declaration 0x2d28970
    UnitOperation();
    // XP2 declaration 0x2d289d0
    void Init(const GameCore::Player::ComponentID & kUnit, const GameCore::Unit::Operations::Request & kOperationRequest, GameCore::Unit::Operations::InsertMode eMode);
    // XP2 declaration 0x2d28e00
    virtual bool GetUnreadiesTurn() const;
    // XP2 declaration 0x2d28a00
    virtual void Execute() const;
    // XP2 declaration 0x2d28cc0
    static const char * GetInstanceName();
protected:
    // XP2 declaration 0x2d28ab0
    virtual void PutInBufferBody(::Serialization::OStream & kStream) const;
    // XP2 declaration 0x2d28af0
    virtual void SetFromBufferBody(::Serialization::IStream & kStream);
    // XP2 declaration 0x2d28b30
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
};

} // namespace GameCore::Messages

#include "CivTech/Libs/Platform/Common/Platform_String.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
namespace GameCore::Messages {
inline const char * UnitOperation::GetInstanceName() { return ms_szIntanceName; }
}
namespace GameCore::Messages {
inline BaseMessage* UnitOperation::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                C6_BUILD_PATH(R"(g:\buildagent\work\26d31e7d2eca7bbe\civ6\src\gamecore\core\common\messages\Messages_UnitOperation.h)", "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_UnitOperation.h"),
                29, 51, 0) UnitOperation();
}
}

// Linux XP2 RVA 0x2d28e00
inline bool GameCore::Messages::UnitOperation::GetUnreadiesTurn() const {
    return true;
}
