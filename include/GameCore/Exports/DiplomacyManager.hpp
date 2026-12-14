#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/IDiplomacyManager1.hpp"

namespace GameCore::Exports {

class DiplomacyManager : public GameCore::Interfaces::IDiplomacyManager1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    DiplomacyManager();
    ~DiplomacyManager();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c85600
    const char * GetKeyName(unsigned int uiKey) override;
    // XP2 declaration 0x2c85610
    bool FindTextKey(char * pszOutputBuffer, unsigned int uiOutputLength, const char * pszKey, GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::MoodTypes::Type eMood, GameCore::PlayerTypes toPlayer) override;
    // XP2 declaration 0x2c85630
    bool FindReasonTextKey(char * pszOutputBuffer, unsigned int uiOutputLength, const char * pszKey, GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::AI::AiReasonTypes::Type eReason, GameCore::IDType eSubReason) override;
    // XP2 declaration 0x2c85650
    // DWARF: virtual bool AddStatement(GameCore::Diplomacy::SessionID sessionID, GameCore::PlayerTypes eFromPlayer, GameCore::Diplomacy::Statement::Types::Type eType, const Data::TypedVariantVectorMap * pkValues);
    bool AddStatement(GameCore::Diplomacy::SessionID sessionID, GameCore::PlayerTypes eFromPlayer, GameCore::Diplomacy::Statement::Types::Type eType, const ::Data::TypedVariantVectorMap * pkValues) override;
    // XP2 declaration 0x2c85660
    // DWARF: virtual bool AddResponse(GameCore::Diplomacy::SessionID sessionID, GameCore::PlayerTypes eFromPlayer, uint uiResponseKey, const Data::TypedVariantVectorMap * pkValues);
    bool AddResponse(GameCore::Diplomacy::SessionID sessionID, GameCore::PlayerTypes eFromPlayer, unsigned int uiResponseKey, const ::Data::TypedVariantVectorMap * pkValues) override;
    // XP2 declaration 0x2c85670
    // DWARF: virtual bool AddCommand(GameCore::Diplomacy::SessionID sessionID, GameCore::Diplomacy::Session::CommandTypes::Type eCommand, GameCore::PlayerTypes eFromPlayer, const Data::TypedVariantVectorMap * pkValues);
    bool AddCommand(GameCore::Diplomacy::SessionID sessionID, GameCore::Diplomacy::Session::CommandTypes::Type eCommand, GameCore::PlayerTypes eFromPlayer, const ::Data::TypedVariantVectorMap * pkValues) override;
    // XP2 declaration 0x2c85680
    // DWARF: virtual bool RequestSession(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Statement::Types::Type eType, const Data::TypedVariantVectorMap * pkValues);
    bool RequestSession(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Statement::Types::Type eType, const ::Data::TypedVariantVectorMap * pkValues) override;
    // XP2 declaration 0x2c85690
    // DWARF: virtual bool SendAction(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Action::Types::Type eType, const Data::TypedVariantMap * pkValues);
    bool SendAction(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Action::Types::Type eType, const ::Data::TypedVariantMap * pkValues) override;
    // XP2 declaration 0x2c856a0
    bool HasPendingSessionStatements(GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::DiplomacyDirection eDirection) override;
    // XP2 declaration 0x2c856b0
    bool HasOpenSession(GameCore::PlayerTypes ePlayer, GameCore::PlayerTypes eOtherPlayer) override;
    // XP2 declaration 0x2c856c0
    bool HasPendingAction(GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::DiplomacyDirection eDirection) override;
    // XP2 declaration 0x2c856d0
    bool HasPendingDeal(GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::DiplomacyDirection eDirection) override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    unsigned int m_uiRefCount;  // 0x8
};

} // namespace GameCore::Exports
