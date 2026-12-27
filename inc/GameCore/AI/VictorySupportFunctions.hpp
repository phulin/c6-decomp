#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class GreatPersonClass; }
namespace GameCore::Player { class Instance; }

#include "GameCore/YieldTypes.hpp"
#include "uint.hpp"

namespace GameCore::AI {

class VictorySupportFunctions {
    eastl::hash_map<unsigned int, std::function<bool (const GameCore::Player::Instance &, int, const char *)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false> m_victoryConditionFunctions;
public:
    // XP2 declaration 0x21d9ee0
    VictorySupportFunctions() = default;
    // XP2 declaration 0x21d9f10
    void Initialize();
    // XP2 declaration 0x21dbca0
    void Uninitialize();
    // XP2 declaration 0x21d9db0
    bool MeetsCondition(uint conditionHash, const GameCore::Player::Instance & player, int threshold, const char * stringVal);
private:
    // XP2 declaration 0x21dbcb0
    bool GoodYieldCity(const GameCore::Player::Instance & player, int threshold, GameCore::YieldTypes yield);
    // XP2 declaration 0x21dbd90
    bool GoodYieldEmpire(const GameCore::Player::Instance & player, int threshold, GameCore::YieldTypes yield);
    // XP2 declaration 0x21dbee0
    bool HasGreatPerson(const GameCore::Player::Instance & player, int threshold, const GameCore::Definition::GreatPersonClass * gpType);
    // XP2 declaration 0x21dbf30
    bool IsInEra(const GameCore::Player::Instance & player, int, uint eraHash);
    // XP2 declaration 0x21daab0
    bool FoundedReligion(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21daad0
    bool UnconvertedCities(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21dac90
    bool HasGreatWorks(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21dad10
    bool TouristsTaken(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21dadd0
    bool HasTakenCapital(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21dae90
    bool HasOpponents(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21daf30
    bool AheadInMilitary(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21db000
    bool AheadInScore(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21db0b0
    bool LeadsNextPlaceInScore(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21dbfb0
    bool HasDiploPoints(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21dbff0
    bool LeadsDiploPoints(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21dc0f0
    bool PercentDiploPoints(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21db390
    bool HasScientificWonder(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21db680
    bool BehindInMilitary(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21db520
    bool HasTechLead(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21db5f0
    bool FinishedSpaceProject(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21db770
    bool HasAgenda(const GameCore::Player::Instance & player, int threshold, const char * agendaName);
    // XP2 declaration 0x21db7f0
    bool CanSeeSettleSpot(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21db850
    bool FewCities(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21db870
    bool FewCityUnderThreat(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21db920
    bool FewMajorWars(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21db940
    bool IsInDarkAge(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21db970
    bool CallLuaFunction(const GameCore::Player::Instance & player, int threshold, const char * functionName);
    // XP2 declaration 0x21dba50
    bool IsOnIsland(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21dba70
    bool CannotFoundReligion(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21dbb50
    bool HandicapBelow(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21dbb70
    bool ReligionDestroyed(const GameCore::Player::Instance & player, int threshold, const char *);
    // XP2 declaration 0x21dbc90
    bool IsNotMajorCiv(const GameCore::Player::Instance & player, int threshold, const char *);
};

} // namespace GameCore::AI
