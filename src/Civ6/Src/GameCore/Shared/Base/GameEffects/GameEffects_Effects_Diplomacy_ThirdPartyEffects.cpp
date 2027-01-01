#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_ThirdPartyEffects.h"

#include <iterator>

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Warning.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_ConvertCity.h"

#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_DiplomacyCulturalId.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_Diplomacy_Tension.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include <cstring>

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"

namespace GameEffects::Effects {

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

} // namespace GameEffects::Effects

namespace {

GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyThirdPartyEffects>> autoregDiplomacyThirdPartyEffects;

} // namespace

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2368240
const char * DiplomacyThirdPartyEffects::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    const char* outStr = nullptr;
    switch (m_eEfectType) {
    case TPET_DeclaredSurpriseWarOnFriend:
        outStr = "LOC_TOOLTIP_SAMPLE_DIPLOMACY_DECLARED_SURPRISE_WAR_ON_FRIEND";
        break;
    case TPET_DenoucedFriend:
        outStr = "LOC_TOOLTIP_SAMPLE_DIPLOMACY_DENOUNCED_FRIEND";
        break;
    case TPET_DeclaredFriendshipWithFriend:
        outStr = "LOC_TOOLTIP_SAMPLE_DIPLOMACY_DECLARED_FRIENDHIP_With_FRIEND";
        break;
    case TPET_AlliedWithFriend:
        outStr = "LOC_TOOLTIP_SAMPLE_DIPLOMACY_ALLIED_WITH_FRIEND";
        break;
    case TPET_DeclaredSurpriseWarOnEnemy:
        outStr = "LOC_TOOLTIP_SAMPLE_DIPLOMACY_DECLARED_SURPRISE_WAR_ON_ENEMY";
        break;
    case TPET_DenouncedEnemy:
        outStr = "LOC_TOOLTIP_SAMPLE_DIPLOMACY_DENOUNCED_ENEMY";
        break;
    case TPET_DeclaredFriendshipWithEnemy:
        outStr = "LOC_TOOLTIP_SAMPLE_DIPLOMACY_DECLARED_FRIENDSHIP_WITH_ENEMY";
        break;
    case TPET_AlliedWithEnemy:
        outStr = "LOC_TOOLTIP_SAMPLE_DIPLOMACY_ALLIED_WITH_ENEMY";
        break;
    default:
        break;
    }
    return outStr;
}

// Linux XP2 RVA 0x2368260
const char * DiplomacyThirdPartyEffects::GetTypeName() { return "EFFECT_DIPLOMACY_THIRD_PARTY_EFFECTS"; }

// Linux XP2 RVA 0x2368270
void DiplomacyThirdPartyEffects::GetTypeInfo(GameEffects::TypeInfo &) {}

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
    value = (((value) > (-m_iMaxEffectMagnitude) ? (value) : (-m_iMaxEffectMagnitude)) < m_iMaxEffectMagnitude ? ((value) > (-m_iMaxEffectMagnitude) ? (value) : (-m_iMaxEffectMagnitude)) : m_iMaxEffectMagnitude);
    SetModifierValue(value);
    return DiplomacySimpleEffect::Apply(object, modifierId);
}

// Linux XP2 RVA 0x23693f0
bool DiplomacyThirdPartyEffects::Remove(const GameEffects::PlayerReference & object, int modifierId) { return true; }

} // namespace GameEffects::Effects

// Linux XP2 RVA 0x2369400
bool GameEffects::Effects::DiplomacyThirdPartyEffects::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2369410
void DiplomacyThirdPartyEffects::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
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
        turnsSince = (turnsSince > 0 ? turnsSince : 0) < m_iTurnsForIncidentToFadeOut ? (turnsSince > 0 ? turnsSince : 0) : m_iTurnsForIncidentToFadeOut;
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
        if (turnsSince < 0) turnsSince = 0;
        turnsSince = (turnsSince > 0 ? turnsSince : 0) < m_iTurnsForIncidentToFadeOut ? (turnsSince > 0 ? turnsSince : 0) : m_iTurnsForIncidentToFadeOut;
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
        turnsSince = (turnsSince > 0 ? turnsSince : 0) < m_iTurnsForIncidentToFadeOut ? (turnsSince > 0 ? turnsSince : 0) : m_iTurnsForIncidentToFadeOut;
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
        turnsSince = (turnsSince > 0 ? turnsSince : 0) < m_iTurnsForIncidentToFadeOut ? (turnsSince > 0 ? turnsSince : 0) : m_iTurnsForIncidentToFadeOut;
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
        turnsSince = (turnsSince > 0 ? turnsSince : 0) < m_iTurnsForIncidentToFadeOut ? (turnsSince > 0 ? turnsSince : 0) : m_iTurnsForIncidentToFadeOut;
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
        if (turnsSince < 0) turnsSince = 0;
        turnsSince = (turnsSince > 0 ? turnsSince : 0) < m_iTurnsForIncidentToFadeOut ? (turnsSince > 0 ? turnsSince : 0) : m_iTurnsForIncidentToFadeOut;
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
        turnsSince = (turnsSince > 0 ? turnsSince : 0) < m_iTurnsForIncidentToFadeOut ? (turnsSince > 0 ? turnsSince : 0) : m_iTurnsForIncidentToFadeOut;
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
        turnsSince = (turnsSince > 0 ? turnsSince : 0) < m_iTurnsForIncidentToFadeOut ? (turnsSince > 0 ? turnsSince : 0) : m_iTurnsForIncidentToFadeOut;
        const GameCore::FixedPoint fadePercent =
            GameCore::FixedPoint(m_iTurnsForIncidentToFadeOut - turnsSince) /
            GameCore::FixedPoint(m_iTurnsForIncidentToFadeOut);
        const GameCore::FixedPoint fadedScore =
            fadePercent * GameCore::FixedPoint(m_iEffectAmountPerIncident);
        retVal += fadedScore >= GameCore::FixedPoint(0) ? fadedScore.Ceil() : fadedScore.Floor();
    }
    return retVal;
}

} // namespace GameEffects::Effects
