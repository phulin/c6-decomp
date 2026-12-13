#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::DiplomacyManager
namespace GameCore::Exports {
class DiplomacyManager : public GameCore::Interfaces::IDiplomacyManager1 {
public:
    // XP2 declaration 0x2c85560
    DiplomacyManager();
    // XP2 declaration 0x2c85580
    ~DiplomacyManager();
    // XP2 declaration 0x2c85590
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c85600
    virtual const char * GetKeyName(uint uiKey);  // virtual slot 2
    // XP2 declaration 0x2c85610
    virtual bool FindTextKey(char * pszOutputBuffer, uint uiOutputLength, const char * pszKey, GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::MoodTypes::Type eMood, GameCore::PlayerTypes toPlayer);  // virtual slot 3
    // XP2 declaration 0x2c85630
    virtual bool FindReasonTextKey(char * pszOutputBuffer, uint uiOutputLength, const char * pszKey, GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::AI::AiReasonTypes::Type eReason, GameCore::IDType eSubReason);  // virtual slot 4
    // XP2 declaration 0x2c856a0
    virtual bool HasPendingSessionStatements(GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::DiplomacyDirection eDirection);  // virtual slot 5
    // XP2 declaration 0x2c856b0
    virtual bool HasOpenSession(GameCore::PlayerTypes ePlayer, GameCore::PlayerTypes eOtherPlayer);  // virtual slot 6
    // XP2 declaration 0x2c856c0
    virtual bool HasPendingAction(GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::DiplomacyDirection eDirection);  // virtual slot 7
    // XP2 declaration 0x2c856d0
    virtual bool HasPendingDeal(GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::DiplomacyDirection eDirection);  // virtual slot 8
    // XP2 declaration 0x2c85650
    virtual bool AddStatement(GameCore::Diplomacy::SessionID sessionID, GameCore::PlayerTypes eFromPlayer, GameCore::Diplomacy::Statement::Types::Type eType, const Data::TypedVariantVectorMap * pkValues);  // virtual slot 9
    // XP2 declaration 0x2c85660
    virtual bool AddResponse(GameCore::Diplomacy::SessionID sessionID, GameCore::PlayerTypes eFromPlayer, uint uiResponseKey, const Data::TypedVariantVectorMap * pkValues);  // virtual slot 10
    // XP2 declaration 0x2c85670
    virtual bool AddCommand(GameCore::Diplomacy::SessionID sessionID, GameCore::Diplomacy::Session::CommandTypes::Type eCommand, GameCore::PlayerTypes eFromPlayer, const Data::TypedVariantVectorMap * pkValues);  // virtual slot 11
    // XP2 declaration 0x2c85680
    virtual bool RequestSession(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Statement::Types::Type eType, const Data::TypedVariantVectorMap * pkValues);  // virtual slot 12
    // XP2 declaration 0x2c85690
    virtual bool SendAction(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Action::Types::Type eType, const Data::TypedVariantMap * pkValues);  // virtual slot 13
protected:
    // XP2 declaration 0x2c855f0
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x8
protected:
    // XP2 declaration 0x2c85720
    unsigned int IncrementReference();
    // XP2 declaration 0x2c85730
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c85540
    static void operator delete(void * p);
    // XP2 declaration 0x2c85550
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
