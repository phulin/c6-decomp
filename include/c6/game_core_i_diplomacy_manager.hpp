#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IDiplomacyManager1
namespace GameCore::Interfaces {
class IDiplomacyManager1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c856e0
    IDiplomacyManager1();
    // XP2 declaration 0x2c85700
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual const char * GetKeyName(uint) = 0;  // virtual slot 2
    // No separate body
    virtual bool FindTextKey(char *, uint, const char *, GameCore::PlayerTypes, GameCore::Diplomacy::MoodTypes::Type, GameCore::PlayerTypes) = 0;  // virtual slot 3
    // No separate body
    virtual bool FindReasonTextKey(char *, uint, const char *, GameCore::PlayerTypes, GameCore::Diplomacy::AI::AiReasonTypes::Type, GameCore::IDType) = 0;  // virtual slot 4
    // No separate body
    virtual bool HasPendingSessionStatements(GameCore::PlayerTypes, GameCore::Diplomacy::DiplomacyDirection) = 0;  // virtual slot 5
    // No separate body
    virtual bool HasOpenSession(GameCore::PlayerTypes, GameCore::PlayerTypes) = 0;  // virtual slot 6
    // No separate body
    virtual bool HasPendingAction(GameCore::PlayerTypes, GameCore::Diplomacy::DiplomacyDirection) = 0;  // virtual slot 7
    // No separate body
    virtual bool HasPendingDeal(GameCore::PlayerTypes, GameCore::Diplomacy::DiplomacyDirection) = 0;  // virtual slot 8
    // No separate body
    virtual bool AddStatement(GameCore::Diplomacy::SessionID, GameCore::PlayerTypes, GameCore::Diplomacy::Statement::Types::Type, const Data::TypedVariantVectorMap *) = 0;  // virtual slot 9
    // No separate body
    virtual bool AddResponse(GameCore::Diplomacy::SessionID, GameCore::PlayerTypes, uint, const Data::TypedVariantVectorMap *) = 0;  // virtual slot 10
    // No separate body
    virtual bool AddCommand(GameCore::Diplomacy::SessionID, GameCore::Diplomacy::Session::CommandTypes::Type, GameCore::PlayerTypes, const Data::TypedVariantVectorMap *) = 0;  // virtual slot 11
    // No separate body
    virtual bool RequestSession(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Statement::Types::Type, const Data::TypedVariantVectorMap *) = 0;  // virtual slot 12
    // No separate body
    virtual bool SendAction(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Action::Types::Type, const Data::TypedVariantMap *) = 0;  // virtual slot 13
};
}
#endif // XP2 scaffold
