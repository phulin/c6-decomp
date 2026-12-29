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

#include "Reconstruction/src/Platform/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
namespace GameCore::Messages {
inline DiplomacyStatement::DiplomacyStatement(
    GameCore::PlayerTypes eFromPlayer,
    GameCore::PlayerTypes eToPlayer,
    const ::Data::TypedVariantVectorMap& kValues)
    : BaseMessage(HashValue, GetInstanceName()) {
    Init(eFromPlayer, eToPlayer, kValues);
}
}
namespace GameCore::Messages {
inline DiplomacyStatement::DiplomacyStatement(
    const GameCore::Diplomacy::Statement::Instance& kStatement)
    : BaseMessage(HashValue, GetInstanceName()) {
    Init(kStatement);
}
}
namespace GameCore::Messages {
inline const char * DiplomacyStatement::GetInstanceName() { return ms_szIntanceName; }
}
namespace GameCore::Messages {
inline BaseMessage* DiplomacyStatement::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                C6_SRC_CORE_COMMON_MESSAGES("Messages_DiplomacyStatement.h"),
                30, 51, 0) DiplomacyStatement();
}
}
namespace GameCore::Messages {
inline void DiplomacyStatement::Init(
    GameCore::PlayerTypes eFromPlayer,
    GameCore::PlayerTypes eToPlayer,
    const ::Data::TypedVariantVectorMap& kValues) {
    m_eFromPlayer = eFromPlayer;
    m_eToPlayer = eToPlayer;
    m_kValues = kValues;
}
}
