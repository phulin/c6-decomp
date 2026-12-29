#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Diplomacy {

using SessionID = uint;

} // namespace GameCore::Diplomacy

namespace Data { class TypedVariantVectorMap; }

namespace GameCore::Diplomacy::Statement {

using ParameterMap = ::Data::TypedVariantVectorMap;

} // namespace GameCore::Diplomacy::Statement

namespace GameCore::Diplomacy::Session { class Instance; }
namespace Localization { class String; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Diplomacy::Statement {

class Instance {
    GameCore::Diplomacy::Statement::Types::Type m_eType;
    GameCore::Diplomacy::Statement::SubTypes::Type m_eSubType;
    GameCore::PlayerTypes m_eInitiator;
    GameCore::PlayerTypes m_eFromPlayer;
    GameCore::PlayerTypes m_eToPlayer;
    GameCore::Diplomacy::SessionID m_idSession;
    GameCore::Diplomacy::MoodTypes::Type m_eFromPlayerMood;
    GameCore::Diplomacy::MoodTypes::Type m_eToPlayerMood;
    GameCore::Diplomacy::AI::AiStateInformation m_xAiStateInformation;
    GameCore::Diplomacy::Statement::ResponseTypes::Type m_eResponseType;
public:
    // XP2 declaration 0x2918110
    // XP2 declaration 0x2918120
    virtual ~Instance();
    // XP2 declaration 0x29156d0
    GameCore::Diplomacy::Statement::Types::Type GetType() const;
    void SetType(GameCore::Diplomacy::Statement::Types::Type);
    // XP2 declaration 0x29156e0
    GameCore::Diplomacy::Statement::SubTypes::Type GetSubType() const;
    // XP2 declaration 0x291b2a0
    void SetSubType(GameCore::Diplomacy::Statement::SubTypes::Type eSubType);
    // XP2 declaration 0x29110a0
    GameCore::PlayerTypes GetFromPlayer() const;
    // XP2 declaration 0x2915470
    void SetFromPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29110b0
    GameCore::PlayerTypes GetToPlayer() const;
    // XP2 declaration 0x2915480
    void SetToPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29199b0
    const GameCore::Diplomacy::AI::AiStateInformation & GetAiInformation() const;
    // XP2 declaration 0x2915490
    void SetAiInformation(const GameCore::Diplomacy::AI::AiStateInformation & info);
    // XP2 declaration 0x29151a0
    GameCore::Diplomacy::SessionID GetSessionID() const;
    // XP2 declaration 0x2917d00
    void SetSessionID(GameCore::Diplomacy::SessionID id);
    // XP2 declaration 0x29156c0
    GameCore::PlayerTypes GetInitiator() const;
    // XP2 declaration 0x2917d10
    void SetInitiator(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2918160
    GameCore::Diplomacy::Statement::InitiatorTypes::Type GetInitiatorType() const;
    // XP2 declaration 0x2918130
    GameCore::PlayerTypes GetOtherPlayer(GameCore::PlayerTypes ePlayer) const;
    GameCore::Diplomacy::MoodTypes::Type GetFromPlayerMood() const;
    void SetFromPlayerMood(GameCore::Diplomacy::MoodTypes::Type);
    GameCore::Diplomacy::MoodTypes::Type GetToPlayerMood() const;
    void SetToPlayerMood(GameCore::Diplomacy::MoodTypes::Type);
    // XP2 declaration 0x2915180
    GameCore::Diplomacy::Statement::ResponseTypes::Type GetResponseType() const;
    // XP2 declaration 0x2915190
    void SetResponseType(GameCore::Diplomacy::Statement::ResponseTypes::Type eResponseType);
    // XP2 declaration 0x29185b0
    GameCore::Diplomacy::Statement::Instance * MakeResponse(GameCore::Diplomacy::Statement::ResponseTypes::Type eResponseType) const;
    // XP2 declaration 0x29185c0
    GameCore::Diplomacy::Statement::Instance * MakeResponse(GameCore::Diplomacy::Statement::ResponseTypes::Type eResponseType, GameCore::Diplomacy::Statement::SubTypes::Type eSubType) const;
    // XP2 declaration 0x29185d0
    virtual GameCore::Diplomacy::Statement::Instance * MakeResponse(GameCore::Diplomacy::Statement::ResponseTypes::Type eResponseType, GameCore::Diplomacy::Statement::SubTypes::Type eSubType, GameCore::Diplomacy::Statement::Instance * pkDestination) const;
    // XP2 declaration 0x29181c0
    virtual void Process(GameCore::Diplomacy::Session::Instance * pkSession) = 0;
    // XP2 declaration 0x2918620
    virtual void ProcessResultAction();
    // XP2 declaration 0x2918630
    virtual void SendResultAction();
    // XP2 declaration 0x2918290
    virtual void ToVariants(GameCore::Diplomacy::Statement::ParameterMap & kMap, const GameCore::Diplomacy::Session::Instance * pkSession) const;
    // XP2 declaration 0x2918420
    virtual void FromVariants(const GameCore::Diplomacy::Statement::ParameterMap & kMap);
    // XP2 declaration 0x2918640
    virtual void SendNotification(const GameCore::Diplomacy::Session::Instance * pkSession, bool bIsProcessing) const;
    virtual bool GetNotificationText(Localization::String &, Localization::String &) const = 0;
    virtual GameCore::Diplomacy::Action::Types::Type GetActionType() const = 0;
    virtual bool ActionRequiresResponse() const = 0;
    virtual bool IsValid() const = 0;
    // XP2 declaration 0x2918ae0
    static void Register();
protected:
    // XP2 declaration 0x2918080
    Instance();
    // XP2 declaration 0x29180d0
    Instance(GameCore::Diplomacy::Statement::Types::Type eType);
    // XP2 declaration 0x29187a0
    virtual bool GetDefaultNotificationText(const char * szKey, Localization::String & kMessage, Localization::String & kSummary) const;
    // XP2 declaration 0x2918960
    virtual bool GetDefaultNotificationText(const char * szKey, const char * szSuffix, Localization::String & kMessage, Localization::String & kSummary) const;
};

} // namespace GameCore::Diplomacy::Statement

namespace GameCore::Diplomacy::Statement { class Instance; }

namespace GameCore::Diplomacy::Statement {

using List = eastl::list<GameCore::Diplomacy::Statement::Instance *, eastl::allocator>;

// Linux XP2 RVA 0x29110a0
inline PlayerTypes Instance::GetFromPlayer() const { return m_eFromPlayer; }

// Linux XP2 RVA 0x29110b0
inline PlayerTypes Instance::GetToPlayer() const { return m_eToPlayer; }

// Linux XP2 RVA 0x2915470
inline void Instance::SetFromPlayer(PlayerTypes ePlayer) { m_eFromPlayer = ePlayer; }

// Linux XP2 RVA 0x2915480
inline void Instance::SetToPlayer(PlayerTypes ePlayer) { m_eToPlayer = ePlayer; }

// Linux XP2 RVA 0x2917d10
inline void Instance::SetInitiator(PlayerTypes ePlayer) { m_eInitiator = ePlayer; }

// Linux XP2 RVA 0x29156d0
inline Types::Type Instance::GetType() const { return m_eType; }

// Linux XP2 RVA 0x29156e0
inline SubTypes::Type Instance::GetSubType() const { return m_eSubType; }

} // namespace GameCore::Diplomacy::Statement

#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Diplomacy::Statement {
inline void Instance::SetSubType(SubTypes::Type eSubType) { m_eSubType = eSubType; }
}
namespace GameCore::Diplomacy::Statement {
inline const AI::AiStateInformation& Instance::GetAiInformation() const { return m_xAiStateInformation; }
}
namespace GameCore::Diplomacy::Statement {
inline void Instance::SetAiInformation(const AI::AiStateInformation& info) { m_xAiStateInformation = info; }
}
namespace GameCore::Diplomacy::Statement {
inline SessionID Instance::GetSessionID() const { return m_idSession; }
}
namespace GameCore::Diplomacy::Statement {
inline void Instance::SetSessionID(SessionID id) { m_idSession = id; }
}
namespace GameCore::Diplomacy::Statement {
inline PlayerTypes Instance::GetInitiator() const { return m_eInitiator; }
}
namespace GameCore::Diplomacy::Statement {
inline ResponseTypes::Type Instance::GetResponseType() const { return m_eResponseType; }
}
namespace GameCore::Diplomacy::Statement {
inline void Instance::SetResponseType(ResponseTypes::Type eResponseType) { m_eResponseType = eResponseType; }
}

namespace GameCore::Diplomacy::Statement {
inline Instance::Instance()
    : m_eType(Types::Type::NO_DIPLOMACY_TYPE), m_eSubType(SubTypes::Type::NONE), m_eInitiator(PlayerTypes::NO_PLAYER),
      m_eFromPlayer(PlayerTypes::NO_PLAYER), m_eToPlayer(PlayerTypes::NO_PLAYER), m_idSession(~0u),
      m_eFromPlayerMood(MoodTypes::Type::UNDEFINED), m_eToPlayerMood(MoodTypes::Type::UNDEFINED),
      m_eResponseType(ResponseTypes::Type::NONE) {}
}
