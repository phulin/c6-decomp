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
#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "Types/GUID.hpp"
#include "uint.hpp"

namespace GameCore::Interfaces {

class IDiplomacyManager1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c85700
    static ::Types::GUID GetInterfaceId();
    virtual const char * GetKeyName(uint) = 0;
    virtual bool FindTextKey(char *, uint, const char *, GameCore::PlayerTypes, GameCore::Diplomacy::MoodTypes::Type, GameCore::PlayerTypes) = 0;
    virtual bool FindReasonTextKey(char *, uint, const char *, GameCore::PlayerTypes, GameCore::Diplomacy::AI::AiReasonTypes::Type, GameCore::IDType) = 0;
    virtual bool HasPendingSessionStatements(GameCore::PlayerTypes, GameCore::Diplomacy::DiplomacyDirection) = 0;
    virtual bool HasOpenSession(GameCore::PlayerTypes, GameCore::PlayerTypes) = 0;
    virtual bool HasPendingAction(GameCore::PlayerTypes, GameCore::Diplomacy::DiplomacyDirection) = 0;
    virtual bool HasPendingDeal(GameCore::PlayerTypes, GameCore::Diplomacy::DiplomacyDirection) = 0;
    virtual bool AddStatement(GameCore::Diplomacy::SessionID, GameCore::PlayerTypes, GameCore::Diplomacy::Statement::Types::Type, const ::Data::TypedVariantVectorMap *) = 0;
    virtual bool AddResponse(GameCore::Diplomacy::SessionID, GameCore::PlayerTypes, uint, const ::Data::TypedVariantVectorMap *) = 0;
    virtual bool AddCommand(GameCore::Diplomacy::SessionID, GameCore::Diplomacy::Session::CommandTypes::Type, GameCore::PlayerTypes, const ::Data::TypedVariantVectorMap *) = 0;
    virtual bool RequestSession(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Statement::Types::Type, const ::Data::TypedVariantVectorMap *) = 0;
    virtual bool SendAction(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Action::Types::Type, const ::Data::TypedVariantMap *) = 0;
};

} // namespace GameCore::Interfaces
