#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyThirdPartyEffects.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/Warning.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/DiplomacyConvertCity.hpp"
#include "GameEffects/Effects/DiplomacyCulturalId.hpp"
#include "GameEffects/Effects/DiplomacyTension.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/DiplomacyThirdPartyEffects.cpp.h"
#include <cstring>

// Linux XP2 RVA 0x2369400
bool GameEffects::Effects::DiplomacyThirdPartyEffects::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2368260
const char * DiplomacyThirdPartyEffects::GetTypeName() { return "EFFECT_DIPLOMACY_THIRD_PARTY_EFFECTS"; }

// Linux XP2 RVA 0x2368270
void DiplomacyThirdPartyEffects::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23693f0
bool DiplomacyThirdPartyEffects::Remove(const GameEffects::PlayerReference & object, int modifierId) { return true; }

// Linux XP2 RVA 0x2368160
GameEffects::Effects::DiplomacyThirdPartyEffects::ThirdPartyEffectType DiplomacyThirdPartyEffects::ConvertTPETNameToEnum(const char * pTPETName) {
    if (!std::strcmp(pTPETName, "DeclaredSurpriseWarOnFriend")) return TPET_DeclaredSurpriseWarOnFriend;
    if (!std::strcmp(pTPETName, "DenoucedFriend")) return TPET_DenoucedFriend;
    if (!std::strcmp(pTPETName, "DeclaredFriendshipWithFriend")) return TPET_DeclaredFriendshipWithFriend;
    if (!std::strcmp(pTPETName, "AlliedWithFriend")) return TPET_AlliedWithFriend;
    if (!std::strcmp(pTPETName, "DeclaredSurpriseWarOnEnemy")) return TPET_DeclaredSurpriseWarOnEnemy;
    if (!std::strcmp(pTPETName, "DenouncedEnemy")) return TPET_DenouncedEnemy;
    if (!std::strcmp(pTPETName, "DeclaredFriendshipWithEnemy")) return TPET_DeclaredFriendshipWithEnemy;
    if (!std::strcmp(pTPETName, "AlliedWithEnemy")) return TPET_AlliedWithEnemy;
    return TPET_NONE;
}

// Linux XP2 RVA 0x2368280
bool DiplomacyThirdPartyEffects::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_eEfectType = ConvertTPETNameToEnum(args.GetStringValue("EffectType", "NONE").c_str());
    m_iMaxEffectMagnitude = args.GetNumericValue("MaxEffectMagnitude", 10).AsInt();
    m_iEffectAmountPerIncident = args.GetNumericValue("AmountPerIncident", 5).AsInt();
    m_iTurnsForIncidentToFadeOut = args.GetNumericValue("TurnsForIncidentToFadeOut", 30).AsInt();
    return true;
}

// Linux XP2 RVA 0x2368400
bool DiplomacyThirdPartyEffects::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    const GameCore::PlayerTypes owner = GetOwner()->GetID();
    const GameCore::PlayerTypes opponent = object->GetID();
    int value = 0;
    switch (m_eEfectType) {
    case TPET_DeclaredSurpriseWarOnFriend:
        value = CalculateDeclaredSurpriseWarOnFriend(owner, opponent);
        break;
    case TPET_DenoucedFriend:
        value = CalculateDenoucedFriend(owner, opponent);
        break;
    case TPET_DeclaredFriendshipWithFriend:
        value = CalculateDeclaredFriendshipWithFriend(owner, opponent);
        break;
    case TPET_AlliedWithFriend:
        value = CalculateAlliedWithFriend(owner, opponent);
        break;
    case TPET_DeclaredSurpriseWarOnEnemy:
        value = CalculateDeclaredSurpriseWarOnEnemy(owner, opponent);
        break;
    case TPET_DenouncedEnemy:
        value = CalculateDenouncedEnemy(owner, opponent);
        break;
    case TPET_DeclaredFriendshipWithEnemy:
        value = CalculateDeclaredFriendshipWithEnemy(owner, opponent);
        break;
    case TPET_AlliedWithEnemy:
        value = CalculateAlliedWithEnemy(owner, opponent);
        break;
    case TPET_NONE:
        break;
    default:
        break;
    }
    if (value < -m_iMaxEffectMagnitude)
        value = -m_iMaxEffectMagnitude;
    if (value > m_iMaxEffectMagnitude)
        value = m_iMaxEffectMagnitude;
    SetModifierValue(value);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x23684f0
int DiplomacyThirdPartyEffects::CalculateDeclaredSurpriseWarOnFriend(GameCore::PlayerTypes owningPlayer,
                                                                      GameCore::PlayerTypes opponentPlayer) {
    int retVal = 0;
    GameCore::Player::Instance & Owner = GameCore::Context::Globals::GetPlayer(owningPlayer);
    GameCore::Player::Instance & Opponent = GameCore::Context::Globals::GetPlayer(opponentPlayer);
    const GameCore::Game::DiplomaticRelations & gameDiplomacy = GameCore::Game::DiplomaticRelations::Get();
    for (const auto & majorCiv : GameCore::Context::Globals::GetGame()->GetPlayerManager().GetAliveMajors()) {
        const GameCore::PlayerTypes civID = majorCiv->GetID();
        if (!Owner.GetDiplomacy().HasDeclaredFriendship(civID) && !Owner.GetDiplomacy().HasAllied(civID))
            continue;
        if (!Opponent.GetDiplomacy().IsAtWarWith(civID))
            continue;
        if (gameDiplomacy.GetWarType(opponentPlayer, civID) != static_cast<GameCore::WarTypes>(0x4396d725))
            continue;
        if (!gameDiplomacy.StartedWarWith(opponentPlayer, civID))
            continue;
        const int iCurrentTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
        int turnsSince = iCurrentTurn - Opponent.GetDiplomacy().GetAtWarChangeTurn(civID);
        if (turnsSince < 0)
            turnsSince = 0;
        if (turnsSince > m_iTurnsForIncidentToFadeOut)
            turnsSince = m_iTurnsForIncidentToFadeOut;
        const GameCore::FixedPoint fadePercent =
            GameCore::FixedPoint(m_iTurnsForIncidentToFadeOut - turnsSince) /
            GameCore::FixedPoint(m_iTurnsForIncidentToFadeOut);
        const GameCore::FixedPoint fadedScore =
            fadePercent * GameCore::FixedPoint(m_iEffectAmountPerIncident);
        retVal += fadedScore >= GameCore::FixedPoint(0) ? fadedScore.Ceil() : fadedScore.Floor();
    }
    return retVal;
}

// Linux XP2 RVA 0x2368710
int DiplomacyThirdPartyEffects::CalculateDenoucedFriend(GameCore::PlayerTypes owningPlayer,
                                                        GameCore::PlayerTypes opponentPlayer) {
    int retVal = 0;
    GameCore::Player::Instance & Owner = GameCore::Context::Globals::GetPlayer(owningPlayer);
    GameCore::Player::Instance & Opponent = GameCore::Context::Globals::GetPlayer(opponentPlayer);
    for (const auto & majorCiv : GameCore::Context::Globals::GetGame()->GetPlayerManager().GetAliveMajors()) {
        const GameCore::PlayerTypes civID = majorCiv->GetID();
        if (!Owner.GetDiplomacy().HasDeclaredFriendship(civID) && !Owner.GetDiplomacy().HasAllied(civID))
            continue;
        if (!Opponent.GetDiplomacy().HasDenounced(civID))
            continue;
        const int iCurrentTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
        int turnsSince = iCurrentTurn - Opponent.GetDiplomacy().GetDenouncedTurn(civID);
        if (turnsSince < 0)
            turnsSince = 0;
        if (turnsSince > m_iTurnsForIncidentToFadeOut)
            turnsSince = m_iTurnsForIncidentToFadeOut;
        const GameCore::FixedPoint fadePercent =
            GameCore::FixedPoint(m_iTurnsForIncidentToFadeOut - turnsSince) /
            GameCore::FixedPoint(m_iTurnsForIncidentToFadeOut);
        const GameCore::FixedPoint fadedScore =
            fadePercent * GameCore::FixedPoint(m_iEffectAmountPerIncident);
        retVal += fadedScore >= GameCore::FixedPoint(0) ? fadedScore.Ceil() : fadedScore.Floor();
    }
    return retVal;
}

// Linux XP2 RVA 0x23688d0
int DiplomacyThirdPartyEffects::CalculateDeclaredFriendshipWithFriend(GameCore::PlayerTypes owningPlayer,
                                                                      GameCore::PlayerTypes opponentPlayer) {
    int retVal = 0;
    GameCore::Player::Instance & Owner = GameCore::Context::Globals::GetPlayer(owningPlayer);
    GameCore::Player::Instance & Opponent = GameCore::Context::Globals::GetPlayer(opponentPlayer);
    const GameCore::Game::DiplomaticRelations & gameDiplomacy = GameCore::Game::DiplomaticRelations::Get();
    for (const auto & majorCiv : GameCore::Context::Globals::GetGame()->GetPlayerManager().GetAliveMajors()) {
        const GameCore::PlayerTypes civID = majorCiv->GetID();
        if (!Owner.GetDiplomacy().HasDeclaredFriendship(civID) && !Owner.GetDiplomacy().HasAllied(civID))
            continue;
        if (!Opponent.GetDiplomacy().HasDeclaredFriendship(civID))
            continue;
        const int iCurrentTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
        int turnsSince = iCurrentTurn - gameDiplomacy.GetDeclaredFriendshipTurn(opponentPlayer, civID);
        if (turnsSince < 0)
            turnsSince = 0;
        if (turnsSince > m_iTurnsForIncidentToFadeOut)
            turnsSince = m_iTurnsForIncidentToFadeOut;
        const GameCore::FixedPoint fadePercent =
            GameCore::FixedPoint(m_iTurnsForIncidentToFadeOut - turnsSince) /
            GameCore::FixedPoint(m_iTurnsForIncidentToFadeOut);
        const GameCore::FixedPoint fadedScore =
            fadePercent * GameCore::FixedPoint(m_iEffectAmountPerIncident);
        retVal += fadedScore >= GameCore::FixedPoint(0) ? fadedScore.Ceil() : fadedScore.Floor();
    }
    return retVal;
}

// Linux XP2 RVA 0x2368aa0
int DiplomacyThirdPartyEffects::CalculateAlliedWithFriend(GameCore::PlayerTypes owningPlayer,
                                                          GameCore::PlayerTypes opponentPlayer) {
    int retVal = 0;
    GameCore::Player::Instance & Owner = GameCore::Context::Globals::GetPlayer(owningPlayer);
    GameCore::Player::Instance & Opponent = GameCore::Context::Globals::GetPlayer(opponentPlayer);
    const GameCore::Game::DiplomaticRelations & gameDiplomacy = GameCore::Game::DiplomaticRelations::Get();
    for (const auto & majorCiv : GameCore::Context::Globals::GetGame()->GetPlayerManager().GetAliveMajors()) {
        const GameCore::PlayerTypes civID = majorCiv->GetID();
        if (!Owner.GetDiplomacy().HasDeclaredFriendship(civID) && !Owner.GetDiplomacy().HasAllied(civID))
            continue;
        if (!Opponent.GetDiplomacy().HasAllied(civID))
            continue;
        const int iCurrentTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
        int turnsSince = iCurrentTurn - gameDiplomacy.GetDeclaredAllianceTurn(opponentPlayer, civID);
        if (turnsSince < 0)
            turnsSince = 0;
        if (turnsSince > m_iTurnsForIncidentToFadeOut)
            turnsSince = m_iTurnsForIncidentToFadeOut;
        const GameCore::FixedPoint fadePercent =
            GameCore::FixedPoint(m_iTurnsForIncidentToFadeOut - turnsSince) /
            GameCore::FixedPoint(m_iTurnsForIncidentToFadeOut);
        const GameCore::FixedPoint fadedScore =
            fadePercent * GameCore::FixedPoint(m_iEffectAmountPerIncident);
        retVal += fadedScore >= GameCore::FixedPoint(0) ? fadedScore.Ceil() : fadedScore.Floor();
    }
    return retVal;
}

// Linux XP2 RVA 0x2368c70
int DiplomacyThirdPartyEffects::CalculateDeclaredSurpriseWarOnEnemy(GameCore::PlayerTypes owningPlayer,
                                                                    GameCore::PlayerTypes opponentPlayer) {
    int retVal = 0;
    GameCore::Player::Instance & Owner = GameCore::Context::Globals::GetPlayer(owningPlayer);
    GameCore::Player::Instance & Opponent = GameCore::Context::Globals::GetPlayer(opponentPlayer);
    const GameCore::Game::DiplomaticRelations & gameDiplomacy = GameCore::Game::DiplomaticRelations::Get();
    for (const auto & majorCiv : GameCore::Context::Globals::GetGame()->GetPlayerManager().GetAliveMajors()) {
        const GameCore::PlayerTypes civID = majorCiv->GetID();
        if (!Owner.GetDiplomacy().HasDenounced(civID) && !Owner.GetDiplomacy().IsAtWarWith(civID))
            continue;
        if (!Opponent.GetDiplomacy().IsAtWarWith(civID))
            continue;
        if (gameDiplomacy.GetWarType(opponentPlayer, civID) != static_cast<GameCore::WarTypes>(0x4396d725))
            continue;
        if (!gameDiplomacy.StartedWarWith(opponentPlayer, civID))
            continue;
        const int iCurrentTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
        int turnsSince = iCurrentTurn - Opponent.GetDiplomacy().GetAtWarChangeTurn(civID);
        if (turnsSince < 0)
            turnsSince = 0;
        if (turnsSince > m_iTurnsForIncidentToFadeOut)
            turnsSince = m_iTurnsForIncidentToFadeOut;
        const GameCore::FixedPoint fadePercent =
            GameCore::FixedPoint(m_iTurnsForIncidentToFadeOut - turnsSince) /
            GameCore::FixedPoint(m_iTurnsForIncidentToFadeOut);
        const GameCore::FixedPoint fadedScore =
            fadePercent * GameCore::FixedPoint(m_iEffectAmountPerIncident);
        retVal += fadedScore >= GameCore::FixedPoint(0) ? fadedScore.Ceil() : fadedScore.Floor();
    }
    return retVal;
}

// Linux XP2 RVA 0x2368e90
int DiplomacyThirdPartyEffects::CalculateDenouncedEnemy(GameCore::PlayerTypes owningPlayer,
                                                        GameCore::PlayerTypes opponentPlayer) {
    int retVal = 0;
    GameCore::Player::Instance & Owner = GameCore::Context::Globals::GetPlayer(owningPlayer);
    GameCore::Player::Instance & Opponent = GameCore::Context::Globals::GetPlayer(opponentPlayer);
    for (const auto & majorCiv : GameCore::Context::Globals::GetGame()->GetPlayerManager().GetAliveMajors()) {
        const GameCore::PlayerTypes civID = majorCiv->GetID();
        if (!Owner.GetDiplomacy().HasDenounced(civID) && !Owner.GetDiplomacy().IsAtWarWith(civID))
            continue;
        if (!Opponent.GetDiplomacy().HasDenounced(civID))
            continue;
        const int iCurrentTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
        int turnsSince = iCurrentTurn - Opponent.GetDiplomacy().GetDenouncedTurn(civID);
        if (turnsSince < 0)
            turnsSince = 0;
        if (turnsSince > m_iTurnsForIncidentToFadeOut)
            turnsSince = m_iTurnsForIncidentToFadeOut;
        const GameCore::FixedPoint fadePercent =
            GameCore::FixedPoint(m_iTurnsForIncidentToFadeOut - turnsSince) /
            GameCore::FixedPoint(m_iTurnsForIncidentToFadeOut);
        const GameCore::FixedPoint fadedScore =
            fadePercent * GameCore::FixedPoint(m_iEffectAmountPerIncident);
        retVal += fadedScore >= GameCore::FixedPoint(0) ? fadedScore.Ceil() : fadedScore.Floor();
    }
    return retVal;
}

// Linux XP2 RVA 0x2369050
int DiplomacyThirdPartyEffects::CalculateDeclaredFriendshipWithEnemy(GameCore::PlayerTypes owningPlayer,
                                                                     GameCore::PlayerTypes opponentPlayer) {
    int retVal = 0;
    GameCore::Player::Instance & Owner = GameCore::Context::Globals::GetPlayer(owningPlayer);
    GameCore::Player::Instance & Opponent = GameCore::Context::Globals::GetPlayer(opponentPlayer);
    const GameCore::Game::DiplomaticRelations & gameDiplomacy = GameCore::Game::DiplomaticRelations::Get();
    for (const auto & majorCiv : GameCore::Context::Globals::GetGame()->GetPlayerManager().GetAliveMajors()) {
        const GameCore::PlayerTypes civID = majorCiv->GetID();
        if (!Owner.GetDiplomacy().HasDenounced(civID) && !Owner.GetDiplomacy().IsAtWarWith(civID))
            continue;
        if (!Opponent.GetDiplomacy().HasDeclaredFriendship(civID))
            continue;
        const int iCurrentTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
        int turnsSince = iCurrentTurn - gameDiplomacy.GetDeclaredFriendshipTurn(opponentPlayer, civID);
        if (turnsSince < 0)
            turnsSince = 0;
        if (turnsSince > m_iTurnsForIncidentToFadeOut)
            turnsSince = m_iTurnsForIncidentToFadeOut;
        const GameCore::FixedPoint fadePercent =
            GameCore::FixedPoint(m_iTurnsForIncidentToFadeOut - turnsSince) /
            GameCore::FixedPoint(m_iTurnsForIncidentToFadeOut);
        const GameCore::FixedPoint fadedScore =
            fadePercent * GameCore::FixedPoint(m_iEffectAmountPerIncident);
        retVal += fadedScore >= GameCore::FixedPoint(0) ? fadedScore.Ceil() : fadedScore.Floor();
    }
    return retVal;
}

// Linux XP2 RVA 0x2369220
int DiplomacyThirdPartyEffects::CalculateAlliedWithEnemy(GameCore::PlayerTypes owningPlayer,
                                                         GameCore::PlayerTypes opponentPlayer) {
    int retVal = 0;
    GameCore::Player::Instance & Owner = GameCore::Context::Globals::GetPlayer(owningPlayer);
    GameCore::Player::Instance & Opponent = GameCore::Context::Globals::GetPlayer(opponentPlayer);
    const GameCore::Game::DiplomaticRelations & gameDiplomacy = GameCore::Game::DiplomaticRelations::Get();
    for (const auto & majorCiv : GameCore::Context::Globals::GetGame()->GetPlayerManager().GetAliveMajors()) {
        const GameCore::PlayerTypes civID = majorCiv->GetID();
        if (!Owner.GetDiplomacy().HasDenounced(civID) && !Owner.GetDiplomacy().IsAtWarWith(civID))
            continue;
        if (!Opponent.GetDiplomacy().HasAllied(civID))
            continue;
        const int iCurrentTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
        int turnsSince = iCurrentTurn - gameDiplomacy.GetDeclaredAllianceTurn(opponentPlayer, civID);
        if (turnsSince < 0)
            turnsSince = 0;
        if (turnsSince > m_iTurnsForIncidentToFadeOut)
            turnsSince = m_iTurnsForIncidentToFadeOut;
        const GameCore::FixedPoint fadePercent =
            GameCore::FixedPoint(m_iTurnsForIncidentToFadeOut - turnsSince) /
            GameCore::FixedPoint(m_iTurnsForIncidentToFadeOut);
        const GameCore::FixedPoint fadedScore =
            fadePercent * GameCore::FixedPoint(m_iEffectAmountPerIncident);
        retVal += fadedScore >= GameCore::FixedPoint(0) ? fadedScore.Ceil() : fadedScore.Floor();
    }
    return retVal;
}


// Linux XP2 RVA 0x2369410
void DiplomacyThirdPartyEffects::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/DiplomacyThirdPartyEffects.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyThirdPartyEffects>> autoregDiplomacyThirdPartyEffects;
}
