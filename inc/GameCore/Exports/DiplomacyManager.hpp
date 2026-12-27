#pragma once

#include "Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace Data { class TypedVariantVectorMap; }

#include "GameCore/Diplomacy/AI/AiReasonTypes/Type.hpp"
#include "GameCore/Diplomacy/Action/Types/Type.hpp"
#include "GameCore/Diplomacy/DiplomacyDirection.hpp"
#include "GameCore/Diplomacy/MoodTypes/Type.hpp"
#include "GameCore/Diplomacy/Session/CommandTypes/Type.hpp"
#include "GameCore/Diplomacy/SessionID.hpp"
#include "GameCore/Diplomacy/Statement/Types/Type.hpp"
#include "GameCore/IDType.hpp"
#include "GameCore/Interfaces/IDiplomacyManager1.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "Types/GUID.hpp"
#include "uint.hpp"

namespace GameCore::Exports {

class DiplomacyManager : public GameCore::Interfaces::IDiplomacyManager1 {
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c85560
    DiplomacyManager();
    // XP2 declaration 0x2c85580
    ~DiplomacyManager() = default;
    // XP2 declaration 0x2c85590
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c85600
    virtual const char * GetKeyName(uint uiKey);
    // XP2 declaration 0x2c85610
    virtual bool FindTextKey(char * pszOutputBuffer, uint uiOutputLength, const char * pszKey, GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::MoodTypes::Type eMood, GameCore::PlayerTypes toPlayer);
    // XP2 declaration 0x2c85630
    virtual bool FindReasonTextKey(char * pszOutputBuffer, uint uiOutputLength, const char * pszKey, GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::AI::AiReasonTypes::Type eReason, GameCore::IDType eSubReason);
    // XP2 declaration 0x2c856a0
    virtual bool HasPendingSessionStatements(GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::DiplomacyDirection eDirection);
    // XP2 declaration 0x2c856b0
    virtual bool HasOpenSession(GameCore::PlayerTypes ePlayer, GameCore::PlayerTypes eOtherPlayer);
    // XP2 declaration 0x2c856c0
    virtual bool HasPendingAction(GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::DiplomacyDirection eDirection);
    // XP2 declaration 0x2c856d0
    virtual bool HasPendingDeal(GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::DiplomacyDirection eDirection);
    // XP2 declaration 0x2c85650
    virtual bool AddStatement(GameCore::Diplomacy::SessionID sessionID, GameCore::PlayerTypes eFromPlayer, GameCore::Diplomacy::Statement::Types::Type eType, const ::Data::TypedVariantVectorMap * pkValues);
    // XP2 declaration 0x2c85660
    virtual bool AddResponse(GameCore::Diplomacy::SessionID sessionID, GameCore::PlayerTypes eFromPlayer, uint uiResponseKey, const ::Data::TypedVariantVectorMap * pkValues);
    // XP2 declaration 0x2c85670
    virtual bool AddCommand(GameCore::Diplomacy::SessionID sessionID, GameCore::Diplomacy::Session::CommandTypes::Type eCommand, GameCore::PlayerTypes eFromPlayer, const ::Data::TypedVariantVectorMap * pkValues);
    // XP2 declaration 0x2c85680
    virtual bool RequestSession(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Statement::Types::Type eType, const ::Data::TypedVariantVectorMap * pkValues);
    // XP2 declaration 0x2c85690
    virtual bool SendAction(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Action::Types::Type eType, const ::Data::TypedVariantMap * pkValues);
protected:
    // XP2 declaration 0x2c855f0
    virtual void Destroy();
    // XP2 declaration 0x2c85720
    unsigned int IncrementReference();
    // XP2 declaration 0x2c85730
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c85540
    static void operator delete(void * p);
    // XP2 declaration 0x2c85550
    static void * operator new(size_t bytes);
};

} // namespace GameCore::Exports
