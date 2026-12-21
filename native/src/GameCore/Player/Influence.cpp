#include "FixedPointT.inl"
#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/ParentPtr.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b25010
const GameCore::Player::Instance & Influence::GetPlayer() const {
    return *m_pPlayer;
}

// Linux XP2 RVA 0x2b25870
GameCore::Player::Instance & Influence::EditPlayer() {
    return *m_pPlayer;
}

} // namespace GameCore::Player

#include "GameCore/Context/Globals.hpp"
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
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Definition/Government.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x208ec40
int Influence::GetTokensToGive() const {
    return m_iTokensToGive.get();
}

// Linux XP2 RVA 0x208ec50
int Influence::GetTokensPerThreshold() const {
    return m_iTokensPerThreshold.get();
}

// Linux XP2 RVA 0x208ec70
int Influence::GetDuplicateTokensWhenSameReligion() const {
    return m_iDuplicateTokensWhenSameReligion.get();
}

// Linux XP2 RVA 0x20dec50
int Influence::GetPointsThreshold() const {
    return m_iPointsThreshold.get();
}

// Linux XP2 RVA 0x2420f40
void Influence::ChangeDuplicateFirstTokens(int change) {
    SetDuplicateFirstTokens(GetDuplicateFirstTokens() + change);
}

// Linux XP2 RVA 0x2420f80
void Influence::ChangeDuplicateTokensWhenRivalGovernment(int change) {
    SetDuplicateTokensWhenRivalGovernment(GetDuplicateTokensWhenRivalGovernment() + change);
}

// Linux XP2 RVA 0x2420fc0
void Influence::ChangeDuplicateTokensWhenTradeRouteTo(int change) {
    SetDuplicateTokensWhenTradeRouteTo(GetDuplicateTokensWhenTradeRouteTo() + change);
}

// Linux XP2 RVA 0x2421aa0
void Influence::ChangeTokensOnFirstToMeet(int change) {
    SetTokensOnFirstToMeet(GetTokensOnFirstToMeet() + change);
}

// Linux XP2 RVA 0x2421ae0
void Influence::ChangeTokensOnTradeRouteStarted(int change) {
    SetTokensOnTradeRouteStarted(GetTokensOnTradeRouteStarted() + change);
}

// Linux XP2 RVA 0x2423e90
void Influence::ChangeTokensToGive(int change) {
    SetTokensToGive(GetTokensToGive() + change);
}

// Linux XP2 RVA 0x24287f0
void Influence::SetNotEarningPoints(bool bNewValue) {
    m_bNotEarningPoints = bNewValue;
}

// Linux XP2 RVA 0x2428900
void Influence::ChangeDuplicateTokensWhenSameReligion(int change) {
    SetDuplicateTokensWhenSameReligion(GetDuplicateTokensWhenSameReligion() + change);
}

// Linux XP2 RVA 0x243ada0
int Influence::GetDuplicateFirstTokens() const {
    return m_iDuplicateFirstTokens.get();
}

// Linux XP2 RVA 0x243adb0
int Influence::GetDuplicateTokensWhenRivalGovernment() const {
    return m_iDuplicateTokensWhenRivalGovernment.get();
}

// Linux XP2 RVA 0x243adc0
int Influence::GetDuplicateTokensWhenTradeRouteTo() const {
    return m_iDuplicateTokensWhenTradeRouteTo.get();
}

// Linux XP2 RVA 0x243b470
int Influence::GetTokensOnFirstToMeet() const {
    return m_iTokensOnFirstToMeet.get();
}

// Linux XP2 RVA 0x243b480
int Influence::GetTokensOnTradeRouteStarted() const {
    return m_iTokensOnTradeRouteStarted.get();
}

// Linux XP2 RVA 0x27de9c0
GameCore::FixedPoint Influence::GetPointsEarned() const {
    return m_xPointsEarned.get();
}

// Linux XP2 RVA 0x2b21830
void Influence::SetDuplicateFirstTokens(int value) {
    if (CanGiveInfluence()) {
        if (value < 0) value = 0;
        m_iDuplicateFirstTokens = value;
    }
}

// Linux XP2 RVA 0x2b21870
void Influence::SetTokensOnFirstToMeet(int value) {
    if (CanGiveInfluence()) {
        if (value < 0) value = 0;
        m_iTokensOnFirstToMeet = value;
    }
}

// Linux XP2 RVA 0x2b218b0
void Influence::SetTokensOnTradeRouteStarted(int value) {
    if (CanGiveInfluence()) {
        if (value < 0) value = 0;
        m_iTokensOnTradeRouteStarted = value;
    }
}

// Linux XP2 RVA 0x2b218f0
void Influence::SetDuplicateTokensWhenRivalGovernment(int value) {
    if (CanGiveInfluence()) {
        if (value < 0) value = 0;
        m_iDuplicateTokensWhenRivalGovernment = value;
    }
}

// Linux XP2 RVA 0x2b21930
void Influence::SetDuplicateTokensWhenTradeRouteTo(int value) {
    if (CanGiveInfluence()) {
        if (value < 0) value = 0;
        m_iDuplicateTokensWhenTradeRouteTo = value;
    }
}

// Linux XP2 RVA 0x2b21970
void Influence::SetDuplicateTokensWhenSameReligion(int value) {
    if (CanGiveInfluence()) {
        if (value < 0) value = 0;
        m_iDuplicateTokensWhenSameReligion = value;
    }
}

// Linux XP2 RVA 0x2b22680
bool Influence::IsGivingTokensConsidered() const {
    return m_bGivingTokensConsidered;
}

// Linux XP2 RVA 0x2b24290
void Influence::AddLevyDiscountPercent(int iNewValue) {
    m_aiLevyDiscountPercent.edit().push_back(iNewValue);
}

// Linux XP2 RVA 0x2b25a60
void Influence::ChangePointsThreshold(int change) {
    SetPointsThreshold(GetPointsThreshold() + change);
}

// Linux XP2 RVA 0x2b25a90
void Influence::ChangeTokensPerThreshold(int change) {
    SetTokensPerThreshold(GetTokensPerThreshold() + change);
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2b20950
GameCore::PlayerTypes GameCore::Player::Influence::GetSuzerain() const { return m_eSuzerain.get(); }

// Linux XP2 RVA 0x29eb580
int GameCore::Player::Influence::GetSuzerainChangedCount() const { return m_iSuzerainChangedCount.get(); }

// Linux XP2 RVA 0x2b22e70
int GameCore::Player::Influence::GetLevyTurnCounter() const { return m_iLevyTurnCounter.get(); }

namespace GameCore::Player {

// Linux XP2 RVA 0x208ec60
bool Influence::HasSuzerain() const {
    return GetSuzerain() != PlayerTypes::NO_PLAYER;
}

// Linux XP2 RVA 0x29eb570
bool Influence::HasLevyActive() const {
    return GetLevyTurnCounter() >= 0;
}

// Linux XP2 RVA 0x2b22e80
int Influence::GetLevyTurnLimit() const {
    const int duration = Context::Globals::GetParameters()->LEVY_MILITARY_TURN_DURATION();
    return Rules::Economic::Get().AdjustForGameSpeed(duration);
}

// Linux XP2 RVA 0x2b22de0
bool Influence::IsSuzerainUniqueBonusDisabled() const {
    return m_iSuzerainUniqueBonusDisabledCount.get() > 0;
}

// Linux XP2 RVA 0x2b22df0
void Influence::ChangeSuzerainUniqueBonusDisabledCount(int iChange) {
    if (!iChange) return;
    m_iSuzerainUniqueBonusDisabledCount = m_iSuzerainUniqueBonusDisabledCount.get() + iChange;
    if (auto* game = Context::Globals::EditGame())
        game->GetSignals().OnPlayerSuzerainUniqueBonusDisableChanged.Dispatch(
            m_pPlayer.edit(), IsSuzerainUniqueBonusDisabled());
}

// Linux XP2 RVA 0x2b231a0
int Influence::GetCopyStrategicsCount(PlayerTypes toPlayer) const {
    return toPlayer == PlayerTypes::NO_PLAYER ? 0 : m_aiCopyStrategicsCount.get()[unsigned(toPlayer)];
}

// Linux XP2 RVA 0x2b230a0
void Influence::IncrementCopyStrategicsCount(PlayerTypes toPlayer) {
    const bool hasPlayer = m_pPlayer != nullptr;
    const unsigned index = unsigned(toPlayer);
    if (hasPlayer && index < 64 && GetPlayer().GetID() != toPlayer) {
        auto& count = m_aiCopyStrategicsCount.edit()[index];
        count = int(unsigned(count) + 1u);
    }
}

// Linux XP2 RVA 0x2b23120
void Influence::DecrementCopyStrategicsCount(PlayerTypes toPlayer) {
    const bool hasPlayer = m_pPlayer != nullptr;
    const unsigned index = unsigned(toPlayer);
    if (hasPlayer && index < 64 && GetPlayer().GetID() != toPlayer) {
        auto& count = m_aiCopyStrategicsCount.edit()[index];
        count = int(unsigned(count) - 1u);
    }
}

// Linux XP2 RVA 0x2b242b0
void Influence::RemoveLevyDiscountPercent(int iRemoveValue) {
    auto& values = m_aiLevyDiscountPercent.edit();
    for (auto it = values.begin(); it != values.end(); ++it) {
        if (*it == iRemoveValue) {
            values.erase(it);
            return;
        }
    }
}

// Linux XP2 RVA 0x2b20960
bool Influence::CanGiveInfluence() const {
    if (!(m_pPlayer != nullptr)) return false;
    if (!GetPlayer().IsAlive()) return false;
    const auto* level = Definitions::GetCivilizationLevelDefinitions().Find(unsigned(GetPlayer().GetLevel()));
    return level && level->IsCanGiveInfluence();
}

// Linux XP2 RVA 0x2b21ec0
bool Influence::CanReceiveInfluence() const {
    if (!(m_pPlayer != nullptr)) return false;
    if (!GetPlayer().IsAlive()) return false;
    const auto* level = Definitions::GetCivilizationLevelDefinitions().Find(unsigned(GetPlayer().GetLevel()));
    return level && level->IsCanReceiveInfluence();
}

// Linux XP2 RVA 0x2b210a0
bool Influence::CanReceiveInfluenceFrom(PlayerTypes fromPlayer) const {
    const bool hasPlayer = m_pPlayer != nullptr;
    if (unsigned(fromPlayer) >= 64 || !hasPlayer) return false;
    if (!GetPlayer().IsAlive() || !CanReceiveInfluence()) return false;
    return !m_disallowTokensFrom.get()[unsigned(fromPlayer)];
}

// Linux XP2 RVA 0x2b22690
void Influence::BlockInfluenceFrom(PlayerTypes fromPlayer) {
    if (m_pPlayer != nullptr && unsigned(fromPlayer) < 64) {
        SetTokensReceived(fromPlayer, 0);
        m_disallowTokensFrom.edit()[unsigned(fromPlayer)] = true;
    }
}

// Linux XP2 RVA 0x2b22a20
void Influence::UnblockInfluenceFrom(PlayerTypes fromPlayer) {
    if (m_pPlayer != nullptr && unsigned(fromPlayer) < 64)
        m_disallowTokensFrom.edit()[unsigned(fromPlayer)] = false;
}

// Linux XP2 RVA 0x2b20f90
bool Influence::CanGiveTokensToAnyPlayer() const {
    if (!CanGiveInfluence()) return false;
    for (auto id : Manager::GetInstance().GetAliveIDs())
        if (CanGiveTokensToPlayer(id)) return true;
    return false;
}

// Linux XP2 RVA 0x2b21000
bool Influence::CanGiveTokensToPlayer(PlayerTypes toPlayer) const {
    if (!GetPlayer().IsAlive() || !Manager::GetInstance().IsAlive(toPlayer)) return false;
    if (!CanGiveInfluence()) return false;
    if (!Context::Globals::GetPlayer(toPlayer).GetInfluence().CanReceiveInfluenceFrom(GetPlayer().GetID()))
        return false;
    if (!GetPlayer().GetDiplomacy().HasMet(toPlayer)) return false;
    return true;
}

// Linux XP2 RVA 0x2b21140
bool Influence::GiveTokenToPlayer(PlayerTypes toPlayer) {
    if (GetTokensToGive() <= 0 || !GiveFreeTokenToPlayer(toPlayer)) return false;
    ChangeTokensToGive(-1);
    return true;
}

// Linux XP2 RVA 0x2b21660
int Influence::CountTributaries() const {
    int count = 0;
    for (const auto* player : Context::Globals::GetPlayerManager().GetAlive())
        if (player && player->GetInfluence().GetSuzerain() == GetPlayer().GetID()) ++count;
    return count;
}

// Linux XP2 RVA 0x2b215d0
int Influence::CountTokensGivenToAnyPlayer() const {
    int count = 0;
    for (const auto* player : Context::Globals::GetPlayerManager().GetAlive())
        if (player) count += player->GetInfluence().GetTokensReceived(GetPlayer().GetID());
    return count;
}

// Linux XP2 RVA 0x2b21450
int Influence::GetTokensReceived(PlayerTypes fromPlayer) const {
    if (unsigned(fromPlayer) >= 64) return 0;
    return m_aiTokensReceived.get()[unsigned(fromPlayer)] + GetVirtualTokensReceived(fromPlayer);
}

// Linux XP2 RVA 0x2b21490
int Influence::GetVirtualTokensReceived(PlayerTypes fromPlayer) const {
    const unsigned index = unsigned(fromPlayer);
    if (index >= 64) return 0;
    const int tokens = m_aiVirtualTokensReceived.get()[index];
    const int modifier = m_aiTokensReceivedModifier.get()[index];
    int bonus = 0;
    if (modifier > 0) {
        const unsigned total = unsigned(tokens) + unsigned(m_aiTokensReceived.get()[index]);
        bonus = int(total * unsigned(modifier)) / 100;
    }
    return int(unsigned(tokens) + unsigned(bonus));
}

// Linux XP2 RVA 0x2b24e60
int Influence::GetMaxTokensReceived(PlayerTypes fromPlayer) const {
    const unsigned index = unsigned(fromPlayer);
    if (index >= 64) return 0;
    const int tokens = m_aiMaxTokensReceived.get()[index];
    const int modifier = m_aiTokensReceivedModifier.get()[index];
    return modifier > 0 ? tokens + int(unsigned(tokens) * unsigned(modifier)) / 100 : tokens;
}

// Linux XP2 RVA 0x2b21510
void Influence::ChangeTokensReceived(PlayerTypes fromPlayer, int iDelta) {
    if (fromPlayer != PlayerTypes::NO_PLAYER)
        SetTokensReceived(fromPlayer, m_aiTokensReceived.get()[unsigned(fromPlayer)] + iDelta);
}

// Linux XP2 RVA 0x2b22aa0
void Influence::ChangeVirtualTokensReceived(PlayerTypes fromPlayer, int iDelta) {
    if (fromPlayer != PlayerTypes::NO_PLAYER)
        SetVirtualTokensReceived(fromPlayer, m_aiVirtualTokensReceived.get()[unsigned(fromPlayer)] + iDelta);
}

// Linux XP2 RVA 0x2b22ce0
int Influence::GetTotalTokensReceived() const {
    int total = 0;
    for (auto id : Context::Globals::GetPlayerManager().GetAliveIDs()) total += GetTokensReceived(id);
    return total;
}

// Linux XP2 RVA 0x2b22d50
int Influence::GetEnemyNonVirtualTokensReceived(PlayerTypes ePlayer) const {
    int total = 0;
    for (auto id : Context::Globals::GetPlayerManager().GetAliveIDs())
        if (id != ePlayer) total += GetTokensReceived(id) - GetVirtualTokensReceived(id);
    return total;
}

// Linux XP2 RVA 0x2b22c70
int Influence::GetMostTokensReceived() const {
    int best = 0;
    for (auto id : Context::Globals::GetPlayerManager().GetAliveIDs()) {
        const int count = GetTokensReceived(id);
        if (count > best) best = count;
    }
    return best;
}

// Linux XP2 RVA 0x2b21a40
FixedPoint Influence::GetYieldPerGivenToken(YieldTypes yield) const {
    const auto& values = m_axYieldPerGivenToken.get();
    return unsigned(yield) < values.size() ? values[unsigned(yield)] : FixedPoint(0);
}

// Linux XP2 RVA 0x2b21a90
void Influence::SetYieldPerGivenToken(YieldTypes yield, FixedPoint value) {
    if (unsigned(yield) < m_axYieldPerGivenToken.get().size())
        m_axYieldPerGivenToken.edit()[unsigned(yield)] = value;
}

// Linux XP2 RVA 0x2422030
void Influence::ChangeYieldPerGivenToken(YieldTypes yield, FixedPoint change) {
    SetYieldPerGivenToken(yield, GetYieldPerGivenToken(yield) + change);
}

// Linux XP2 RVA 0x2b219b0
FixedPoint Influence::GetYieldFromGivenTokens(YieldTypes yield) const {
    FixedPoint result(0);
    const auto rate = GetYieldPerGivenToken(yield);
    if (rate > FixedPoint(0)) {
        const int count = CountTokensGivenToAnyPlayer();
        if (count > 0) result += rate * FixedPoint(count);
    }
    return result;
}

// Linux XP2 RVA 0x2b21b70
FixedPoint Influence::GetYieldPerTributary(YieldTypes yield) const {
    const auto& values = m_axYieldPerTributary.get();
    return unsigned(yield) < values.size() ? values[unsigned(yield)] : FixedPoint(0);
}

// Linux XP2 RVA 0x2b21bc0
void Influence::SetYieldPerTributary(YieldTypes yield, FixedPoint value) {
    if (unsigned(yield) < m_axYieldPerTributary.get().size())
        m_axYieldPerTributary.edit()[unsigned(yield)] = value;
}

// Linux XP2 RVA 0x2421fc0
void Influence::ChangeYieldPerTributary(YieldTypes yield, FixedPoint change) {
    SetYieldPerTributary(yield, GetYieldPerTributary(yield) + change);
}

// Linux XP2 RVA 0x2b21ae0
FixedPoint Influence::GetYieldFromTributaries(YieldTypes yield) const {
    FixedPoint result(0);
    const auto rate = GetYieldPerTributary(yield);
    if (rate > FixedPoint(0)) {
        const int count = CountTributaries();
        if (count > 0) result += rate * FixedPoint(count);
    }
    return result;
}

// Linux XP2 RVA 0x2b21ca0
FixedPoint Influence::GetYieldModifierPerTributary(YieldTypes yield) const {
    const auto& values = m_axYieldModifierPerTributary.get();
    return unsigned(yield) < values.size() ? values[unsigned(yield)] : FixedPoint(0);
}

// Linux XP2 RVA 0x2b21cf0
void Influence::SetYieldModifierPerTributary(YieldTypes yield, FixedPoint value) {
    if (unsigned(yield) < m_axYieldModifierPerTributary.get().size())
        m_axYieldModifierPerTributary.edit()[unsigned(yield)] = value;
}

// Linux XP2 RVA 0x2422110
void Influence::ChangeYieldModifierPerTributary(YieldTypes yield, FixedPoint change) {
    SetYieldModifierPerTributary(yield, GetYieldModifierPerTributary(yield) + change);
}

// Linux XP2 RVA 0x2b21c10
FixedPoint Influence::GetYieldModifierFromTributaries(YieldTypes yield) const {
    FixedPoint result(0);
    const auto rate = GetYieldModifierPerTributary(yield);
    if (rate > FixedPoint(0)) {
        const int count = CountTributaries();
        if (count > 0) result += rate * FixedPoint(count);
    }
    return result;
}

// Linux XP2 RVA 0x2421460
void Influence::ChangeBasePointsPerTurn(FixedPoint change) {
    SetBasePointsPerTurn(m_xBasePointsPerTurn.get() + change);
}

// Linux XP2 RVA 0x2b25800
void Influence::ChangePointsEarned(FixedPoint change) {
    SetPointsEarned(GetPointsEarned() + change);
}

// Linux XP2 RVA 0x2b216f0
void Influence::SetBasePointsPerTurn(FixedPoint value) {
    if (!(value >= FixedPoint(0))) value = 0;
    m_xBasePointsPerTurn = value;
    Reporting::Event::Send(Reporting::Event::Type(0xd35e571du), int(GetPlayer().GetID()));
}

// Linux XP2 RVA 0x2b24310
void Influence::SetPointsEarned(FixedPoint value) {
    if (!CanGiveInfluence()) return;
    if (!(value >= FixedPoint(0))) value = 0;
    m_xPointsEarned = value;
    Reporting::Event::Send(Reporting::Event::Type(0xd35e571du), int(GetPlayer().GetID()));
}

// Linux XP2 RVA 0x2b243a0
void Influence::SetPointsThreshold(int value) {
    if (value < 0) value = 0;
    m_iPointsThreshold = value;
    Reporting::Event::Send(Reporting::Event::Type(0xd35e571du), int(GetPlayer().GetID()));
}

// Linux XP2 RVA 0x2b24400
void Influence::SetTokensPerThreshold(int value) {
    if (value < 0) value = 0;
    m_iTokensPerThreshold = value;
    Reporting::Event::Send(Reporting::Event::Type(0xd35e571du), int(GetPlayer().GetID()));
}

// Linux XP2 RVA 0x2b21770
void Influence::SetTokensToGive(int value) {
    if (value < 0) value = 0;
    const int old = m_iTokensToGive.get();
    m_iTokensToGive = value;
    const Reporting::Event::Type event(0xd35e571du);
    Reporting::Event::Send(event, int(GetPlayer().GetID()));
    CheckSendTokenNotification();
    if (value > old) SetGivingTokensConsidered(false);
}

// Linux XP2 RVA 0x2b217f0
void Influence::SetGivingTokensConsidered(bool considered) {
    if (m_bGivingTokensConsidered == considered) return;
    m_bGivingTokensConsidered = considered;
    CheckSendTokenNotification();
    Processor::UpdateEndTurnBlockingState(EditPlayer());
}

// Linux XP2 RVA 0x2b20be0
void Influence::CheckSendTokenNotification() {
    const auto id = GetPlayer().GetID();
    Reporting::Notification::Send(id, Reporting::Notification::Type(0x579b28d1u));
}

// Linux XP2 RVA 0x2b20ae0
void Influence::CheckForTokensEarned() {
    if (!CanGiveInfluence() || GetPointsThreshold() <= 0) return;
    if (GetPointsEarned() >= FixedPoint(GetPointsThreshold())) {
        const int count = (GetPointsEarned() / FixedPoint(GetPointsThreshold())).Floor();
        ChangeTokensToGive(count * GetTokensPerThreshold());
        ChangePointsEarned(FixedPoint(-count * GetPointsThreshold()));
    }
}

// Linux XP2 RVA 0x2b20a00
FixedPoint Influence::GetPointsPerTurn() const {
    FixedPoint points(0);
    if (GetPlayer().GetCities().GetCount() && !m_bNotEarningPoints.get()) {
        points = m_xBasePointsPerTurn.get();
        points += GetPlayer().GetDiplomacy().GetEnvoyPointsBonusFromAlliances();
        const int bonus = Bonuses::Get(GetPlayer()).GetTotalBonus(GovernmentBonusTypes::GOVERNMENTBONUS_ENVOYS);
        const FixedPoint multiplier(float(bonus) * 0.01f);
        const FixedPoint bonusPoints = points * multiplier;
        points += bonusPoints;
    }
    return points;
}

// Linux XP2 RVA 0x2b23fb0
void Influence::ClearAllTokensReceived() {
    for (auto id : Context::Globals::GetPlayerManager().GetWasEverAliveIDs())
        if (id != GetPlayer().GetID()) SetTokensReceived(id, 0);
}

// Linux XP2 RVA 0x2b234a0
void Influence::OnGovernmentEnacted(Instance * player, GovernmentTypes newGovernment) {
    if (!player || player->GetID() != GetPlayer().GetID()) return;
    if (int(newGovernment) != -1) {
        const auto* government = Definitions::GetGovernmentDefinitions().At(unsigned(newGovernment));
        if (!government) return;
        ChangeBasePointsPerTurn(FixedPoint(government->GetInfluencePointsPerTurn()));
        ChangePointsThreshold(Rules::Economic::Get().AdjustForGameSpeed(government->GetInfluencePointsThreshold()));
        ChangeTokensPerThreshold(government->GetInfluenceTokensPerThreshold());
    }
    CheckForTokensEarned();
    CheckSendTokenNotification();
}

// Linux XP2 RVA 0x2b23570
void Influence::OnGovernmentRetracted(Instance * player, GovernmentTypes oldGovernment) {
    if (!player || player->GetID() != GetPlayer().GetID()) return;
    if (int(oldGovernment) != -1) {
        const auto* government = Definitions::GetGovernmentDefinitions().At(unsigned(oldGovernment));
        if (!government) return;
        ChangeBasePointsPerTurn(FixedPoint(-government->GetInfluencePointsPerTurn()));
        ChangePointsThreshold(-Rules::Economic::Get().AdjustForGameSpeed(government->GetInfluencePointsThreshold()));
        ChangeTokensPerThreshold(-government->GetInfluenceTokensPerThreshold());
    }
    CheckForTokensEarned();
    CheckSendTokenNotification();
}

// Linux XP2 RVA 0x2b22ea0
void Influence::IncrementOpenBordersCount(PlayerTypes other) {
    const auto index = static_cast<unsigned>(other);
    if (!(m_pPlayer != nullptr) || index >= 64) return;
    auto& count = m_aiOpenBordersCount.edit()[index];
    count = static_cast<int>(static_cast<unsigned>(count) + 1u);
    if (!CanReceiveInfluence()) return;
    auto& player = Context::Globals::EditPlayer(other);
    if (m_aiOpenBordersCount.get()[index] > 0 &&
        !player.GetDiplomacy().HasOpenBordersFrom(GetPlayer().GetID()))
        player.EditDiplomacy().SetHasOpenBordersFrom(GetPlayer().GetID(), true);
}

// Linux XP2 RVA 0x2b22fa0
void Influence::DecrementOpenBordersCount(PlayerTypes other) {
    const auto index = static_cast<unsigned>(other);
    if (!(m_pPlayer != nullptr) || index >= 64) return;
    auto& count = m_aiOpenBordersCount.edit()[index];
    count = static_cast<int>(static_cast<unsigned>(count) - 1u);
    if (!CanReceiveInfluence()) return;
    auto& player = Context::Globals::EditPlayer(other);
    if (m_aiOpenBordersCount.get()[index] <= 0 &&
        player.GetDiplomacy().HasOpenBordersFrom(GetPlayer().GetID()))
        player.EditDiplomacy().SetHasOpenBordersFrom(GetPlayer().GetID(), false);
}

} // namespace GameCore::Player
