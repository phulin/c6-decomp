#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Messages {

class DiplomacyDeal : public GameCore::Messages::BaseMessage {
    enum  { HashValue = -261992220, };
protected:
    GameCore::Diplomacy::Deal::ProposalAction m_eActionType;
    GameCore::PlayerTypes m_eFromPlayer;
    GameCore::PlayerTypes m_eToPlayer;
    GameCore::Diplomacy::Deal::Instance m_kDeal;
    static const char * ms_szIntanceName;
public:
    // XP2 declaration 0x2d227d0
    virtual GameCore::Messages::BaseMessage * CreateMessage();
    // XP2 declaration 0x2d22560
    DiplomacyDeal();
    // XP2 declaration 0x2d225b0
    DiplomacyDeal(GameCore::Diplomacy::Deal::ProposalAction eActionType, GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, const GameCore::Diplomacy::Deal::Instance & kDeal);
    // XP2 declaration 0x2d22640
    void Init(GameCore::Diplomacy::Deal::ProposalAction eActionType, GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, const GameCore::Diplomacy::Deal::Instance & kDeal);
    // XP2 declaration 0x2d22840
    virtual bool GetUnreadiesTurn() const;
    // XP2 declaration 0x2d22660
    virtual void Execute() const;
    // XP2 declaration 0x2d22760
    static const char * GetInstanceName();
protected:
    // XP2 declaration 0x2d22690
    virtual void PutInBufferBody(::Serialization::OStream & kStream) const;
    // XP2 declaration 0x2d226e0
    virtual void SetFromBufferBody(::Serialization::IStream & kStream);
    // XP2 declaration 0x2d22730
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
};

} // namespace GameCore::Messages

#include "Reconstruction/src/Platform/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_MemoryStreams.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
namespace GameCore::Messages {
inline DiplomacyDeal::DiplomacyDeal(
    GameCore::Diplomacy::Deal::ProposalAction eActionType,
    GameCore::PlayerTypes eFromPlayer,
    GameCore::PlayerTypes eToPlayer,
    const GameCore::Diplomacy::Deal::Instance& kDeal)
    : BaseMessage(HashValue, GetInstanceName()) {
    Init(eActionType, eFromPlayer, eToPlayer, kDeal);
}
}
namespace GameCore::Messages {
inline const char * DiplomacyDeal::GetInstanceName() { return ms_szIntanceName; }
}
namespace GameCore::Messages {
inline BaseMessage* DiplomacyDeal::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                C6_SRC_CORE_COMMON_MESSAGES("Messages_DiplomacyDeal.h"),
                31, 51, 0) DiplomacyDeal;
}
}
