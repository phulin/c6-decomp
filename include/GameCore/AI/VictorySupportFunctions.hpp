#pragma once

#include "XP2/Types.hpp"

#include <EASTL/hash_map.h>
#include <functional>

namespace GameCore::AI {

class VictorySupportFunctions {
public:
    ~VictorySupportFunctions();
    bool MeetsCondition(unsigned int conditionHash, const GameCore::Player::Instance & player, int threshold, const char * stringVal);
    VictorySupportFunctions();
    // Registered condition slots borrow this object.
    VictorySupportFunctions(const VictorySupportFunctions&) = delete;
    VictorySupportFunctions& operator=(const VictorySupportFunctions&) = delete;
    void Initialize();
private:
    // XP2 declaration 0x21daab0
    bool FoundedReligion(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21daad0
    bool UnconvertedCities(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21dac90
    bool HasGreatWorks(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21dad10
    bool TouristsTaken(const GameCore::Player::Instance & player, int threshold, const char *);
    bool HasTakenCapital(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21dae90
    bool HasOpponents(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21daf30
    bool AheadInMilitary(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21db000
    bool AheadInScore(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21db0b0
    bool LeadsNextPlaceInScore(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21db390
    bool HasScientificWonder(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21db520
    bool HasTechLead(const GameCore::Player::Instance & player, int threshold, const char *);
    bool FinishedSpaceProject(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21db680
    bool BehindInMilitary(const GameCore::Player::Instance & player, int threshold, const char *);
    bool HasAgenda(const GameCore::Player::Instance & player, int threshold, const char * agendaName);
    // XP2 declaration 0x21db7f0
    bool CanSeeSettleSpot(const GameCore::Player::Instance & player, int threshold, const char *);
    bool FewCities(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21db870
    bool FewCityUnderThreat(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21db920
    bool FewMajorWars(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21db940
    bool IsInDarkAge(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21db970
    bool CallLuaFunction(const GameCore::Player::Instance & player, int threshold, const char * functionName);
    bool IsOnIsland(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21dba70
    bool CannotFoundReligion(const GameCore::Player::Instance & player, int threshold, const char *);
    bool HandicapBelow(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21dbb70
    bool ReligionDestroyed(const GameCore::Player::Instance & player, int threshold, const char *);
    bool IsNotMajorCiv(const GameCore::Player::Instance & player, int threshold, const char *);
public:
    void Uninitialize();
private:
    // XP2 declaration 0x21dbcb0
    bool GoodYieldCity(const GameCore::Player::Instance & player, int threshold, GameCore::YieldTypes yield);
    // XP2 declaration 0x21dbd90
    bool GoodYieldEmpire(const GameCore::Player::Instance & player, int threshold, GameCore::YieldTypes yield);
    // XP2 declaration 0x21dbee0
    bool HasGreatPerson(const GameCore::Player::Instance & player, int threshold, const GameCore::Definition::GreatPersonClass * gpType);
    bool IsInEra(const GameCore::Player::Instance & player, int, unsigned int eraHash);
    // XP2 declaration 0x21dbfb0
    bool HasDiploPoints(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21dbff0
    bool LeadsDiploPoints(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21dc0f0
    bool PercentDiploPoints(const GameCore::Player::Instance & player, int threshold, const char *);
    eastl::hash_map<unsigned int, std::function<bool(const GameCore::Player::Instance &, int, const char *)>> m_victoryConditionFunctions;  // 0x0
};

} // namespace GameCore::AI
