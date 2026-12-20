#include "GameCore/Player/CasusBelliData.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/MessageData.hpp"
#include "GameCore/Random.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation::Diplomacy;

void Check(bool result, const char* name) {
    if (!result) throw std::runtime_error(name);
}

void Tracker() {
    GameCore::Player::DiplomaticModifierTracker t;
    Check(!t.IsActive() && !t.Value() && t.GetName() == "Unknown" && t.Visibility() == -1, "empty tracker");
    Check(t.Initialize(256, 640, -257, 2, 3, 384, "first", 3) && t.increment == 257 &&
          t.reduction == -384 && !t.IsActive() && t.Visibility() == 3 && t.GetName() == "first",
          "normalize signed increments and reductions");
    t.Activate();
    t.Update();
    t.Activate();
    GameCore::Player::DiplomaticModifierTracker copied(t);
    copied.name.clear();
    Check(t.name == "first" && copied.active && copied.value == 256 && copied.elapsed == 1 &&
          copied.visibility == 3 && copied.initial == 256 && copied.maximum == 640 && copied.increment == 257 &&
          copied.increment_turns == 2 && copied.reduction == -384 && copied.reduction_turns == 3,
          "copy preserves tracker timing and signed Q8 fields");
    Check(t.IsActive() && t.Value() == 256 && t.elapsed == 1, "active repeat preserves elapsed");
    t.Update();
    Check(t.Value() == 513 && !t.elapsed, "positive growth");
    t.Update();
    t.Update();
    t.Update();
    Check(t.Value() == 640 && t.elapsed == 1, "positive cap retains timer");
    t.Deactivate();
    t.Update();
    t.Deactivate();
    t.Update();
    Check(!t.IsActive() && t.Value() == 640 && t.elapsed == 2, "inactive repeat preserves elapsed");
    t.Update();
    Check(t.Value() == 256 && !t.elapsed, "inactive decay");
    t.Update();
    t.Update();
    t.Update();
    Check(!t.Value(), "decay stops at zero");
    t.Initialize(-256, -704, 512, 1, 2, -384, "other", 1);
    t.Activate();
    t.Update();
    Check(t.Value() == -704 && t.increment == -512 && t.reduction == 384, "negative cap");
    t.Deactivate();
    t.Update();
    t.Update();
    t.Activate();
    Check(t.Value() == -320 && t.elapsed == 0, "stronger residual survives activation");
    t.Initialize(-512, -1024, 7, 1, 0, 0, "fast", 0);
    Check(t.Value() == -1024 && t.increment == -704, "fast reinitialize updates immediately");
    t.Initialize(128, 384, 0, 2, 0, 0, "smaller", 0);
    Check(t.Value() == 384, "magnitude cap can switch sign");
    t.Deactivate();
    Check(!t.Value(), "instant removal");
    t.Activate();
    t.Update();
    t.Update();
    Check(t.Value() == 384, "zero step snaps to maximum");
    t.Initialize(0, 0, 0, 0, 0, 0, "zero", 2);
    Check(!t.Value(), "zero maximum");
    t.Deactivate();
    t.Initialize(1, 2, -1, 2, 1, 1, "tiny", 2);
    t.Activate();
    t.Deactivate();
    t.Update();
    Check(t.increment == 1 && t.reduction == 1 && t.Value() == 2, "Q8 products before sign comparisons");
    t.elapsed = INT32_MAX;
    t.Update();
    Check(t.elapsed == INT32_MIN, "signed timer wrap");
}

void Assignment() {
    GameCore::Player::Diplomacy owner;
    auto& target = owner.EditBlackboard();
    target.trackers.resize(2);
    target.trackers[1][9].name.assign(512, 'x');
    {
        GameCore::Player::DiplomacyBlackboard source;
        source.player = &owner;
        source.fixed[1][63] = -17;
        source.numbers[2][0] = UINT32_MAX;
        source.flags[3][7] = true;
        source.trackers.resize(64);
        source.trackers[63][7].name.assign(512, 'y');
        const auto* storage = source.trackers.data();
        source.parameter = 2;
        source.parameter_q8 = -321;
        source.scale_q8 = 517;
        source.broken_promises[0] = 8;
        source.one_sided_trade[63] = -77;
        Check(&(target = std::move(source)) == &target && source.trackers.empty() &&
              target.trackers.data() == storage && source.fixed == target.fixed &&
              source.numbers == target.numbers && source.flags == target.flags, "transfer only tracker storage");
        source.fixed.clear();
    }
    Check(&target.GetPlayer() == &owner && target.fixed.at(1)[63] == -17 &&
          target.trackers[63].at(7).name == std::string(512, 'y') && target.parameter == 2 &&
          target.parameter_q8 == -321 && target.scale_q8 == 517 && target.broken_promises[0] == 8 &&
          target.one_sided_trade[63] == -77, "destination survives source teardown");
    target = GameCore::Player::DiplomacyBlackboard{};
    Check(!target.player && target.fixed.empty() && target.trackers.empty(), "reset from temporary");
}

void Records() {
    const GameCore::Player::CasusBelliData war;
    Check(!war.m_bHolyWar && !war.m_bReconquestWar && !war.m_bLiberationWar && !war.m_bProtectorateWar &&
          !war.m_bColonialWar && !war.m_bTerritorialWar && !war.m_bGoldenAgeWar && !war.m_bRetributionWar &&
          !war.m_bIdeologicalWar, "all nine casus belli start unavailable");
    const GameCore::Player::MessageData message;
    Check(message.m_isKudo && message.m_recipient == GameCore::PlayerTypes(-1) &&
          !message.m_messageHash && !message.m_isHiddenAgenda, "unaddressed kudo");
    GameCore::Player::Diplomacy p;
    GameCore::Player::DiplomacyBlackboard& b = p.EditBlackboard();
    const GameCore::Player::Diplomacy& owner = p;
    const auto& read = owner.GetBlackboard();
    Check(&read == &b && b.trackers.empty(), "owner storage");
    Check(b.GetId(UINT32_MAX, 2) == -4294967294LL && b.GetId(1, UINT32_MAX) == 8589934591LL,
          "signed composite key");
    Check(!read.GetFixed(7, 8, 3) && !read.GetUnsigned(7, 8, 3) && !read.GetBool(7, 8, 3) &&
          b.fixed.empty() && b.numbers.empty() && b.flags.empty(), "const missing rows");
    b.GetFixed(7, 8, 3) = -37;
    b.GetUnsigned(7, 8, 3) = UINT32_MAX;
    b.GetBool(7, 8, 3) = true;
    b.SetFixed(7, 8, 4, 1);
    b.SetUnsigned(7, 8, 5, 9);
    b.SetBool(7, 8, 6, true);
    Check(read.GetFixed(7, 8, 3) == -37 && read.GetUnsigned(7, 8, 3) == UINT32_MAX &&
          read.GetBool(7, 8, 3) && !read.GetBool(7, 8, 4) && read.GetBool(7, 8, 6) &&
          read.GetFixed(7, 8, 4) == 1 && read.GetUnsigned(7, 8, 5) == 9 && !read.GetUnsigned(8, 7, 5),
          "independent typed rows and slots");
    b.SetFixed(7, 9, 63, -1);
    b.SetUnsigned(7, 9, 63, 4);
    b.SetBool(7, 9, 63, true);
    Check(!read.GetBool(7, 9, 0) && !read.GetFixed(7, 9, 0) && !read.GetUnsigned(7, 9, 0),
          "setter initializes new rows");
}

void Initialize() {
    GameCore::Player::Diplomacy p;
    p.player = 3;
    GameCore::Random rng;
    rng.Initialize(12345);
    auto& b = p.EditBlackboard();
    b.Initialize(p, rng, false, false);
    Check(&b.GetPlayer() == &p && b.trackers.size() == 64 && rng.calls == 64 &&
          rng.seed == 1929199097 && b.GetFirstImpression(0) == 82 && b.GetFirstImpression(1) == 65 &&
          b.GetFirstImpression(23) == 48 && b.GetFirstImpression(63) == 44, "all 64 gameplay draws");
    b.ChangeOneSidedTradeValueTo(0, 51, 5);
    Check(b.GetOneSidedTradeValueTo(0) == 50, "upper bound is ten times rule");
    b.ChangeOneSidedTradeValueTo(0, -52, 5);
    Check(b.GetOneSidedTradeValueTo(0) == -2, "no lower bound");
    b.ChangeBrokenPromisesOn(0, 3, 8);
    b.ChangeBrokenPledgesOn(0, 4);
    b.ChangeKeptPromisesOn(0, 5);
    b.ChangeKeptPledgesOn(0, 6);
    b.ChangeNoPromisesOn(0, 7);
    b.ChangeNoPledgesOn(0, 8);
    Check(b.GetBrokenPromisesOn(0) == 3 && b.GetBrokenPledgesOn(0) == 4 &&
          b.GetKeptPromisesOn(0) == 5 && b.GetKeptPledgesOn(0) == 6 &&
          b.GetNoPromisesOn(0) == 7 && b.GetNoPledgesOn(0) == 8, "independent event counts");
    b.ResetBrokenPromisesOn(0);
    b.ResetBrokenPledgesOn(0);
    Check(!b.GetBrokenPromisesOn(0) && !b.GetBrokenPledgesOn(0) && b.GetBrokenPromiseTurn(0) == 8,
          "consumption preserves grievance turn");
    b.Activate(1, 12, 256, 256, 0, 1, 1, 128, "bonus", 0);
    b.SetFixed(1, 2, 3, -1);
    b.SetUnsigned(1, 2, 3, 123);
    b.SetBool(1, 2, 3, true);
    b.parameter = b.parameter_q8 = b.scale_q8 = 99;
    b.Initialize(p, rng, true, false);
    Check(b.GetBrokenPromiseTurn(0) == -1 && !b.GetKeptPromisesOn(0) && !b.GetKeptPledgesOn(0) &&
          !b.GetNoPromisesOn(0) && !b.GetNoPledgesOn(0) && !b.GetOneSidedTradeValueTo(0) &&
          b.fixed.empty() && b.numbers.empty() && b.flags.empty() &&
          b.parameter == -1 && b.parameter_q8 == 0 && b.scale_q8 == 256 &&
          b.GetDiplomaticModifier(1, -1) == 256, "reset retains resized tracker rows");
    b.Initialize(p, rng, false, true);
    Check(rng.calls == 64 && b.GetFirstImpression(23) == 48, "either flag preserves impressions");
    b.SetBool(1, 1, 1, true);
    b.Uninitialize();
    Check(b.trackers.empty() && b.GetBool(1, 1, 1), "uninitialize clears only tracker rows");
}

void Deal() {
    Simulation::Deals::Context context;
    GameCore::Diplomacy::Deal::Manager deals{context};
    GameCore::Diplomacy::Deal::Instance proposal{context, 0, 1};
    GameCore::Player::Diplomacy players[2];
    context.evaluate_q8 = [](Int id, const auto&) { return id == 0 ? 31 * 256 : 11 * 256 - 1; };
    context.change_one_sided_value = [&](Int player, Int other, Int amount) {
        players[player].EditBlackboard().ChangeOneSidedTradeValueTo(other, amount, 3);
    };
    deals.UpdateDiploModifiers(proposal, 0, 1);
    Check(players[1].GetBlackboard().GetOneSidedTradeValueTo(0) == 30 &&
          players[0].GetBlackboard().GetOneSidedTradeValueTo(1) == 0, "valued deal goes to counterparty");
}

void Board() {
    GameCore::Player::Diplomacy owner;
    auto& b = owner.EditBlackboard();
    GameCore::Random rng;
    b.Initialize(owner, rng, true, true);
    b.Deactivate(63, 99);
    Check(!b.GetAllDiplomaticModifiersFrom(63).at(99).IsActive(), "inactive row inserted");
    b.Activate(63, 1, -320, -640, 128, 2, 2, 64, "low", 1);
    b.Activate(63, UINT32_MAX, 512, 512, 0, 0, 0, 0, "high", 4);
    b.Activate(0, 1, 128, 384, 64, 1, 1, 64, "first", 0);
    Check(b.GetDiplomaticModifier(63, -1) == 192 && b.GetDiplomaticModifier(63, 1) == -320 &&
          b.GetDiplomaticModifier(63, 0) == 0 && b.GetDiplomaticModifierFrom(63, 3, UINT32_MAX) == 0 &&
          b.GetDiplomaticModifierFrom(63, 4, UINT32_MAX) == 512 &&
          b.GetDiplomaticModifierFrom(63, -1, 123) == 0, "visibility and modifier filters");
    b.Update();
    b.Activate(63, 1, -320, -768, 128, 2, 2, 64, "changed", 2);
    owner.DoTurn(7);
    Check(b.GetDiplomaticModifier(0, 0) == 256 && b.GetDiplomaticModifierFrom(63, 2, 1) == -448 &&
          b.GetAllDiplomaticModifiersFrom(63).at(1).GetName() == "changed", "turn advances active rows");
    b.Deactivate(63, UINT32_MAX);
    b.Deactivate(63, 1);
    b.Update();
    Check(b.GetDiplomaticModifier(63, -1) == -448, "inactive values still counted");
    b.Update();
    Check(b.GetDiplomaticModifier(63, -1) == -384 && !rng.calls, "inactive decay without RNG");
}
} // namespace

int main() {
    try {
        Tracker();
        Assignment();
        Records();
        Initialize();
        Deal();
        Board();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

// XP2 test 0x2ada980 DiplomacyBlackboard::toString
// XP2 test 0x2adb910 DiplomacyBlackboard::LogModifierActivation
// XP2 test 0x2adbb90 DiplomacyBlackboard::LogModifierDeactivation
// XP2 test 0x2adbe10 DiplomacyBlackboard::LogModifierUpdate

// XP2 test 0x2adae60 DiplomaticModifierTracker::toString
