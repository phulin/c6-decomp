#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Player/PromiseData.hpp"
#include "FixedPointT.inl"
#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Influence.inl"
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


namespace GameCore { extern YieldTypes YIELD_GOLD; }

namespace GameCore::Player {

// Linux XP2 RVA 0x2b1f5f0
Influence::Influence()
    : m_syncArchive(*this, "PlayerInfluence", AutoVariable::GetSyncManager()),
      m_isInitialized("m_isInitialized", m_syncArchive, false, false),
      m_xPointsEarned("m_xPointsEarned", m_syncArchive),
      m_xBasePointsPerTurn("m_xBasePointsPerTurn", m_syncArchive),
      m_bNotEarningPoints("m_bNotEarningPoints", m_syncArchive, false, false),
      m_iPointsThreshold("m_iPointsThreshold", m_syncArchive),
      m_iTokensPerThreshold("m_iTokensPerThreshold", m_syncArchive),
      m_iTokensToGive("m_iTokensToGive", m_syncArchive),
      m_iDuplicateFirstTokens("m_iDuplicateFirstTokens", m_syncArchive),
      m_iTokensOnFirstToMeet("m_iTokensOnFirstToMeet", m_syncArchive),
      m_iTokensOnTradeRouteStarted("m_iTokensOnTradeRouteStarted", m_syncArchive),
      m_iDuplicateTokensWhenRivalGovernment("m_iDuplicateTokensWhenRivalGovernment", m_syncArchive),
      m_iDuplicateTokensWhenTradeRouteTo("m_iDuplicateTokensWhenTradeRouteTo", m_syncArchive),
      m_iDuplicateTokensWhenSameReligion("m_iDuplicateTokensWhenSameReligion", m_syncArchive),
      m_aiTokensReceived("m_aiTokensReceived", m_syncArchive),
      m_aiVirtualTokensReceived("m_aiVirtualTokensReceived", m_syncArchive),
      m_aiTokensReceivedModifier("m_aiTokensReceivedModifier", m_syncArchive),
      m_aiMaxTokensReceived("m_aiMaxTokensReceived", m_syncArchive),
      m_aiOpenBordersCount("m_aiOpenBordersCount", m_syncArchive),
      m_aiLevyDiscountPercent("m_aiLevyDiscountPercent", m_syncArchive),
      m_aiCopyLuxuriesCount("m_aiCopyLuxuriesCount", m_syncArchive),
      m_aiCopyStrategicsCount("m_aiCopyStrategicsCount", m_syncArchive),
      m_disallowTokensFrom("m_disallowTokensFrom", m_syncArchive),
      m_axYieldPerGivenToken("m_axYieldPerGivenToken", m_syncArchive),
      m_axYieldPerTributary("m_axYieldPerTributary", m_syncArchive),
      m_axYieldModifierPerTributary("m_axYieldModifierPerTributary", m_syncArchive),
      m_eSuzerain("m_eSuzerain", m_syncArchive, PlayerTypes::NO_PLAYER, false),
      m_iSuzerainChangedCount("m_iSuzerainChangedCount", m_syncArchive, 0, false),
      m_iSuzerainUniqueBonusDisabledCount("m_iSuzerainUniqueBonusDisabledCount", m_syncArchive, 0, false),
      m_iLevyTurnCounter("m_iLevyTurnCounter", m_syncArchive, -1, false),
      m_iSuzerainVisibilityCounter("m_iSuzerainVisibilityCounter", m_syncArchive, 0, false),
      m_iLevyDiscountPercent("m_iLevyDiscountPercent", m_syncArchive, 0, false),
      m_pPlayer(nullptr),
      m_bGivingTokensConsidered(true) {}

// Linux XP2 RVA 0x2b1f540
void Influence::Initialize(GameCore::Player::Instance * pPlayer) {
    if (m_isInitialized.get()) return;
    {
        GameCore::ParentPtr<GameCore::Player::Instance> player(pPlayer);
        m_pPlayer = player;
    }
    m_syncArchive.SetID(GameCore::Player::ComponentID(
        GetPlayer().GetID(), 0, GameCore::Player::ComponentID::PLAYER_INFLUENCE).GetBits());
    InitializeLogging();
    Reset();
    m_isInitialized = true;
}

// Linux XP2 RVA 0x2b20220
void Influence::InitializeLogging() const {
    ::String::Basic sLogHeader("Turn, Event, Origin Civ, Destination Civ, Total Tokens Given");
    Context::Globals::GetLogging()->SetLogFileName(
        GAME_INFLUENCE_LOGGING, L"Game_Influence.csv", 0, sLogHeader.c_str());
    Context::Globals::GetLogging()->SetTypeEnabled(GAME_INFLUENCE_LOGGING, true);
}

// Linux XP2 RVA 0x2b202b0
void Influence::Reset() {
    m_xPointsEarned = FixedPoint(0);
    m_xBasePointsPerTurn = FixedPoint(0);
    m_bNotEarningPoints = false;
    m_iPointsThreshold = 0;
    m_iTokensPerThreshold = 0;
    m_iTokensToGive = 0;
    m_iDuplicateFirstTokens = 0;
    m_iTokensOnFirstToMeet = 0;
    m_iTokensOnTradeRouteStarted = 0;
    m_iDuplicateTokensWhenRivalGovernment = 0;
    m_iDuplicateTokensWhenTradeRouteTo = 0;
    m_iDuplicateTokensWhenSameReligion = 0;

    m_aiTokensReceived.edit().clear();
    m_aiTokensReceived.edit().resize(64, 0);
    m_aiVirtualTokensReceived.edit().clear();
    m_aiVirtualTokensReceived.edit().resize(64, 0);
    m_aiMaxTokensReceived.edit().clear();
    m_aiMaxTokensReceived.edit().resize(64, 0);
    m_aiTokensReceivedModifier.edit().clear();
    m_aiTokensReceivedModifier.edit().resize(64, 0);
    m_aiOpenBordersCount.edit().clear();
    m_aiOpenBordersCount.edit().resize(64, 0);
    m_aiLevyDiscountPercent.edit().clear();
    m_aiCopyLuxuriesCount.edit().clear();
    m_aiCopyLuxuriesCount.edit().resize(64, 0);
    m_aiCopyStrategicsCount.edit().clear();
    m_aiCopyStrategicsCount.edit().resize(64, 0);
    m_disallowTokensFrom.edit().clear();
    m_disallowTokensFrom.edit().resize(64, false);

    m_axYieldPerGivenToken.edit().clear();
    m_axYieldPerTributary.edit().clear();
    m_axYieldModifierPerTributary.edit().clear();
    const unsigned yieldCount = Definitions::GetYieldDefinitions().GetCount();
    m_axYieldPerGivenToken.edit().resize(yieldCount, FixedPoint(0));
    m_axYieldPerTributary.edit().resize(yieldCount, FixedPoint(0));
    m_axYieldModifierPerTributary.edit().resize(yieldCount, FixedPoint(0));

    m_eSuzerain = PlayerTypes::NO_PLAYER;
    m_iSuzerainChangedCount = 0;
    m_iSuzerainUniqueBonusDisabledCount = 0;
    m_iLevyTurnCounter = -1;
    m_iSuzerainVisibilityCounter = 0;
    m_iLevyDiscountPercent = 0;
}

// Linux XP2 RVA 0x2b206f0
void Influence::Uninitialize() {
    if (!m_isInitialized.get()) return;
    m_aiTokensReceived.edit().clear();
    m_aiVirtualTokensReceived.edit().clear();
    m_aiTokensReceivedModifier.edit().clear();
    m_aiMaxTokensReceived.edit().clear();
    m_disallowTokensFrom.edit().clear();
    m_syncArchive.SetID(static_cast<unsigned long long>(0xffffffffu));
    m_isInitialized = false;
}

} // namespace GameCore::Player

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
    if (GetPlayer().IsAlive() && Manager::GetInstance().IsAlive(toPlayer)) {
        if (CanGiveInfluence()) {
            const auto& recipient = Context::Globals::GetPlayer(toPlayer);
            if (recipient.GetInfluence().CanReceiveInfluenceFrom(GetPlayer().GetID())) {
                if (GetPlayer().GetDiplomacy().HasMet(toPlayer)) return true;
            }
        }
    }
    return false;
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
    const bool gainedTokens = value > m_iTokensToGive.get();
    m_iTokensToGive = value;
    Reporting::Event::Send(Reporting::Event::Type(0xd35e571du), int(GetPlayer().GetID()));
    CheckSendTokenNotification();
    if (gainedTokens) SetGivingTokensConsidered(false);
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

namespace GameCore::Player {

// Linux XP2 RVA 0x2b207a0
void Influence::DoTurn() {
    if (m_iSuzerainVisibilityCounter.get() > 0 && HasSuzerain()) {
        const PlayerTypes suzerain = GetSuzerain();
        const auto * capital = GetPlayer().GetCities().GetCapitalCity();
        if (capital && capital->IsOriginalCapital() &&
            capital->GetOriginalOwner() == GetPlayer().GetID() && capital->GetLocation().IsValid()) {
            auto * map = Context::Globals::GetMap();
            const auto * plot = map->GetPlot(capital->GetLocation().IsValid());
            if (plot) {
                Context::Globals::EditPlayerVisibility().ChangeRadiusVisibilityCount(
                    suzerain, plot->GetIndex(), 3, -m_iSuzerainVisibilityCounter.get());
                m_iSuzerainVisibilityCounter = 0;
                Map::Player::Visibility::Manager::GetInstance().AddOutgoingVisibility(
                    GetPlayer().GetID(), suzerain);
            }
        }
    }
    if (CanGiveInfluence()) {
        ChangePointsEarned(GetPointsPerTurn());
        CheckForTokensEarned();
        CheckSendTokenNotification();
        ManageIndividualLevies();
    }
    if (HasLevyActive()) IncrementLevyTurnCounter();
}

} // namespace GameCore::Player

#include "GameCore/PlotCoordOperations.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b20c20
void Influence::ManageIndividualLevies() {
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
    Reporting::Event::Send(Reporting::Event::Type(0xf2f69b23u), int(GetPlayer().GetID()));
}

// Linux XP2 RVA 0x2b20ec0
void Influence::IncrementLevyTurnCounter() {
    if (!CanReceiveInfluence()) return;
    ++m_iLevyTurnCounter;
    if (m_iLevyTurnCounter.get() >= GetLevyTurnLimit()) {
        const PlayerTypes suzerain = GetSuzerain();
        if (suzerain == PlayerTypes::NO_PLAYER) return;
        Context::Globals::EditPlayer(suzerain).EditInfluence().ReturnLeviedMilitary(GetPlayer().GetID());
    }
    Reporting::Event::Send(Reporting::Event::Type(0xf2f69b23u), int(GetPlayer().GetID()));
}

// Linux XP2 RVA 0x2b22610
void Influence::ResetLevyTurnCounter() {
    if (GetPlayer().IsAlive() && !CanReceiveInfluence()) return;
    m_iLevyTurnCounter = -1;
    Reporting::Event::Send(Reporting::Event::Type(0xf2f69b23u), int(GetPlayer().GetID()));
}

// Linux XP2 RVA 0x2b21d40
bool Influence::CanLevyMilitary(PlayerTypes subjectPlayer) const {
    const GameCore::Player::Instance & kSubjectPlayer = Context::Globals::GetPlayer(subjectPlayer);
    bool bHasUnitsToLevy = false;
    for (const auto & kUnit : kSubjectPlayer.GetUnits().GetList()) {
        if (kUnit.CanBeLevied(subjectPlayer)) {
            bHasUnitsToLevy = true;
            break;
        }
    }
    if (bHasUnitsToLevy) {
        if (kSubjectPlayer.GetInfluence().CanReceiveInfluence() &&
            !kSubjectPlayer.GetInfluence().HasLevyActive() &&
            kSubjectPlayer.GetInfluence().GetSuzerain() == GetPlayer().GetID()) {
            if (GetPlayer().IsAtWarWith(subjectPlayer)) return false;
            if (GetPlayer().GetTreasury().GetGoldBalance() > FixedPoint(GetLevyMilitaryCost(subjectPlayer)))
                return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2b21f60
int Influence::GetLevyMilitaryCost(PlayerTypes subjectPlayer) const {
    FixedPoint cost(0);
    GameCore::Player::Instance & kSubjectPlayer = Context::Globals::GetPlayer(subjectPlayer);
    for (const auto & kUnit : kSubjectPlayer.GetUnits().GetList()) {
        if (!kUnit.CanBeLevied(subjectPlayer)) continue;
        int productionCost = GetPlayer().GetUnits().GetCost(kUnit.GetType());
        cost += FixedPoint(Rules::Economic::Get().CalculatePurchaseCostFromProductionCost(
            productionCost, YIELD_GOLD));
    }
    FixedPoint percentOfPurchaseCost(Context::Globals::GetParameters()->LEVY_MILITARY_PERCENT_OF_UNIT_PURCHASE_COST());
    percentOfPurchaseCost = GetLevyDiscountPercent(percentOfPurchaseCost);
    cost = (cost * percentOfPurchaseCost) / FixedPoint(100);
    return cost.AsInt();
}

// Linux XP2 RVA 0x2b22120
FixedPoint Influence::GetLevyDiscountPercent(FixedPoint iOldValue) const {
    FixedPoint result(iOldValue);
    for (int discount : m_aiLevyDiscountPercent.get()) {
        FixedPoint xModifier = FixedPoint(100 - discount) / FixedPoint(100);
        result = xModifier * result;
    }
    return result;
}

// Linux XP2 RVA 0x2b221d0
void Influence::LevyMilitary(PlayerTypes subjectPlayer) {
    if (!CanLevyMilitary(subjectPlayer)) return;
    int levyCost = GetLevyMilitaryCost(subjectPlayer);
    EditPlayer().EditTreasury().ChangeGoldBalance(FixedPoint(-levyCost));

    GameCore::Player::Instance & kSubjectPlayer = Context::Globals::EditPlayer(subjectPlayer);
    eastl::vector<GameCore::Player::UnitID, eastl::allocator> unitsToLevy;
    for (const auto & kUnit : kSubjectPlayer.GetUnits().GetList())
        if (kUnit.CanBeLevied(subjectPlayer)) unitsToLevy.push_back(kUnit.GetComponentID());
    for (GameCore::Player::UnitID id : unitsToLevy)
        if (auto * unit = Unit::CManager::EditUnit(id))
            Unit::Manager::Edit().ChangeOwner(unit, GetPlayer().GetID(), true, true, nullptr);

    kSubjectPlayer.EditInfluence().IncrementLevyTurnCounter();
    EditPlayer().EditStats().ChangeGoldSpentLevying(levyCost);
    GameCore::Game::Instance * game = Context::Globals::GetGame();
    GameCore::Game::Signals & gameSignals = game->GetSignals();
    gameSignals.OnPlayerLevyMilitary.Dispatch(GetPlayer().GetID(), subjectPlayer);
}

// Linux XP2 RVA 0x2b22430
void Influence::ReturnLeviedMilitary(PlayerTypes subjectPlayer) {
    GameCore::Player::Instance & kSubjectPlayer = Context::Globals::EditPlayer(subjectPlayer);
    eastl::vector<GameCore::Player::UnitID, eastl::allocator> unitsToReturn;
    for (const auto & unit : GetPlayer().GetUnits().GetList())
        if (unit.IsLevied() && !unit.IsDelayedDeath() && unit.GetOriginalOwner() == subjectPlayer)
            unitsToReturn.push_back(unit.GetComponentID());
    for (GameCore::Player::UnitID id : unitsToReturn) {
        if (auto * unit = Unit::CManager::EditUnit(id)) {
            if (kSubjectPlayer.IsAlive())
                Unit::Manager::Edit().ChangeOwner(unit, subjectPlayer, false, true, nullptr);
            else
                Unit::Manager::Edit().Kill(unit, true, PlayerTypes::NO_PLAYER);
        }
    }
    kSubjectPlayer.EditInfluence().ResetLevyTurnCounter();
}

// Linux XP2 RVA 0x2b22710
void Influence::SetTokensReceived(PlayerTypes fromPlayer, int value) {
    if (unsigned(fromPlayer) >= 64) return;
    const int oldValue = m_aiTokensReceived.get().at(unsigned(fromPlayer));
    const int delta = value - oldValue;
    const int modifier = m_aiTokensReceivedModifier.get().at(unsigned(fromPlayer));
    const int adjustedDelta = (modifier / 100 + 1) * delta;
    if (adjustedDelta != 0) {
        const PlayerTypes oldSuzerain = GetSuzerain();
        const bool levyActive = HasLevyActive();
        m_aiTokensReceived.edit()[unsigned(fromPlayer)] = value;
        UpdateSuzerain();

        auto & sender = Context::Globals::GetPlayer(fromPlayer);
        const auto createdReligion = sender.GetReligion().GetReligionTypeCreated();
        if (createdReligion != ReligionTypes::NO_RELIGION) {
            const auto* religion = sender.GetReligion().GetReligionCreated();
            if (religion && GetPlayer().GetCities().GetCapitalCity()) {
                auto& cityReligion = EditPlayer().EditCities().EditCapitalCity()->EditReligion();
                const FixedPoint pressure(religion->GetAwardsEnvoyReligiousPressure());
                if (pressure > FixedPoint(0)) {
                    cityReligion.AddReligiousPressure(City::ReligiousFollowerChangeReason(8),
                        createdReligion, pressure, fromPlayer);
                }
            }
        }
        if (adjustedDelta > 0 && GetPlayer().IsMinor() && GetPlayer().GetMinorCivBonus() != MinorCivBonusTypes::NO_MINOR_CIV_BONUS) {
            auto & congress = Congress::Edit(fromPlayer);
            congress.ChangeDiplomaticFavor(
                adjustedDelta * congress.GetSendInfluenceTokenFavorByBonusType(GetPlayer().GetMinorCivBonus()),
                FavorChangeReason::RESOLUTION);
        }
        Context::Globals::GetGame()->GetSignals().OnPlayerGaveInfluenceToken.Dispatch(
            &Context::Globals::GetPlayer(fromPlayer), m_pPlayer.edit(), adjustedDelta, oldSuzerain, levyActive);
        Manager::GetInstance().EditPlayer(fromPlayer).GetSignals().OnInfluenceGivenTo.Dispatch(
            m_pPlayer->GetID(), adjustedDelta);
        EditPlayer().GetSignals().OnInfluenceReceivedFrom.Dispatch(fromPlayer, adjustedDelta);
        Reporting::Event::Send(Reporting::Event::Type(0x65c1d0a2u), int(GetPlayer().GetID()));
    }

    if (m_aiMaxTokensReceived.get().at(unsigned(fromPlayer)) < value)
        m_aiMaxTokensReceived.edit()[unsigned(fromPlayer)] = value;
}

// Linux XP2 RVA 0x2b22ae0
void Influence::SetVirtualTokensReceived(PlayerTypes fromPlayer, int value) {
    if (unsigned(fromPlayer) >= 64) return;
    const int oldValue = m_aiVirtualTokensReceived.get().at(unsigned(fromPlayer));
    const int delta = value - oldValue;
    const int modifier = m_aiTokensReceivedModifier.get().at(unsigned(fromPlayer));
    const int adjustedDelta = (modifier / 100 + 1) * delta;
    if (adjustedDelta == 0) return;

    const PlayerTypes oldSuzerain = GetSuzerain();
    const bool levyActive = HasLevyActive();
    m_aiVirtualTokensReceived.edit()[unsigned(fromPlayer)] = value;
    UpdateSuzerain();
    Context::Globals::GetGame()->GetSignals().OnPlayerGaveInfluenceToken.Dispatch(
        &Context::Globals::GetPlayer(fromPlayer), m_pPlayer.edit(), adjustedDelta, oldSuzerain, levyActive);
    Manager::GetInstance().EditPlayer(fromPlayer).GetSignals().OnInfluenceGivenTo.Dispatch(
        m_pPlayer->GetID(), adjustedDelta);
    EditPlayer().GetSignals().OnInfluenceReceivedFrom.Dispatch(fromPlayer, adjustedDelta);
    Reporting::Event::Send(Reporting::Event::Type(0x65c1d0a2u), int(GetPlayer().GetID()));
}

// Linux XP2 RVA 0x2b231c0
void Influence::IncrementCopyLuxuriesCount(PlayerTypes toPlayer) {
    if (!(m_pPlayer != nullptr)) return;
    if (unsigned(toPlayer) >= 64) return;
    if (GetPlayer().GetID() == toPlayer) return;
    const unsigned index = unsigned(toPlayer);
    const bool before = m_aiCopyLuxuriesCount.get()[index] > 0;
    auto& count = m_aiCopyLuxuriesCount.edit()[index];
    count = int(unsigned(count) + 1u);
    const bool after = m_aiCopyLuxuriesCount.get()[index] > 0;
    if (!before && after) {
        auto& recipient = Context::Globals::EditPlayer(toPlayer);
        for (auto* const resourceInfo : Definitions::GetResourceDefinitions()) {
            if (!resourceInfo) continue;
            auto resource = ResourceTypes(resourceInfo->GetCollectionIndex());
            if (!Definition::Utility::IsResourceLuxury(resource)) continue;
            const int owned = GetPlayer().GetResources().GetResourceAmount(
                resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
            if (owned > 0) recipient.EditResources().BeginImportResource(resource, owned);
        }
    }
}

// Linux XP2 RVA 0x2b23330
void Influence::DecrementCopyLuxuriesCount(PlayerTypes toPlayer) {
    if (!(m_pPlayer != nullptr)) return;
    if (unsigned(toPlayer) >= 64) return;
    if (GetPlayer().GetID() == toPlayer) return;
    const unsigned index = unsigned(toPlayer);
    const bool before = m_aiCopyLuxuriesCount.get()[index] > 0;
    auto& count = m_aiCopyLuxuriesCount.edit()[index];
    count = int(unsigned(count) - 1u);
    const bool after = m_aiCopyLuxuriesCount.get()[index] > 0;
    if (before && !after) {
        auto& recipient = Context::Globals::EditPlayer(toPlayer);
        for (auto* const resourceInfo : Definitions::GetResourceDefinitions()) {
            if (!resourceInfo) continue;
            auto resource = ResourceTypes(resourceInfo->GetCollectionIndex());
            if (!Definition::Utility::IsResourceLuxury(resource)) continue;
            const int owned = GetPlayer().GetResources().GetResourceAmount(
                resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
            if (owned > 0) recipient.EditResources().EndImportResource(resource, owned);
        }
    }
}

// Linux XP2 RVA 0x2b23d00
void Influence::OnWarDeclared(GameCore::Player::Instance * offender,
                              GameCore::Player::Instance * defender, GameCore::WarTypes) {
    if (offender->IsFreeCities()) return;
    if (defender->IsFreeCities()) return;
    if (!offender) return;
    if (!defender) return;
    if (offender->GetID() == GetPlayer().GetID()) return;
    if (defender->GetID() == GetPlayer().GetID()) return;
    const WarTypes followWar = static_cast<WarTypes>(0x5064ce64u);
    if (offender->GetID() == GetSuzerain())
        EditPlayer().EditDiplomacy().DeclareWarOn(defender->GetID(), followWar, false, false, false);
    if (defender->GetID() == GetSuzerain())
        EditPlayer().EditDiplomacy().DeclareWarOn(offender->GetID(), followWar, false, false, false);
}

// Linux XP2 RVA 0x2b23e20
void Influence::OnPeaceDeclared(GameCore::Player::Instance * offender,
                                GameCore::Player::Instance * defender) {
    if (offender->IsFreeCities()) return;
    if (defender->IsFreeCities()) return;
    if (!offender) return;
    if (!defender) return;
    if (offender->GetID() == GetPlayer().GetID()) return;
    if (defender->GetID() == GetPlayer().GetID()) return;
    if (offender->GetID() == GetSuzerain()) EditPlayer().EditDiplomacy().MakePeaceWith(defender->GetID(), false);
    if (defender->GetID() == GetSuzerain()) EditPlayer().EditDiplomacy().MakePeaceWith(offender->GetID(), false);
}

// Linux XP2 RVA 0x2b23f30
void Influence::OnPlayerDestroyed(GameCore::Player::Instance * player) {
    if (!player || !Context::Globals::GetGame() || Context::Globals::GetGame()->IsUninitializing()) return;
    if (player->GetID() == GetPlayer().GetID()) ClearAllTokensReceived();
    else SetTokensReceived(player->GetID(), 0);
}

// Linux XP2 RVA 0x2b24030
void Influence::OnCityLiberated(PlayerTypes liberator, const GameCore::City::Instance * city) {
    if (!city || city->GetOwner() != GetPlayer().GetID() || !city->IsOriginalCapital() ||
        city->GetOriginalOwner() != GetPlayer().GetID()) return;
    ClearAllTokensReceived();
    if (!Context::Globals::GetPlayer(liberator).GetInfluence().CanGiveInfluence() ||
        !GetPlayer().GetInfluence().CanReceiveInfluence() || !Context::Globals::GetGame()) return;
    const EraTypes era = Game::Eras::Get().GetCurrentEra();
    if (era == EraTypes::NO_ERA) return;
    const auto * info = Definitions::GetEra_XP1Definitions().Find(unsigned(era));
    SetTokensReceived(liberator, info->GetLiberatedEnvoys());
    EditPlayer().EditDiplomacy().MakePeaceWith(liberator, false);
}

// Linux XP2 RVA 0x2b24160
void Influence::OnTradeRouteStarted(GameCore::Player::CityID origin,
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

// Linux XP2 RVA 0x2b24ed0
void Influence::GrantPlayerSuzerainship(PlayerTypes fromPlayer) {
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

// Linux XP2 RVA 0x2b24f90
void Influence::RemoveNonSuzerainTokens() {
    const PlayerTypes suzerain = GetSuzerain();
    const auto & playerIDs = Context::Globals::GetPlayerManager().GetWasEverAliveIDs();
    auto it = playerIDs.begin();
    const auto end = playerIDs.end();
    for (; it != end; ++it) {
        const PlayerTypes playerID = *it;
        const PlayerTypes owner = GetPlayer().GetID();
        if (playerID != suzerain && playerID != owner) SetTokensReceived(playerID, 0);
    }
}

// Linux XP2 RVA 0x2b21180
bool Influence::GiveFreeTokenToPlayer(PlayerTypes toPlayer) {
    if (!CanGiveTokensToPlayer(toPlayer)) return false;
    GameCore::Player::Instance & recipient = Context::Globals::EditPlayer(toPlayer);
    const PlayerTypes oldSuzerain = recipient.GetInfluence().GetSuzerain();
    const PlayerTypes sender = GetPlayer().GetID();
    const int numTokens = recipient.GetInfluence().GetTokensReceived(GetPlayer().GetID());
    if (numTokens <= recipient.GetInfluence().GetVirtualTokensReceived(GetPlayer().GetID())) {
        const int freeTokens = GetDuplicateFirstTokens();
        recipient.EditInfluence().ChangeTokensReceived(GetPlayer().GetID(), freeTokens);
    }
    if (recipient.GetInfluence().HasSuzerain()) {
        if (recipient.GetInfluence().GetSuzerain() != GetPlayer().GetID()) {
            const PlayerTypes suzerainID = recipient.GetInfluence().GetSuzerain();
            const GameCore::Player::Instance & suzerain = Context::Globals::GetPlayer(suzerainID);
            if (GetPlayer().GetCulture().GetCurrentGovernment() !=
                suzerain.GetCulture().GetCurrentGovernment()) {
                const int freeTokens = GetDuplicateTokensWhenRivalGovernment();
                recipient.EditInfluence().ChangeTokensReceived(GetPlayer().GetID(), freeTokens);
            }
        }
    }
    if (GameCore::Trade::Manager::Get().HasAnyRoute(GetPlayer().GetID(), toPlayer)) {
        const int freeTokens = GetDuplicateTokensWhenTradeRouteTo();
        recipient.EditInfluence().ChangeTokensReceived(GetPlayer().GetID(), freeTokens);
    }
    if (GetPlayer().GetReligion().GetReligionInMajorityOfCities() ==
            recipient.GetReligion().GetReligionInMajorityOfCities() &&
        GetPlayer().GetReligion().GetReligionInMajorityOfCities() != ReligionTypes::NO_RELIGION) {
        const int freeTokens = GetDuplicateTokensWhenSameReligion();
        recipient.EditInfluence().ChangeTokensReceived(GetPlayer().GetID(), freeTokens);
    }
    const bool hadUnique = oldSuzerain == sender;
    recipient.EditInfluence().ChangeTokensReceived(GetPlayer().GetID(), 1);
    LogTokenGiven(GetPlayer().GetID(), toPlayer, hadUnique);
    return true;
}

// Linux XP2 RVA 0x2b23640
void Influence::OnPlayerResourcesChanged(GameCore::Player::Instance * player,
                                         ResourceTypes resource,
                                         ResourceOwnershipTypes ownershipType,
                                         int amountChanged) {
    if (!player || player->GetID() != GetPlayer().GetID() ||
        ownershipType != ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED || amountChanged == 0) return;

    if (HasSuzerain()) {
        auto & suzerain = Context::Globals::EditPlayer(GetSuzerain());
        const auto * consumption = Definitions::GetResource_ConsumptionDefinitions().Find(
            Definitions::GetResourceDefinitions().At(unsigned(resource))->GetTypeHash());
        if (consumption && consumption->IsAccumulate()) {
            if (amountChanged > 0) {
                suzerain.EditResources().ChangeResourceAmount(
                    resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, amountChanged);
                player->EditResources().ChangeResourceAmount(
                    resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, -amountChanged);
            }
        } else if (amountChanged > 0) {
            suzerain.EditResources().BeginImportResource(resource, amountChanged);
        } else {
            suzerain.EditResources().EndImportResource(resource, -amountChanged);
        }
    }
    if (Definition::Utility::IsResourceStrategic(resource)) {
        for (unsigned i = 0; i < m_aiCopyStrategicsCount.get().size(); ++i) {
            if (m_aiCopyStrategicsCount.get()[i] <= 0) continue;
            const auto * consumption = Definitions::GetResource_ConsumptionDefinitions().Find(
                Definitions::GetResourceDefinitions().At(unsigned(resource))->GetTypeHash());
            if (!consumption || !consumption->IsAccumulate()) continue;
            const PlayerTypes eStrategicRecipient = PlayerTypes(i);
            if (eStrategicRecipient == player->GetID()) continue;
            auto & kStrategicRecipient = Context::Globals::EditPlayer(eStrategicRecipient);
            if (amountChanged > 0) {
                kStrategicRecipient.EditResources().ChangeResourceAmount(
                    resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, amountChanged);
            }
        }
    }
    if (Definition::Utility::IsResourceLuxury(resource)) {
        for (unsigned i = 0; i < m_aiCopyLuxuriesCount.get().size(); ++i) {
            if (m_aiCopyLuxuriesCount.get()[i] <= 0) continue;
            const PlayerTypes eLuxuryRecipient = PlayerTypes(i);
            if (eLuxuryRecipient == player->GetID()) continue;
            auto & recipient = Context::Globals::EditPlayer(eLuxuryRecipient);
            if (amountChanged > 0) recipient.EditResources().BeginImportResource(resource, amountChanged);
            else if (amountChanged < 0) recipient.EditResources().EndImportResource(resource, -amountChanged);
        }
    }
}

// Linux XP2 RVA 0x2b24b50
void Influence::ChangeTokensReceivedModifier(PlayerTypes fromPlayer, int iDelta) {
    if (unsigned(fromPlayer) >= 64 || iDelta == 0) return;
    const int oldVirtualTokens = GetVirtualTokensReceived(fromPlayer);
    const PlayerTypes oldSuzerain = GetSuzerain();
    const bool levyActive = HasLevyActive();
    m_aiTokensReceivedModifier.edit()[unsigned(fromPlayer)] += iDelta;
    UpdateSuzerain();
    const int tokensChanged = GetVirtualTokensReceived(fromPlayer) - oldVirtualTokens;
    if (tokensChanged == 0) return;
    Context::Globals::GetGame()->GetSignals().OnPlayerGaveInfluenceToken.Dispatch(
        &Context::Globals::GetPlayer(fromPlayer), m_pPlayer.edit(), tokensChanged, oldSuzerain, levyActive);
    Manager::GetInstance().EditPlayer(fromPlayer).GetSignals().OnInfluenceGivenTo.Dispatch(
        m_pPlayer->GetID(), tokensChanged);
    EditPlayer().GetSignals().OnInfluenceReceivedFrom.Dispatch(fromPlayer, tokensChanged);
    Reporting::Event::Send(Reporting::Event::Type(0x65c1d0a2u), int(GetPlayer().GetID()));
}

// Linux XP2 RVA 0x2b238e0
void Influence::OnPlayersMet(GameCore::Player::Instance * firstPlayer,
                             GameCore::Player::Instance * secondPlayer) {
    if (!firstPlayer || !secondPlayer) return;
    if (firstPlayer->GetID() == GetPlayer().GetID() ||
        secondPlayer->GetID() == GetPlayer().GetID()) {
        GameCore::Player::Instance * subordinatePlayer = nullptr;
        GameCore::Player::Instance * dominantPlayer = nullptr;
        if (firstPlayer->GetInfluence().CanReceiveInfluence() &&
            secondPlayer->GetInfluence().CanGiveInfluence()) {
            subordinatePlayer = firstPlayer;
            dominantPlayer = secondPlayer;
        } else if (firstPlayer->GetInfluence().CanGiveInfluence() &&
                   secondPlayer->GetInfluence().CanReceiveInfluence()) {
            subordinatePlayer = secondPlayer;
            dominantPlayer = firstPlayer;
        }
        if (dominantPlayer && subordinatePlayer) {
            if (dominantPlayer->GetInfluence().GetTokensToGive() > 0) {
                dominantPlayer->EditInfluence().SetGivingTokensConsidered(false);
                dominantPlayer->EditInfluence().CheckSendTokenNotification();
            }
            if (const auto * capital = subordinatePlayer->GetCities().GetCapitalCity()) {
                if (const auto * plot = capital->GetPlot()) {
                    const int visibilityRadius = 1;
                    const int visibilityPlotIndex = plot->GetIndex();
                    auto & visManager = Context::Globals::EditPlayerVisibility();
                    visManager.ChangeRadiusVisibilityCount(
                        dominantPlayer->GetID(), visibilityPlotIndex, visibilityRadius, 0);
                }
            }

            bool firstDominantMet = false;
            for (auto * const player : Context::Globals::GetPlayerManager().GetWasEverAlive()) {
                if (player && player->GetID() != dominantPlayer->GetID() &&
                    player->GetInfluence().CanGiveInfluence() &&
                    player->GetDiplomacy().HasMet(subordinatePlayer->GetID())) {
                    firstDominantMet = true;
                    break;
                }
            }
            if (!firstDominantMet &&
                subordinatePlayer->GetInfluence().GetTokensReceived(dominantPlayer->GetID()) == 0) {
                int numEnvoys = Context::Globals::GetParameters()->INFLUENCE_TOKENS_FREE_FOR_FIRST_PLAYER_MEET();
                numEnvoys += GetTokensOnFirstToMeet();
                if (numEnvoys > 0) {
                    for (int i = 0; i < numEnvoys; ++i)
                        dominantPlayer->EditInfluence().GiveFreeTokenToPlayer(subordinatePlayer->GetID());
                    Localization::String message = Localization::Lookup("LOC_NOTIFICATION_CITYSTATE_MET_FIRST_MESSAGE");
                    Localization::String summary = Localization::Lookup("LOC_NOTIFICATION_CITYSTATE_MET_FIRST_SUMMARY");
                    summary << subordinatePlayer->GetCivilizationDescription();
                    summary << numEnvoys;
                    GameCore::PlotCoord location;
                    if (subordinatePlayer->GetCities().GetCapitalCity())
                        location = subordinatePlayer->GetCities().GetCapitalCity()->GetLocation();
                    Reporting::Notification::Send(dominantPlayer->GetID(),
                        Reporting::Notification::Type(0x651da64au),
                        GameCore::Player::ComponentID(subordinatePlayer->GetID(), 0, GameCore::Player::ComponentID::PLAYER),
                        location, message, summary);
                }
            }
            const PlayerTypes suzerain = subordinatePlayer->GetInfluence().GetSuzerain();
            if (suzerain != PlayerTypes::NO_PLAYER && dominantPlayer->GetDiplomacy().IsAtWarWith(suzerain))
                subordinatePlayer->EditDiplomacy().DeclareWarOn(
                    dominantPlayer->GetID(), WarTypes(0x5064ce64u), false, false, false);
        }
    }
}

// Linux XP2 RVA 0x2b24460
void Influence::UpdateSuzerain() {
    PlayerTypes oldSuzerain = m_eSuzerain.get();
    PlayerTypes newSuzerain = PlayerTypes::NO_PLAYER;
    if (GetPlayer().IsAlive()) {
        if (!CanReceiveInfluence()) return;
        int minimumTokensRequired = Context::Globals::GetParameters()->INFLUENCE_TOKENS_MINIMUM_FOR_SUZERAIN();
        int highestTokenAmount = -1;
        for (const PlayerTypes playerID : Context::Globals::GetPlayerManager().GetAliveIDs()) {
            int tokenAmount = GetTokensReceived(playerID);
            if (tokenAmount < minimumTokensRequired) continue;
            if (tokenAmount > highestTokenAmount) {
                newSuzerain = playerID;
                highestTokenAmount = tokenAmount;
            } else if (tokenAmount == highestTokenAmount) {
                newSuzerain = PlayerTypes::NO_PLAYER;
            }
        }
    }
    if (oldSuzerain == newSuzerain) return;
    if (oldSuzerain != PlayerTypes::NO_PLAYER && !Manager::GetInstance().IsValid(oldSuzerain)) return;
    if (newSuzerain != PlayerTypes::NO_PLAYER && !Manager::GetInstance().IsValid(newSuzerain)) return;

    if (oldSuzerain != PlayerTypes::NO_PLAYER) {
        auto & oldPlayer = Context::Globals::EditPlayer(oldSuzerain);
        const auto & gameDiplomacy = Game::DiplomaticRelations::Get();
        for (auto * player : Context::Globals::GetPlayerManager().GetAlive()) {
            if (!player || player->GetID() == GetPlayer().GetID() || player->IsBarbarian() ||
                player->IsFreeCities() || !GetPlayer().IsAtWarWith(player->GetID()) ||
                oldSuzerain == player->GetID()) continue;
            if (player->IsMajor() && gameDiplomacy.StartedWarWith(player->GetID(), m_pPlayer->GetID())) continue;
            EditPlayer().EditDiplomacy().MakePeaceWith(player->GetID(), false);
            Game::DiplomaticRelations::Edit().EditWarChangedTurn(player->GetID(), m_pPlayer->GetID()) = -1;
        }
        Map::Player::Visibility::Manager::GetInstance().RemoveOutgoingVisibility(
            GetPlayer().GetID(), oldSuzerain);
        DecrementOpenBordersCount(oldSuzerain);
        if (HasLevyActive()) oldPlayer.EditInfluence().ReturnLeviedMilitary(GetPlayer().GetID());

        Localization::String message = Localization::Lookup("LOC_NOTIFICATION_CITYSTATE_USURPED_MESSAGE");
        Localization::String summary = Localization::Lookup("LOC_NOTIFICATION_CITYSTATE_USURPED_SUMMARY");
        summary << GetPlayer().GetCivilizationDescription();
        GameCore::PlotCoord location;
        if (GetPlayer().GetCities().GetCapitalCity() != nullptr)
            location = GetPlayer().GetCities().GetCapitalCity()->GetLocation();
        Reporting::Notification::Send(oldSuzerain, Reporting::Notification::Type(0x167aade4u),
            GameCore::Player::ComponentID(GetPlayer().GetID(), 0, GameCore::Player::ComponentID::PLAYER),
            location, message, summary);
    }

    m_eSuzerain = newSuzerain;
    ++m_iSuzerainChangedCount;
    if (newSuzerain != PlayerTypes::NO_PLAYER) {
        auto & newPlayer = Context::Globals::EditPlayer(newSuzerain);
        for (auto * player : Context::Globals::GetPlayerManager().GetAlive()) {
            if (player && player->GetID() != GetPlayer().GetID() && !player->IsBarbarian() &&
                !player->IsFreeCities() && newPlayer.IsAtWarWith(player->GetID()))
                EditPlayer().EditDiplomacy().DeclareWarOn(
                    player->GetID(), WarTypes(0x5064ce64u), false, false, false);
        }
        Map::Player::Visibility::Manager::GetInstance().AddOutgoingVisibility(
            GetPlayer().GetID(), newSuzerain);
        IncrementOpenBordersCount(newSuzerain);
    }

    for (const auto * resourceInfo : Definitions::GetResourceDefinitions()) {
        if (!resourceInfo) continue;
        const ResourceTypes resource = ResourceTypes(resourceInfo->GetCollectionIndex());
        const auto * consumption = Definitions::GetResource_ConsumptionDefinitions().Find(
            resourceInfo->GetTypeHash());
        if (consumption && consumption->IsAccumulate()) continue;
        if (oldSuzerain != PlayerTypes::NO_PLAYER) {
            auto & oldPlayer = Context::Globals::EditPlayer(oldSuzerain);
            const int owned = GetPlayer().GetResources().GetResourceAmount(
                resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
            if (owned > 0) oldPlayer.EditResources().EndImportResource(resource, owned);
        }
        if (newSuzerain != PlayerTypes::NO_PLAYER) {
            auto & newPlayer = Context::Globals::EditPlayer(newSuzerain);
            const int owned = GetPlayer().GetResources().GetResourceAmount(
                resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
            if (owned > 0) newPlayer.EditResources().BeginImportResource(resource, owned);
        }
    }
}

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2b21550
void Influence::LogTokenGiven(PlayerTypes tokenSender, PlayerTypes tokenReceiver, bool hadUnique) const {
    ::String::Basic event("");
    event.Format("Token used by %d", tokenSender);
    LogEvent(event.c_str(), tokenSender, tokenReceiver);
    LogUnique(tokenSender, tokenReceiver, hadUnique);
}

// Linux XP2 RVA 0x2b24cc0
void Influence::LogEvent(const char* sEvent, PlayerTypes tokenSender, PlayerTypes tokenReceiver) const {
    auto* log = Context::Globals::GetLogging()->GetLogFile(0x8d28d491u);
    if (!log || !log->IsEnabled()) return;
    const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
    Context::Globals::GetPlayer(tokenSender);
    const int tokens = Context::Globals::GetPlayer(tokenReceiver).GetInfluence().GetTokensReceived(tokenSender);
    ::String::Basic line("");
    line.Format("%d, %s, %d, %d, %d", turn, sEvent, tokenSender, tokenReceiver, tokens);
    log->Message(line.c_str());
}

// Linux XP2 RVA 0x2b24dc0
void Influence::LogUnique(PlayerTypes tokenSender, PlayerTypes tokenReceiver, bool hadUnique) const {
    if (Context::Globals::GetPlayer(tokenReceiver).GetInfluence().GetSuzerain() == tokenSender && !hadUnique) {
        ::String::Basic event("");
        event.Format("Unique Bonus received by %d", tokenSender);
        LogEvent(event.c_str(), tokenSender, tokenReceiver);
    }
}

} // namespace GameCore::Player
