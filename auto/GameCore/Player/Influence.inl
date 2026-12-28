#pragma once
#include "GameCore/Player/Influence.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Influence.inl"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Player/PromiseData.hpp"
#include "FixedPointT.inl"
#include "FAutoVariableAccess.inl"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "AutoVariable/Functions.hpp"
#include "String/BasicT.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Logging.inl"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Definition/CivilizationLevel.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Definition/Government.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/IInstance.hpp"
#include "GameCore/Definition/Era_XP1.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Resource_Consumption.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Congress.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "Data/TypedVariant.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Units.inl"
#include "GameCore/Game/Signals.inl"
#include "GameCore/Unit/IInstance.inl"
#include "RecycledIDContainer.inl"
#include "GameCore/PlotCoordOperations.inl"
namespace GameCore::Player {
inline int Influence::GetTokensToGive() const {
    return m_iTokensToGive.get();
}
}
namespace GameCore::Player {
inline int Influence::GetTokensPerThreshold() const {
    return m_iTokensPerThreshold.get();
}
}
namespace GameCore::Player {
inline int Influence::GetDuplicateTokensWhenSameReligion() const {
    return m_iDuplicateTokensWhenSameReligion.get();
}
}
namespace GameCore::Player {
inline int Influence::GetPointsThreshold() const {
    return m_iPointsThreshold.get();
}
}
namespace GameCore::Player {
inline void Influence::ChangeDuplicateFirstTokens(int change) {
    SetDuplicateFirstTokens(GetDuplicateFirstTokens() + change);
}
}
namespace GameCore::Player {
inline void Influence::ChangeDuplicateTokensWhenRivalGovernment(int change) {
    SetDuplicateTokensWhenRivalGovernment(GetDuplicateTokensWhenRivalGovernment() + change);
}
}
namespace GameCore::Player {
inline void Influence::ChangeDuplicateTokensWhenTradeRouteTo(int change) {
    SetDuplicateTokensWhenTradeRouteTo(GetDuplicateTokensWhenTradeRouteTo() + change);
}
}
namespace GameCore::Player {
inline void Influence::ChangeTokensOnFirstToMeet(int change) {
    SetTokensOnFirstToMeet(GetTokensOnFirstToMeet() + change);
}
}
namespace GameCore::Player {
inline void Influence::ChangeTokensOnTradeRouteStarted(int change) {
    SetTokensOnTradeRouteStarted(GetTokensOnTradeRouteStarted() + change);
}
}
namespace GameCore::Player {
inline void Influence::ChangeTokensToGive(int change) {
    SetTokensToGive(GetTokensToGive() + change);
}
}
namespace GameCore::Player {
inline void Influence::SetNotEarningPoints(bool bNewValue) {
    m_bNotEarningPoints = bNewValue;
}
}
namespace GameCore::Player {
inline void Influence::ChangeDuplicateTokensWhenSameReligion(int change) {
    SetDuplicateTokensWhenSameReligion(GetDuplicateTokensWhenSameReligion() + change);
}
}
namespace GameCore::Player {
inline GameCore::FixedPoint Influence::GetPointsEarned() const {
    return m_xPointsEarned.get();
}
}
namespace GameCore::Player {
inline void Influence::SetTokensOnTradeRouteStarted(int value) {
    if (CanGiveInfluence()) {
        if (value < 0) value = 0;
        m_iTokensOnTradeRouteStarted = value;
    }
}
}
inline int GameCore::Player::Influence::GetSuzerainChangedCount() const { return m_iSuzerainChangedCount.get(); }
namespace GameCore::Player {
inline bool Influence::HasSuzerain() const {
    return GetSuzerain() != PlayerTypes::NO_PLAYER;
}
}
namespace GameCore::Player {
inline bool Influence::HasLevyActive() const {
    return GetLevyTurnCounter() >= 0;
}
}
namespace GameCore::Player {
inline void Influence::ChangeYieldPerGivenToken(YieldTypes yield, FixedPoint change) {
    SetYieldPerGivenToken(yield, GetYieldPerGivenToken(yield) + change);
}
}
namespace GameCore::Player {
inline void Influence::ChangeYieldPerTributary(YieldTypes yield, FixedPoint change) {
    SetYieldPerTributary(yield, GetYieldPerTributary(yield) + change);
}
}
namespace GameCore::Player {
inline void Influence::ChangeYieldModifierPerTributary(YieldTypes yield, FixedPoint change) {
    SetYieldModifierPerTributary(yield, GetYieldModifierPerTributary(yield) + change);
}
}
namespace GameCore::Player {
inline void Influence::SetPointsThreshold(int value) {
    if (value < 0) value = 0;
    m_iPointsThreshold = value;
    Reporting::Event::Send(Reporting::Event::Type(0xd35e571du), int(GetPlayer().GetID()));
}
}
namespace GameCore::Player {
inline void Influence::SetTokensPerThreshold(int value) {
    if (value < 0) value = 0;
    m_iTokensPerThreshold = value;
    Reporting::Event::Send(Reporting::Event::Type(0xd35e571du), int(GetPlayer().GetID()));
}
}
namespace GameCore::Player {
inline void Influence::GrantPlayerSuzerainship(PlayerTypes fromPlayer) {
    auto * sender = Manager::GetInstance().EditValidPlayer(fromPlayer);
    if (!sender) return;
    sender->EditDiplomacy().MakePeaceWith(GetPlayer().GetID(), true);
    int minimumTokensRequired = Context::Globals::GetParameters()->INFLUENCE_TOKENS_MINIMUM_FOR_SUZERAIN();
    const int mostTokensReceived = GetMostTokensReceived();
    const int tokensRequired = minimumTokensRequired > mostTokensReceived
        ? minimumTokensRequired : mostTokensReceived + 1;
    if (!CanReceiveInfluence() ||
        !Context::Globals::GetPlayer(fromPlayer).GetInfluence().CanGiveTokensToAnyPlayer()) return;
    SetTokensReceived(fromPlayer, tokensRequired);
}
}
namespace GameCore::Player {
inline int Influence::GetDuplicateFirstTokens() const {
    return m_iDuplicateFirstTokens.get();
}
}
namespace GameCore::Player {
inline int Influence::GetDuplicateTokensWhenRivalGovernment() const {
    return m_iDuplicateTokensWhenRivalGovernment.get();
}
}
namespace GameCore::Player {
inline int Influence::GetDuplicateTokensWhenTradeRouteTo() const {
    return m_iDuplicateTokensWhenTradeRouteTo.get();
}
}
namespace GameCore::Player {
inline int Influence::GetTokensOnFirstToMeet() const {
    return m_iTokensOnFirstToMeet.get();
}
}
namespace GameCore::Player {
inline int Influence::GetTokensOnTradeRouteStarted() const {
    return m_iTokensOnTradeRouteStarted.get();
}
}
namespace GameCore::Player {
inline void Influence::ChangePointsThreshold(int change) {
    SetPointsThreshold(GetPointsThreshold() + change);
}
}
namespace GameCore::Player {
inline void Influence::ChangeTokensPerThreshold(int change) {
    SetTokensPerThreshold(GetTokensPerThreshold() + change);
}
}
namespace GameCore::Player {
inline void Influence::ChangeBasePointsPerTurn(FixedPoint change) {
    SetBasePointsPerTurn(m_xBasePointsPerTurn.get() + change);
}
}
namespace GameCore::Player {
inline void Influence::ChangePointsEarned(FixedPoint change) {
    SetPointsEarned(GetPointsEarned() + change);
}
}
namespace GameCore::Player {
inline void Influence::ManageIndividualLevies() {
    eastl::vector<GameCore::Player::UnitID, eastl::allocator> unitsToReturn;
    for (const auto & unit : GetPlayer().GetUnits().GetList()) {
        if (unit.IsLevied() && !unit.IsDelayedDeath() && unit.GetOriginalOwner() != unit.GetOwner()) {
            const auto * pLevyTurn = unit.GetDynamicProperties().FindVariant(0xa61b2d8cu);
            const auto * pLevyDuration = unit.GetDynamicProperties().FindVariant(0x22d3a66au);
            if (pLevyTurn && pLevyDuration &&
                static_cast<int>(*pLevyTurn) + static_cast<int>(*pLevyDuration) <=
                    Context::Globals::GetGame()->GetCurrentGameTurn())
                unitsToReturn.push_back(unit.GetComponentID());
        }
    }
    for (GameCore::Player::UnitID id : unitsToReturn) {
        if (auto * unit = Unit::CManager::EditUnit(id)) {
            if (Context::Globals::IsPlayerAlive(unit->GetOriginalOwner()))
                Unit::Manager::Edit().ChangeOwner(unit, unit->GetOriginalOwner(), false, true, nullptr);
            else
                Unit::Manager::Edit().Kill(unit, true, PlayerTypes::NO_PLAYER);
        }
    }
    Reporting::Event::Send(0xf2f69b23u, int(GetPlayer().GetID()));
}
}
namespace GameCore::Player {
inline void Influence::OnTradeRouteStarted(GameCore::Player::CityID origin,
                                    GameCore::Player::CityID destination) {
    if (!origin.IsValid() || !destination.IsValid()) return;
    auto & owner = Manager::Edit().EditPlayer(origin.GetOwner());
    auto & recipient = Manager::Edit().EditPlayer(destination.GetOwner());
    if (owner.GetID() != GetPlayer().GetID() || !owner.GetInfluence().CanGiveInfluence() ||
        !recipient.GetInfluence().CanReceiveInfluenceFrom(owner.GetID())) return;
    if (owner.GetInfluence().GetTokensOnTradeRouteStarted() < 0) return;
    for (int i = 0; i < owner.GetInfluence().GetTokensOnTradeRouteStarted(); ++i)
        owner.EditInfluence().GiveFreeTokenToPlayer(recipient.GetID());
}
}
