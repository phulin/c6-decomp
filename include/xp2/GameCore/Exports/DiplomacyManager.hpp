#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IDiplomacyManager1.hpp"

namespace xp2::GameCore::Exports {

class DiplomacyManager : public GameCore::Interfaces::IDiplomacyManager1 {
public:
    // XP2 declaration 0x2c85540
    static void operator delete(void * p);
    // XP2 declaration 0x2c85550
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c85560
    DiplomacyManager();
    // XP2 declaration 0x2c85580
    ~DiplomacyManager();
    // XP2 declaration 0x2c85590
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c855f0
    virtual void Destroy();
public:
    // XP2 declaration 0x2c85600
    virtual const char * GetKeyName(unsigned int uiKey);
    // XP2 declaration 0x2c85610
    virtual bool FindTextKey(char * pszOutputBuffer, unsigned int uiOutputLength, const char * pszKey, GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::MoodTypes::Type eMood, GameCore::PlayerTypes toPlayer);
    // XP2 declaration 0x2c85630
    virtual bool FindReasonTextKey(char * pszOutputBuffer, unsigned int uiOutputLength, const char * pszKey, GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::AI::AiReasonTypes::Type eReason, GameCore::IDType eSubReason);
    // XP2 declaration 0x2c85650
    // DWARF: virtual bool AddStatement(GameCore::Diplomacy::SessionID sessionID, GameCore::PlayerTypes eFromPlayer, GameCore::Diplomacy::Statement::Types::Type eType, const Data::TypedVariantVectorMap * pkValues);
    virtual bool AddStatement(GameCore::Diplomacy::SessionID sessionID, GameCore::PlayerTypes eFromPlayer, GameCore::Diplomacy::Statement::Types::Type eType, const xp2::Type<"Data::TypedVariantVectorMap"> * pkValues);
    // XP2 declaration 0x2c85660
    // DWARF: virtual bool AddResponse(GameCore::Diplomacy::SessionID sessionID, GameCore::PlayerTypes eFromPlayer, uint uiResponseKey, const Data::TypedVariantVectorMap * pkValues);
    virtual bool AddResponse(GameCore::Diplomacy::SessionID sessionID, GameCore::PlayerTypes eFromPlayer, unsigned int uiResponseKey, const xp2::Type<"Data::TypedVariantVectorMap"> * pkValues);
    // XP2 declaration 0x2c85670
    // DWARF: virtual bool AddCommand(GameCore::Diplomacy::SessionID sessionID, GameCore::Diplomacy::Session::CommandTypes::Type eCommand, GameCore::PlayerTypes eFromPlayer, const Data::TypedVariantVectorMap * pkValues);
    virtual bool AddCommand(GameCore::Diplomacy::SessionID sessionID, GameCore::Diplomacy::Session::CommandTypes::Type eCommand, GameCore::PlayerTypes eFromPlayer, const xp2::Type<"Data::TypedVariantVectorMap"> * pkValues);
    // XP2 declaration 0x2c85680
    // DWARF: virtual bool RequestSession(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Statement::Types::Type eType, const Data::TypedVariantVectorMap * pkValues);
    virtual bool RequestSession(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Statement::Types::Type eType, const xp2::Type<"Data::TypedVariantVectorMap"> * pkValues);
    // XP2 declaration 0x2c85690
    // DWARF: virtual bool SendAction(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Action::Types::Type eType, const Data::TypedVariantMap * pkValues);
    virtual bool SendAction(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Action::Types::Type eType, const xp2::Type<"Data::TypedVariantMap"> * pkValues);
    // XP2 declaration 0x2c856a0
    virtual bool HasPendingSessionStatements(GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::DiplomacyDirection eDirection);
    // XP2 declaration 0x2c856b0
    virtual bool HasOpenSession(GameCore::PlayerTypes ePlayer, GameCore::PlayerTypes eOtherPlayer);
    // XP2 declaration 0x2c856c0
    virtual bool HasPendingAction(GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::DiplomacyDirection eDirection);
    // XP2 declaration 0x2c856d0
    virtual bool HasPendingDeal(GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::DiplomacyDirection eDirection);
protected:
    // XP2 declaration 0x2c85720
    unsigned int IncrementReference();
    // XP2 declaration 0x2c85730
    unsigned int DecrementReference();
private:
    unsigned int m_uiRefCount;  // 0x8
};

} // namespace xp2::GameCore::Exports
