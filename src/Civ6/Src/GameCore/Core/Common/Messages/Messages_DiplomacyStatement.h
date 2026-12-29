#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Diplomacy::Statement { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Messages {

class DiplomacyStatement : public GameCore::Messages::BaseMessage {
    enum  { HashValue = -1541987439, };
protected:
    GameCore::PlayerTypes m_eFromPlayer;
    GameCore::PlayerTypes m_eToPlayer;
    ::Data::TypedVariantVectorMap m_kValues;
    static const char * ms_szIntanceName;
public:
    // XP2 declaration 0x2d23050
    virtual GameCore::Messages::BaseMessage * CreateMessage();
    // XP2 declaration 0x2d22d70
    DiplomacyStatement();
    // XP2 declaration 0x2d22dc0
    DiplomacyStatement(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, const ::Data::TypedVariantVectorMap & kValues);
    // XP2 declaration 0x2d22e60
    DiplomacyStatement(const GameCore::Diplomacy::Statement::Instance & kStatement);
    // XP2 declaration 0x2d22e40
    void Init(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, const ::Data::TypedVariantVectorMap & kValues);
    // XP2 declaration 0x2d22ed0
    void Init(const GameCore::Diplomacy::Statement::Instance & kStatement);
    ::Data::TypedVariantVectorMap & GetValues();
    const ::Data::TypedVariantVectorMap & GetValues() const;
    // XP2 declaration 0x2d230c0
    virtual bool GetUnreadiesTurn() const;
    // XP2 declaration 0x2d22f10
    virtual void Execute() const;
    // XP2 declaration 0x2d23020
    static const char * GetInstanceName();
protected:
    // XP2 declaration 0x2d22f30
    virtual void PutInBufferBody(::Serialization::OStream & kStream) const;
    // XP2 declaration 0x2d22f70
    virtual void SetFromBufferBody(::Serialization::IStream & kStream);
    // XP2 declaration 0x2d22fb0
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
};

} // namespace GameCore::Messages

#include "CivTech/Libs/Platform/Common/Platform_String.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
namespace GameCore::Messages {
inline const char * DiplomacyStatement::GetInstanceName() { return ms_szIntanceName; }
}
namespace GameCore::Messages {
inline BaseMessage* DiplomacyStatement::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                C6_BUILD_PATH(R"(g:\buildagent\work\26d31e7d2eca7bbe\civ6\src\gamecore\core\common\messages\Messages_DiplomacyStatement.h)", "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyStatement.h"),
                30, 51, 0) DiplomacyStatement();
}
}

// Linux XP2 RVA 0x2d230c0
inline bool GameCore::Messages::DiplomacyStatement::GetUnreadiesTurn() const {
    return false;
}
