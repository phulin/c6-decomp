#include "GameCore/Player/Cities.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/VictorySupportFunctions.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CivicAnalysis.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_YieldChange.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x21d9db0
bool VictorySupportFunctions::MeetsCondition(uint conditionHash, const GameCore::Player::Instance & player, int threshold, const char * stringVal) {
    auto found = m_victoryConditionFunctions.find(conditionHash);
    return found != m_victoryConditionFunctions.end() && found->second(player, threshold, stringVal);
}

// Linux XP2 RVA 0x21dba50
bool VictorySupportFunctions::IsOnIsland(const GameCore::Player::Instance & player, int threshold, const char *) {
    return player.GetGrandStrategicAI().IsOnIsland();
}

// Linux XP2 RVA 0x21dbca0
void VictorySupportFunctions::Uninitialize() {
    m_victoryConditionFunctions.clear();
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x21d9ee0
VictorySupportFunctions::VictorySupportFunctions() = default;

// Linux XP2 RVA 0x21db850
bool VictorySupportFunctions::FewCities(const GameCore::Player::Instance & player, int threshold, const char *) {
    return static_cast<int>(player.GetCities().GetCount()) <= threshold;
}

// Linux XP2 RVA 0x21dbb50
bool VictorySupportFunctions::HandicapBelow(const GameCore::Player::Instance & player, int threshold, const char *) {
    return static_cast<int>(player.GetHandicap()) <= threshold;
}

// Linux XP2 RVA 0x21dbc90
bool VictorySupportFunctions::IsNotMajorCiv(const GameCore::Player::Instance & player, int threshold, const char *) {
    return !player.IsMajor();
}

} // namespace GameCore::AI
