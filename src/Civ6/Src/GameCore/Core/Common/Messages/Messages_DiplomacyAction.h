#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Diplomacy::Action { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Messages {

class DiplomacyAction : public GameCore::Messages::BaseMessage {
    enum  { HashValue = -1483231972, };
protected:
    GameCore::PlayerTypes m_eFromPlayer;
    GameCore::PlayerTypes m_eToPlayer;
    ::Data::TypedVariantMap m_kValues;
    static const char * ms_szIntanceName;
public:
    // XP2 declaration 0x2d224e0
    virtual GameCore::Messages::BaseMessage * CreateMessage();
    // XP2 declaration 0x2d22200
    DiplomacyAction();
    // XP2 declaration 0x2d22250
    DiplomacyAction(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, const ::Data::TypedVariantMap & kValues);
    // XP2 declaration 0x2d222f0
    DiplomacyAction(const GameCore::Diplomacy::Action::Instance & kStatement);
    // XP2 declaration 0x2d222d0
    void Init(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, const ::Data::TypedVariantMap & kValues);
    // XP2 declaration 0x2d22360
    void Init(const GameCore::Diplomacy::Action::Instance & kAction);
    ::Data::TypedVariantMap & GetValues();
    const ::Data::TypedVariantMap & GetValues() const;
    // XP2 declaration 0x2d22550
    virtual bool GetUnreadiesTurn() const;
    // XP2 declaration 0x2d223a0
    virtual void Execute() const;
    // XP2 declaration 0x2d224b0
    static const char * GetInstanceName();
protected:
    // XP2 declaration 0x2d223c0
    virtual void PutInBufferBody(::Serialization::OStream & kStream) const;
    // XP2 declaration 0x2d22400
    virtual void SetFromBufferBody(::Serialization::IStream & kStream);
    // XP2 declaration 0x2d22440
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
};

} // namespace GameCore::Messages

#include "Reconstruction/src/Platform/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
namespace GameCore::Messages {
inline DiplomacyAction::DiplomacyAction(
    GameCore::PlayerTypes eFromPlayer,
    GameCore::PlayerTypes eToPlayer,
    const ::Data::TypedVariantMap& kValues)
    : BaseMessage(HashValue, GetInstanceName()) {
    Init(eFromPlayer, eToPlayer, kValues);
}
}
namespace GameCore::Messages {
inline DiplomacyAction::DiplomacyAction(
    const GameCore::Diplomacy::Action::Instance& kAction)
    : BaseMessage(HashValue, GetInstanceName()) {
    Init(kAction);
}
}
namespace GameCore::Messages {
inline const char * DiplomacyAction::GetInstanceName() { return ms_szIntanceName; }
}
namespace GameCore::Messages {
inline BaseMessage* DiplomacyAction::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                C6_SRC_CORE_COMMON_MESSAGES("Messages_DiplomacyAction.h"),
                30, 51, 0) DiplomacyAction();
}
}
namespace GameCore::Messages {
inline void DiplomacyAction::Init(
    GameCore::PlayerTypes eFromPlayer,
    GameCore::PlayerTypes eToPlayer,
    const ::Data::TypedVariantMap& kValues) {
    m_eFromPlayer = eFromPlayer;
    m_eToPlayer = eToPlayer;
    m_kValues = kValues;
}
}
