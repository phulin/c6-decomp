#pragma once

#include "Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::Configuration::Game { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace Serialization { class IStream; }

#include "GameCore/AgendaTypes.hpp"
#include "GameCore/CivilizationLevelTypes.hpp"
#include "GameCore/CivilizationTypes.hpp"
#include "GameCore/EraTypes.hpp"
#include "GameCore/HandicapTypes.hpp"
#include "GameCore/LeaderRandomPoolTypes.hpp"
#include "GameCore/LeaderTypes.hpp"
#include "GameCore/PlayerColorTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/SlotStatus.hpp"
#include "GameCore/TeamTypes.hpp"

namespace GameCore::Configuration::Player {

class Instance {
    friend ::Serialization::IStream & operator>>(::Serialization::IStream &, GameCore::Configuration::Player::Instance &);
protected:
    GameCore::PlayerTypes m_eID;
    ::Data::TypedVariantMap * m_pkParent;
    ::Data::TypedVariantMap * m_pkVariants;
    GameCore::Configuration::Game::Instance * m_pkParentManager;
public:
    // XP2 declaration 0x28ead70
    Instance();
    // XP2 declaration 0x28ead90
    void Initialize(GameCore::Configuration::Game::Instance * pkParentManager, GameCore::PlayerTypes eID, ::Data::TypedVariantMap & kParent);
    // XP2 declaration 0x28eae80
    void UnInitialize();
    // XP2 declaration 0x263d860
    GameCore::PlayerTypes GetID() const;
    // XP2 declaration 0x28eb040
    GameCore::CivilizationTypes GetCivilizationTypeID() const;
    // XP2 declaration 0x28eb070
    const char * GetCivilizationTypeName(bool bReturnUnresolvedTypes) const;
    // XP2 declaration 0x28eb1d0
    const char * GetCivilizationDescription() const;
    // XP2 declaration 0x28eb220
    const char * GetCivilizationShortDescription() const;
    // XP2 declaration 0x28eb270
    const char * GetCivilizationAdjective() const;
    // XP2 declaration 0x28eb2c0
    GameCore::CivilizationLevelTypes GetCivilizationLevelTypeID() const;
    // XP2 declaration 0x28eb2f0
    const char * GetCivilizationLevelTypeName() const;
    // XP2 declaration 0x28eb710
    GameCore::LeaderTypes GetLeaderTypeID() const;
    // XP2 declaration 0x28eb740
    const char * GetLeaderTypeName(bool bReturnUnresolvedTypes) const;
    // XP2 declaration 0x28ebc70
    const char * GetLeaderName() const;
    // XP2 declaration 0x28ebcb0
    GameCore::LeaderRandomPoolTypes GetLeaderRandomPoolID() const;
    // XP2 declaration 0x28ebce0
    GameCore::TeamTypes GetTeam() const;
    // XP2 declaration 0x28ebd50
    const char * GetNickName() const;
    // XP2 declaration 0x28ebe00
    const char * GetSlotName() const;
    // XP2 declaration 0x28ebec0
    const char * GetPlayerName() const;
    // XP2 declaration 0x28ebf10
    GameCore::AgendaTypes GetAgendaTypeID() const;
    // XP2 declaration 0x28ebf40
    const char * GetAgendaTypeName() const;
    // XP2 declaration 0x28ebff0
    GameCore::HandicapTypes GetHandicapTypeID() const;
    // XP2 declaration 0x28ec020
    GameCore::PlayerColorTypes GetColor() const;
    // XP2 declaration 0x28eb9d0
    void SetColor(GameCore::PlayerColorTypes eColor);
    // XP2 declaration 0x28ec050
    GameCore::EraTypes GetStartingEraTypeID() const;
    // XP2 declaration 0x28ec0b0
    const char * GetStartingEraTypeName(bool bReturnUnresolvedTypes) const;
    // XP2 declaration 0x28ebe70
    GameCore::SlotStatus GetSlotStatus() const;
    // XP2 declaration 0x28ebea0
    bool IsHumanRequired() const;
    // XP2 declaration 0x28ec130
    GameCore::PlotCoord GetStartingPosition() const;
    // XP2 declaration 0x28ec1a0
    bool IsParticipant() const;
    // XP2 declaration 0x28ec1c0
    bool IsPossibleParticipant() const;
    // XP2 declaration 0x28ec1e0
    bool IsAvailable() const;
    // XP2 declaration 0x28ec200
    bool IsInUse() const;
    // XP2 declaration 0x28ec230
    bool IsHuman() const;
    // XP2 declaration 0x28ec240
    bool IsAI() const;
    // XP2 declaration 0x28ec220
    bool IsObserver() const;
    // XP2 declaration 0x28ec250
    bool IsClosed() const;
    // XP2 declaration 0x28ec260
    bool IsLocked() const;
    // XP2 declaration 0x28ec280
    void SetLocked(bool bState);
    // XP2 declaration 0x28ec2a0
    bool IsHidden() const;
    // XP2 declaration 0x28ec2d0
    void SetHidden(bool bState);
    // XP2 declaration 0x28ec2f0
    void SetAlive(bool bIsAlive);
    // XP2 declaration 0x28ec310
    bool IsAlive() const;
    // XP2 declaration 0x28ec340
    bool IsBarbarian() const;
    // XP2 declaration 0x28ec350
    bool IsMinor() const;
    // XP2 declaration 0x28eb9c0
    bool IsMajor() const;
    // XP2 declaration 0x29fbd40
    const ::Data::TypedVariantMap & GetValues() const;
    // XP2 declaration 0x29fbd30
    ::Data::TypedVariantMap & EditValues();
    // XP2 declaration 0x28eafc0
    void SetSlotStatus(GameCore::SlotStatus newStatus);
    // XP2 declaration 0x28ec110
    void SetHumanRequired(bool newHuman);
    // XP2 declaration 0x28eb0d0
    void SetCivilizationTypeName(const char * pszTypeName);
    // XP2 declaration 0x28eb200
    void SetCivilizationDescription(const char * pszText);
    // XP2 declaration 0x28eb250
    void SetCivilizationShortDescription(const char * pszText);
    // XP2 declaration 0x28eb2a0
    void SetCivilizationAdjective(const char * pszText);
    // XP2 declaration 0x28eb310
    void SetCivilizationLevelTypeName(const char * pszTypeName);
    // XP2 declaration 0x28eb3b0
    bool SetCivilizationDefaults();
    // XP2 declaration 0x28eb7a0
    void SetLeaderTypeName(const char * pszTypeName);
    // XP2 declaration 0x28eb9f0
    void SetAgendaTypeName(const char * pszTypeName);
    // XP2 declaration 0x28ebf60
    void SetStartingEraTypeName(const char * pszTypeName);
    // XP2 declaration 0x28ebc50
    void SetLeaderName(const char * leaderName);
    // XP2 declaration 0x28ebae0
    bool SetLeaderDefaults();
    // XP2 declaration 0x28ebd80
    void SetAsHuman();
    // XP2 declaration 0x28ebd90
    void SetAsAI();
    // XP2 declaration 0x28ebda0
    void SetHandicapTypeID(GameCore::HandicapTypes eHandicap);
    // XP2 declaration 0x28ec170
    void SetStartingPosition(GameCore::PlotCoord kLocation);
    // XP2 declaration 0x28ebd10
    void SetTeam(GameCore::TeamTypes eTeam);
};

} // namespace GameCore::Configuration::Player

namespace GameCore::Configuration::Player {

extern Data::VariantKey Key_LeaderRandomPoolID;

// Linux XP2 RVA 0x28ebcb0
inline LeaderRandomPoolTypes Instance::GetLeaderRandomPoolID() const {
    const auto* value = m_pkVariants->FindVariant(Key_LeaderRandomPoolID);
    return LeaderRandomPoolTypes(value ? int(*value) : 0);
}

} // namespace GameCore::Configuration::Player
