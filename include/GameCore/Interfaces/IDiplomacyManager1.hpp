#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IDiplomacyManager1 : public GameCore::Interfaces::ICvUnknown {
public:
    IDiplomacyManager1();
    static ::Types::GUID GetInterfaceId();

    virtual const char * GetKeyName(unsigned int uiKey) = 0;
    virtual bool FindTextKey(char * pszOutputBuffer, unsigned int uiOutputLength, const char * pszKey, GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::MoodTypes::Type eMood, GameCore::PlayerTypes toPlayer) = 0;
    virtual bool FindReasonTextKey(char * pszOutputBuffer, unsigned int uiOutputLength, const char * pszKey, GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::AI::AiReasonTypes::Type eReason, GameCore::IDType eSubReason) = 0;
    virtual bool HasPendingSessionStatements(GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::DiplomacyDirection eDirection) = 0;
    virtual bool HasOpenSession(GameCore::PlayerTypes ePlayer, GameCore::PlayerTypes eOtherPlayer) = 0;
    virtual bool HasPendingAction(GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::DiplomacyDirection eDirection) = 0;
    virtual bool HasPendingDeal(GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::DiplomacyDirection eDirection) = 0;
    virtual bool AddStatement(GameCore::Diplomacy::SessionID sessionID, GameCore::PlayerTypes eFromPlayer, GameCore::Diplomacy::Statement::Types::Type eType, const ::Data::TypedVariantVectorMap * pkValues) = 0;
    virtual bool AddResponse(GameCore::Diplomacy::SessionID sessionID, GameCore::PlayerTypes eFromPlayer, unsigned int uiResponseKey, const ::Data::TypedVariantVectorMap * pkValues) = 0;
    virtual bool AddCommand(GameCore::Diplomacy::SessionID sessionID, GameCore::Diplomacy::Session::CommandTypes::Type eCommand, GameCore::PlayerTypes eFromPlayer, const ::Data::TypedVariantVectorMap * pkValues) = 0;
    virtual bool RequestSession(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Statement::Types::Type eType, const ::Data::TypedVariantVectorMap * pkValues) = 0;
    virtual bool SendAction(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Action::Types::Type eType, const ::Data::TypedVariantMap * pkValues) = 0;
};

} // namespace GameCore::Interfaces
