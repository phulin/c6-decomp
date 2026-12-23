#include "FixedPointT.inl"
#include "GameCore/AI/CivKnowledge.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x206dfa0
const GameCore::AI::WarKnowledge & CivKnowledge::GetWarKnowledge(GameCore::PlayerTypes opponent) const {
    return m_warKnowledge[int(opponent)];
}

// Linux XP2 RVA 0x21aca50
GameCore::AI::WarKnowledge & CivKnowledge::EditWarKnowledge(GameCore::PlayerTypes opponent) {
    return m_warKnowledge[int(opponent)];
}

// Linux XP2 RVA 0x2167550
const GameCore::AI::CityKnowledge & CivKnowledge::GetKnownCity(uint i) const {
    return m_knownCities[i];
}

} // namespace GameCore::AI

#include "AutoVariableString.hpp"
#include "GameCore/AI/BarbarianKnowledge.inl"
#include "GameCore/AI/CityKnowledge.inl"
#include "GameCore/AI/DistrictDefenses.hpp"
#include "GameCore/AI/PlayerKnowledge.hpp"
#include "GameCore/AI/UnitInfo.hpp"
#include "GameCore/AI/WarKnowledge.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/IndexList.inl"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Region/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Types/Vector.inl"

#include <algorithm>
#include <cmath>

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
CivKnowledge::ArmyUnitInfo::ArmyUnitInfo(GameCore::UnitTypes unit, uint num)
    : UnitType(unit), Num(num) {}

// Linux XP2 RVA 0x20bd100
int CivKnowledge::GetTotalHostileArmiesOfType(GameCore::UnitTypes eUnitType) const {
    return m_totalHostileArmiesOfType[int(eUnitType)];
}

// Linux XP2 RVA 0x2167530
const GameCore::AI::CivKnowledge::BarbarianKnowledgeList & CivKnowledge::GetKnownBarbCamps() const {
    return m_barbarians;
}

// Linux XP2 RVA 0x2004220
const GameCore::AI::ArmyKnowledge & CivKnowledge::GetArmyKnowledge(GameCore::PlayerTypes player) const {
    return m_playerArmies[int(player)];
}

// Linux XP2 RVA 0x2001520
int CivKnowledge::GetNumKnownUnits(GameCore::PlayerTypes player, GameCore::UnitTypes unit) const {
    return m_playerArmies[int(player)][unsigned(unit)];
}

// Linux XP2 RVA 0x1fe5730
GameCore::FixedPoint CivKnowledge::GetAverageYield(GameCore::YieldTypes yield) const {
    return m_yieldAverage[int(yield)];
}

// Linux XP2 RVA 0x1fe5760
GameCore::FixedPoint CivKnowledge::GetYieldError(GameCore::YieldTypes yield) const {
    return m_yieldError[int(yield)];
}

// Linux XP2 RVA 0x2001230
void CivKnowledge::UpdateUnit(GameCore::PlayerTypes owner, GameCore::UnitTypes unit,
                              const GameCore::PlotCoord & location, uint damage,
                              GameCore::MilitaryFormationTypes formation, uint unitId) {
    if (location.IsValid())
        m_playerArmies[int(owner)].AddUnit(unit, location, damage, formation, unitId);
}

// Linux XP2 RVA 0x20008a0
const GameCore::AI::CityKnowledge * CivKnowledge::GetKnownCity(GameCore::Player::CityID id) const {
    const auto it = std::find_if(m_knownCities.begin(), m_knownCities.end(),
                                 [id](const CityKnowledge & city) { return city.GetId() == id; });
    return it == m_knownCities.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x2001490
bool CivKnowledge::IsAnyoneBuilding(GameCore::BuildingTypes building, bool onlyConsiderOthers) const {
    for (auto it = m_knownCities.begin(); it != m_knownCities.end(); ++it) {
        const auto & city = *it;
        if ((city.m_buildingsInProgress[int(building)] || city.m_hasBuildings[int(building)]) &&
            (!onlyConsiderOthers || city.m_id.GetOwner() != m_owner))
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x20012b0
void CivKnowledge::UpdateBarbarianCamp(const GameCore::Map::Plot::Instance & plot) {
    const auto it = std::find_if(m_barbarians.begin(), m_barbarians.end(),
                                 [&plot](const BarbarianKnowledge & camp) {
                                     return camp.m_campLocation == plot.GetLocation();
                                 });
    auto camp = it;
    if (camp == m_barbarians.end()) {
        camp = m_barbarians.get_iterator(m_barbarians.push_back(BarbarianKnowledge(plot)));
    }
    camp->UpdateCamp(plot);
}

// Linux XP2 RVA 0x2001030
void CivKnowledge::UpdateCity(const GameCore::Player::ComponentID & id) {
    const auto * district = GameCore::City::CManager::GetDistrict(id);
    if (!district) return;

    const GameCore::Player::CityID & cityId = district->GetCity()->GetComponentID();
    const auto it = std::find_if(m_knownCities.begin(), m_knownCities.end(),
                                 [&cityId](const CityKnowledge & city) { return city.m_id == cityId; });
    auto city = it;
    if (city == m_knownCities.end()) {
        city = m_knownCities.get_iterator(m_knownCities.push_back(CityKnowledge(cityId)));
    }
    city->Update(*district);
}

// Linux XP2 RVA 0x2001130
void CivKnowledge::UpdateWonder(GameCore::BuildingTypes wonder, const GameCore::PlotCoord & location) {
    const auto * plot = GameCore::Context::Globals::GetMap()->GetPlot(location);
    const GameCore::Player::CityID & cityId = plot->GetCityAttributes().GetOwningCity();
    const auto it = std::find_if(m_knownCities.begin(), m_knownCities.end(),
                                 [&cityId](const CityKnowledge & city) { return city.m_id == cityId; });
    auto city = it;
    if (city == m_knownCities.end()) {
        city = m_knownCities.get_iterator(m_knownCities.push_back(CityKnowledge(cityId)));
    }
    city->Update(wonder, location);
}

// Linux XP2 RVA 0x2000e90
void CivKnowledge::GenerateCalculatedValues() {
    const auto & thisPlayer = GameCore::Player::Manager::GetInstance().GetPlayer(m_owner);
    const auto & thisPlayersDiplomacy = thisPlayer.GetDiplomacy();
    for (int eUnitType = 0; eUnitType < int(GameCore::Definitions::GetUnitDefinitions().GetCount()); ++eUnitType) {
        int numUnits = 0;
        for (const GameCore::PlayerTypes otherPlayerID : GameCore::Player::Manager::GetInstance().GetAliveMajorIDs()) {
            if (otherPlayerID == m_owner) continue;
            if (thisPlayersDiplomacy.IsAtWarWith(otherPlayerID))
                numUnits += GetArmyKnowledge(otherPlayerID)[unsigned(eUnitType)];
        }
        m_totalHostileArmiesOfType[eUnitType] = numUnits;
    }
}

// Linux XP2 RVA 0x2000920
void CivKnowledge::IncrementTurn() {
    for (auto city = m_knownCities.begin(); city != m_knownCities.end(); ++city)
        city->IncrementTurn();
    for (auto army = m_playerArmies; army != m_playerArmies + 64; ++army)
        army->IncrementTurn();
    for (auto & player : m_playerKnowledge) player.Update();

    const auto & gameDiplomacy = GameCore::Game::DiplomaticRelations::Get();
    for (auto & war : m_warKnowledge) {
        if (war.Opponent() != GameCore::PlayerTypes{-1} &&
            !gameDiplomacy.IsAtWar(m_owner, war.Opponent()))
            war.DecayScore();
    }

    const auto & map = GameCore::Context::Globals::GetGame()->GetMap();
    const auto & visibility = GameCore::Context::Globals::GetPlayerVisibility(m_owner);
    for (auto camp = m_barbarians.begin(); camp != m_barbarians.end(); ++camp) {
        if (visibility.IsVisible(camp->m_campLocation) || visibility.IsRevealed(camp->m_campLocation)) {
            const auto * campPlot = map.GetPlot(camp->m_campLocation);
            if (!campPlot || campPlot->GetImprovementType() != map.GetImprovementBuilder().GetBarbarianCampImprovement()) {
                m_barbarians.erase(camp--);
            }
        }
    }

    for (auto city = m_knownCities.begin(); city != m_knownCities.end(); ++city) {
        if (visibility.IsVisible(city->GetLocation()) || visibility.IsRevealed(city->GetLocation())) {
            const auto & cityAttr = map.GetPlot(city->GetLocation())->GetCityAttributes();
            if (!city->OwnedBy(cityAttr.GetPlayer())) m_knownCities.erase(city--);
        }
    }

    m_yieldError.clear();
    m_yieldAverage.clear();
    const uint numYields = GameCore::Definitions::GetYieldDefinitions().GetCount();
    m_yieldAverage.assign(numYields, FixedPointT<8>(0));
    m_yieldError.assign(numYields, FixedPointT<8>(0));
    const uint numCities = m_knownCities.size();
    if (numCities > 1) {
        for (auto city = m_knownCities.begin(); city != m_knownCities.end(); ++city) {
            for (uint i = 0; i < numYields; ++i) {
                m_yieldAverage[i] += FixedPointT<8>(city->m_expectedYield[i]) / FixedPointT<8>(int(numCities));
            }
        }
        for (auto city = m_knownCities.begin(); city != m_knownCities.end(); ++city) {
            for (uint i = 0; i < numYields; ++i) {
                FixedPointT<8> delta = FixedPointT<8>(city->m_expectedYield[i]) - m_yieldAverage[i];
                m_yieldError[i] += delta * delta / FixedPointT<8>(int(numCities - 1));
            }
        }
        for (uint i = 0; i < numYields; ++i) {
            m_yieldError[i] = std::sqrt(m_yieldError[i].AsFloat());
        }
    }

    m_tradeKnowledge.IncrementTurn();
    GenerateCalculatedValues();
}

// Linux XP2 RVA 0x2001540
int CivKnowledge::GetArmyAt(GameCore::PlayerTypes player, const GameCore::PlotCoord & location,
                            uint range, ArmyInfo & info, int referenceStrength,
                            uint turnsSinceSeen, bool includeCityAttacks) const {
    info.clear();
    uint numUnitTypes = GameCore::Definitions::GetUnitDefinitions().GetCount();
    int armyStrength = 0;
    ::Types::Vector<GameCore::AI::UnitInfo, ::Types::LinearAlloc::Default<1, 0> > units;
    const int damageReductionMax = GameCore::Context::Globals::GetParameters()->COMBAT_WOUNDED_DAMAGE_MULTIPLIER();
    const int playerCorpsModifier = GameCore::Player::Manager::GetInstance().GetPlayer(player).GetUnits()
                                        .GetModifiedArmyCorpsStrength(true, true);
    const int playerArmyModifier = GameCore::Player::Manager::GetInstance().GetPlayer(player).GetUnits()
                                       .GetModifiedArmyCorpsStrength(true, false);

    for (uint i = 0; i < numUnitTypes; ++i) {
        int num = m_playerArmies[int(player)].UnitsAt(i, location, range, units, turnsSinceSeen);
        if (num > 0) {
            const auto & unitDef = GameCore::Definitions::GetUnitDefinitions().At(i);
            int combatStrength = std::max(unitDef->GetCombat(), unitDef->GetRangedCombat());
            if (combatStrength >= referenceStrength) {
                armyStrength += combatStrength * num;
                for (const GameCore::AI::UnitInfo & unit : units) {
                    armyStrength -= int(float(unit.KnownDamage * damageReductionMax) * 0.01f);
                    const int formation = int(unit.MilitaryFormation);
                    if (formation == 1) {
                        armyStrength += playerCorpsModifier;
                        armyStrength += GameCore::Context::Globals::GetParameters()->COMBAT_CORPS_STRENGTH_MODIFIER();
                    } else if (formation == 2) {
                        armyStrength += playerArmyModifier;
                        armyStrength += GameCore::Context::Globals::GetParameters()->COMBAT_ARMY_STRENGTH_MODIFIER();
                    }
                }

                info.push_back(ArmyUnitInfo(GameCore::UnitTypes(int(i)), uint(num)));
            }
        }
    }

    if (includeCityAttacks) {
        const auto * map = GameCore::Context::Globals::GetMap();
        for (const GameCore::AI::CityKnowledge & city : m_knownCities) {
            if (city.GetOwner() != player) continue;
            for (const GameCore::AI::DistrictDefenses & defense : city.m_cityDefenses) {
                if (defense.AttackStrength > FixedPointT<8>(0) &&
                    uint(map->GetPlotDistance(defense.Location, location)) <= range)
                    armyStrength += defense.AttackStrength.AsInt();
            }
        }
    }

    return armyStrength;
}

// Linux XP2 RVA 0x2001d20
void CivKnowledge::GetUnseenUnits(GameCore::PlayerTypes playerId, ArmyInfo & info,
                                  int turnsSinceSeen, int allowedRange) const {
    info.clear();
    const uint numUnitTypes = GameCore::Definitions::GetUnitDefinitions().GetCount();
    const auto & player = GameCore::Context::Globals::GetPlayer(playerId);
    const auto * map = GameCore::Context::Globals::GetMap();
    ::Types::Vector<GameCore::AI::UnitInfo, ::Types::LinearAlloc::Default<1, 0> > unitInfo;
    for (uint i = 0; i < numUnitTypes; ++i) {
        m_playerArmies[int(playerId)].Units(i, unitInfo);
        int num;
        for (auto & unit : unitInfo) {
            num = int(unit.TurnsSinceObservation);
            if (num != turnsSinceSeen) continue;
            const auto * unitInstance = player.GetUnits().Find(unit.UnitId);
            if (!unitInstance || unitInstance->IsDelayedDeath()) continue;
            num = map->GetPlotDistance(unitInstance->GetLocation(), unit.Location);
            if (num > allowedRange) continue;
            info.push_back(ArmyUnitInfo(GameCore::UnitTypes(int(i)), unitInstance->GetLocation()));
            info.back().Num = unit.UnitId;
        }
    }
}

// Linux XP2 RVA 0x21d6870
const GameCore::AI::TradeKnowledge & CivKnowledge::GetTradeKnowledge() const {
    return m_tradeKnowledge;
}

// Linux XP2 RVA 0x20045e0
CivKnowledge::ArmyUnitInfo::ArmyUnitInfo(GameCore::UnitTypes unit, const GameCore::PlotCoord & location)
    : UnitType(unit), Num(1), Location(location) {}

} // namespace GameCore::AI
