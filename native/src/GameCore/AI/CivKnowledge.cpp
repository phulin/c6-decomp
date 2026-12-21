#include "GameCore/AI/CivKnowledge.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/BarbarianKnowledge.hpp"
#include "GameCore/AI/CityKnowledge.hpp"
#include "GameCore/AI/PlayerKnowledge.hpp"
#include "GameCore/AI/WarKnowledge.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Region/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x1fcd160
uint CivKnowledge::NumKnownCamps() const {
    return m_barbarians.size();
}

// Linux XP2 RVA 0x1fe5710
uint CivKnowledge::NumKnownCities() const {
    return unsigned(m_knownCities.size());
}

// Linux XP2 RVA 0x2000370
CivKnowledge::CivKnowledge()
    : m_owner(PlayerTypes{-1}) {}

// Linux XP2 RVA 0x20004f0
CivKnowledge::~CivKnowledge() {
    Uninitialize();
}

// Linux XP2 RVA 0x20039c0
const GameCore::AI::CivKnowledge::CityKnowledgeList & CivKnowledge::GetKnownCities() const {
    return m_knownCities;
}

// Linux XP2 RVA 0x2004570
CivKnowledge::ArmyUnitInfo::ArmyUnitInfo(GameCore::UnitTypes unit, uint num) {
    UnitType = unit;
    Num = num;
}

// Linux XP2 RVA 0x206dfa0
const GameCore::AI::WarKnowledge & CivKnowledge::GetWarKnowledge(GameCore::PlayerTypes opponent) const {
    return m_warKnowledge[int(opponent)];
}

// Linux XP2 RVA 0x20bd100
int CivKnowledge::GetTotalHostileArmiesOfType(GameCore::UnitTypes eUnitType) const {
    return m_totalHostileArmiesOfType[int(eUnitType)];
}

// Linux XP2 RVA 0x2167530
const GameCore::AI::CivKnowledge::BarbarianKnowledgeList & CivKnowledge::GetKnownBarbCamps() const {
    return m_barbarians;
}

// Linux XP2 RVA 0x2167550
const GameCore::AI::CityKnowledge & CivKnowledge::GetKnownCity(uint i) const {
    if (i >= m_knownCities.size()) throw std::out_of_range("known city");
    return m_knownCities[i];
}

// Linux XP2 RVA 0x21aca50
GameCore::AI::WarKnowledge & CivKnowledge::EditWarKnowledge(GameCore::PlayerTypes opponent) {
    return m_warKnowledge[int(opponent)];
}

// Linux XP2 RVA 0x21d6870
const GameCore::AI::TradeKnowledge & CivKnowledge::GetTradeKnowledge() const {
    return m_tradeKnowledge;
}

// Linux XP2 RVA 0x20045e0
CivKnowledge::ArmyUnitInfo::ArmyUnitInfo(GameCore::UnitTypes unit, const GameCore::PlotCoord & location)
    : UnitType(unit), Num(1), Location(location) {}

} // namespace GameCore::AI
