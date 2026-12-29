#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "au/GameCore/AI/CityTradeInfo.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x1fffbe0
void CityTradeInfo::Clear() {
    m_kFromCity.Reset();
    m_kToCity.Reset();

    m_kTradeYieldValuesForOriginCity.clear();
    m_kTradeYieldValuesForOriginCity.resize(Definitions::GetYieldDefinitions().GetCount(), FixedPointT<8>(0));
    m_kTradeYieldValuesForDestinationCity.clear();
    m_kTradeYieldValuesForDestinationCity.resize(Definitions::GetYieldDefinitions().GetCount(), FixedPointT<8>(0));

    m_eBestYieldForOriginCity = static_cast<YieldTypes>(-1);
    m_eBestYieldForDestinationCity = static_cast<YieldTypes>(-1);
    m_xTotalValue = 0;
}

} // namespace GameCore::AI

#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivArmyKnowledge.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "au/GameCore/AI/CivKnowledge.cpp.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/BarbarianKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledgeOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/WarKnowledgeOpponent.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersStrategy.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/ElementArray.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"

#include <algorithm>
#include <cmath>

template const GameCore::AI::CityKnowledge *
::Types::Vector<GameCore::AI::CityKnowledge, ::Types::LinearAlloc::Default<1, 0>>::begin() const;

namespace GameCore::AI {

// Linux XP2 RVA 0x2000370
CivKnowledge::CivKnowledge()
    : m_owner(static_cast<PlayerTypes>(-1)) {}

// Linux XP2 RVA 0x20004f0
CivKnowledge::~CivKnowledge() {
    Uninitialize();
}

// Linux XP2 RVA 0x2000600
void CivKnowledge::Uninitialize() {
    m_owner = static_cast<PlayerTypes>(-1);
    m_knownCities.deallocate();
    m_yieldAverage.deallocate();
    m_yieldError.deallocate();
    m_barbarians.deallocate();
    m_playerKnowledge.clear();
    m_warKnowledge.clear();

    const auto & pConfiguration = GameCore::Context::Globals::GetConfiguration();
    if (!pConfiguration) return;
    for (GameCore::PlayerTypes ePlayer : pConfiguration->GetParticipantsIDs())
        m_playerArmies[int(ePlayer)].Uninitialize();
}

// Linux XP2 RVA 0x20006c0
void CivKnowledge::Initialize(GameCore::Player::Instance * player) {
    m_owner = static_cast<PlayerTypes>(player->GetID());
    if (!player->IsAlive()) return;

    m_knownCities.reserve(20);
    m_playerKnowledge.resize(64);
    m_warKnowledge.resize(64);
    m_playerKnowledge[int(m_owner)].Initialize(m_owner);
    m_tradeKnowledge.Initialize(m_owner);

    m_totalHostileArmiesOfType.Reset(0);
    m_yieldAverage.assign(GameCore::Definitions::GetYieldDefinitions().GetCount(), FixedPointT<8>(0));
    m_yieldError.assign(GameCore::Definitions::GetYieldDefinitions().GetCount(), FixedPointT<8>(0));
    InitLogging();

    const auto & pConfiguration = GameCore::Context::Globals::GetConfiguration();
    if (!pConfiguration) return;
    for (GameCore::PlayerTypes ePlayer : pConfiguration->GetParticipantsIDs())
        m_playerArmies[int(ePlayer)].Initialize();
}

// Linux XP2 RVA 0x2000840
void CivKnowledge::InitLogging() {
    GameCore::Context::Globals::GetLogging()->SetLogFileName(
        AI_CIV_KNOWLEDGE, L"AI_Knowledge.csv", 0,
        "Game Turn, Player, KnowledgeType, Location, Other");
    auto * logging = GameCore::Context::Globals::GetLogging();
    logging->SetTypeEnabled(AI_CIV_KNOWLEDGE,
                            GameCore::Context::Globals::GetLogging()->IsEnabled(0x10b39140u));
}

// Linux XP2 RVA 0x2004570
CivKnowledge::ArmyUnitInfo::ArmyUnitInfo(GameCore::UnitTypes unit, uint num)
    : UnitType(unit), Num(num) {}

// Linux XP2 RVA 0x1ffd320
void CivKnowledge::Write(Serialization::OStream & stream) const {
    uint version = 7;
    stream << version;
    stream << m_owner;
    stream << m_knownCities;
    stream << m_barbarians;
    stream << m_playerKnowledge;
    stream << m_totalHostileArmiesOfType;
    stream << m_warKnowledge;
    Serialization::WriteArray(stream, m_playerArmies, 64);
    stream << m_tradeKnowledge;
    Serialization::WriteIndexHashArray(stream, m_yieldAverage.data(),
                                       GameCore::Definitions::GetYieldDefinitions());
    Serialization::WriteIndexHashArray(stream, m_yieldError.data(),
                                       GameCore::Definitions::GetYieldDefinitions());
}

// Linux XP2 RVA 0x1ffd430
void CivKnowledge::Read(Serialization::IStream & stream) {
    uint version;
    stream >> version;
    int owner;
    stream >> owner;
    m_owner = static_cast<GameCore::PlayerTypes>(owner);
    stream >> m_knownCities;
    stream >> m_barbarians;

    Serialization::ReadVersioned(stream, m_playerKnowledge, version, 3, m_playerKnowledge);
    m_totalHostileArmiesOfType.Reset(0);
    Serialization::ReadVersioned(stream, m_totalHostileArmiesOfType, version,
                                 7, m_totalHostileArmiesOfType);
    Serialization::ReadVersioned(stream, m_warKnowledge, version, 4, m_warKnowledge);
    Serialization::ReadArray(stream, m_playerArmies, 64);

    if (version >= 6)
        stream >> m_tradeKnowledge;
    else
        m_tradeKnowledge.Initialize(m_owner);

    m_playerKnowledge.resize(64, PlayerKnowledge());
    m_warKnowledge.resize(64, WarKnowledge());

    m_yieldAverage.assign(GameCore::Definitions::GetYieldDefinitions().GetCount(), FixedPointT<8>(0));
    m_yieldError.assign(GameCore::Definitions::GetYieldDefinitions().GetCount(), FixedPointT<8>(0));

    if (version <= 4) {
        ::Types::Vector<float, ::Types::LinearAlloc::Default<1, 0> > temp;
        temp.assign(GameCore::Definitions::GetYieldDefinitions().GetCount(), 0.0f);
        Serialization::ReadIndexHashArrayVersioned(stream, temp.data(),
                                                   GameCore::Definitions::GetYieldDefinitions(),
                                                   version, 2, 0.0f);
        Serialization::ReadIndexHashArrayVersioned(stream, temp.data(),
                                                   GameCore::Definitions::GetYieldDefinitions(),
                                                   version, 2, 0.0f);
    }
    Serialization::ReadIndexHashArrayVersioned(stream, m_yieldAverage.data(),
                                               GameCore::Definitions::GetYieldDefinitions(),
                                               version, 5, FixedPointT<8>(0));
    Serialization::ReadIndexHashArrayVersioned(stream, m_yieldError.data(),
                                               GameCore::Definitions::GetYieldDefinitions(),
                                               version, 5, FixedPointT<8>(0));
}

// Linux XP2 RVA 0x20008a0
const GameCore::AI::CityKnowledge * CivKnowledge::GetKnownCity(GameCore::Player::CityID id) const {
    const auto it = std::find_if(m_knownCities.begin(), m_knownCities.end(),
                                 [id](const CityKnowledge & city) { return city.GetId() == id; });
    return it == m_knownCities.end() ? nullptr : &*it;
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
        if (war.Opponent() != static_cast<GameCore::PlayerTypes>(-1) &&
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

// Linux XP2 RVA 0x2000fb0
void CivKnowledge::DestroyCity(const GameCore::Player::ComponentID & id) {
    const auto it = std::find_if(m_knownCities.begin(), m_knownCities.end(), [&id](const CityKnowledge & city) {
        return city.m_id == id;
    });
    if (it != m_knownCities.end()) m_knownCities.erase(it);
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

// Linux XP2 RVA 0x2001230
void CivKnowledge::UpdateUnit(GameCore::PlayerTypes owner, GameCore::UnitTypes unit,
                              const GameCore::PlotCoord & location, uint damage,
                              GameCore::MilitaryFormationTypes formation, uint unitId) {
    if (location.IsValid())
        m_playerArmies[int(owner)].AddUnit(unit, location, damage, formation, unitId);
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

// Linux XP2 RVA 0x20013a0
void CivKnowledge::RemovePlayer(GameCore::PlayerTypes player) {
    m_playerArmies[int(player)].Reset();
    const auto last = std::remove_if(m_knownCities.begin(), m_knownCities.end(), [player](const CityKnowledge & city) {
        return city.GetOwner() == player;
    });
    m_knownCities.erase(last, m_knownCities.end());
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

// Linux XP2 RVA 0x2001520
int CivKnowledge::GetNumKnownUnits(GameCore::PlayerTypes player, GameCore::UnitTypes unit) const {
    return m_playerArmies[int(player)][unsigned(unit)];
}

// Linux XP2 RVA 0x2001540
int CivKnowledge::GetArmyAt(GameCore::PlayerTypes player, const GameCore::PlotCoord & location,
                            uint range, ArmyInfo & info, int referenceStrength,
                            uint turnsSinceSeen, bool includeCityAttacks) const {
    info.clear();
    uint numUnitTypes = GameCore::Definitions::GetUnitDefinitions().GetCount();
    int armyStrength = 0;
    ::Types::Vector<GameCore::AI::UnitInfo, ::Types::LinearAlloc::Default<1, 0> > units;
    int damageReductionMax = GameCore::Context::Globals::GetParameters()->COMBAT_WOUNDED_DAMAGE_MULTIPLIER();
    int playerCorpsModifier = GameCore::Player::Manager::GetInstance().GetPlayer(player).GetUnits()
                                 .GetModifiedArmyCorpsStrength(true, true);
    int playerArmyModifier = GameCore::Player::Manager::GetInstance().GetPlayer(player).GetUnits()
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
                    if (int(unit.MilitaryFormation) == 1) {
                        armyStrength += GameCore::Context::Globals::GetParameters()->COMBAT_CORPS_STRENGTH_MODIFIER()
                                        + playerCorpsModifier;
                    } else if (int(unit.MilitaryFormation) == 2) {
                        armyStrength += GameCore::Context::Globals::GetParameters()->COMBAT_ARMY_STRENGTH_MODIFIER()
                                        + playerArmyModifier;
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

// Linux XP2 RVA 0x20019e0
bool CivKnowledge::GetFullArmyIn(GameCore::PlayerTypes player, const GameCore::Map::Area::Instance * area,
                                 const GameCore::Map::Region::Instance * region, ArmyInfo & info,
                                 uint turnsSinceSeen) const {
    info.clear();
    uint numUnitTypes = GameCore::Definitions::GetUnitDefinitions().GetCount();
    GameCore::IDType regionId = region ? region->GetID() : -1;
    ::Types::Vector<GameCore::AI::UnitInfo, ::Types::LinearAlloc::Default<1, 0> > unitInfo;
    for (uint i = 0; i < numUnitTypes; ++i) {
        int num = m_playerArmies[int(player)].UnitsIn(i, (area ? area->GetID() : -1), regionId, unitInfo);
        for (GameCore::AI::UnitInfo unit : unitInfo) {
            if (unit.TurnsSinceObservation > turnsSinceSeen) continue;
            info.push_back(ArmyUnitInfo(GameCore::UnitTypes(int(i)), unit.Location));
        }
    }
    return info.size() > 0;
}

// Linux XP2 RVA 0x2001b60
int CivKnowledge::GetArmyStrength(GameCore::PlayerTypes player, const GameCore::Map::Area::Instance * area,
                                  const GameCore::Map::Region::Instance * region, uint turnsSinceSeen) const {
    uint numUnitTypes = GameCore::Definitions::GetUnitDefinitions().GetCount();
    GameCore::IDType areaId = area ? area->GetID() : -1;
    int strength = 0;
    GameCore::IDType regionId = region ? region->GetID() : -1;
    ::Types::Vector<GameCore::AI::UnitInfo, ::Types::LinearAlloc::Default<1, 0> > unitInfo;
    for (uint i = 0; i < numUnitTypes; ++i) {
        int num = m_playerArmies[int(player)].UnitsIn(i, areaId, regionId, unitInfo);
        if (num > 0) {
            int unitStrength = GameCore::Definitions::GetUnitDefinitions().At(i)->GetCombat() >
                               GameCore::Definitions::GetUnitDefinitions().At(i)->GetRangedCombat()
                ? GameCore::Definitions::GetUnitDefinitions().At(i)->GetCombat()
                : GameCore::Definitions::GetUnitDefinitions().At(i)->GetRangedCombat();
            for (GameCore::AI::UnitInfo unit : unitInfo) {
                if (unit.TurnsSinceObservation <= turnsSinceSeen) strength += unitStrength;
            }
        }
    }
    return strength;
}

// Linux XP2 RVA 0x2001d20
void CivKnowledge::GetUnseenUnits(GameCore::PlayerTypes playerId, ArmyInfo & info,
                                  int turnsSinceSeen, int allowedRange) const {
    info.clear();
    uint numUnitTypes = GameCore::Definitions::GetUnitDefinitions().GetCount();
    const auto & player = GameCore::Context::Globals::GetPlayer(playerId);
    const auto * map = GameCore::Context::Globals::GetMap();
    ::Types::Vector<GameCore::AI::UnitInfo, ::Types::LinearAlloc::Default<1, 0> > unitInfo;
    for (uint i = 0; i < numUnitTypes; ++i) {
        m_playerArmies[int(playerId)].Units(i, unitInfo);
        for (auto & unit : unitInfo) {
            int num = int(unit.TurnsSinceObservation);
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

// Linux XP2 RVA 0x2001ed0
void CivKnowledge::StartWar(GameCore::PlayerTypes opponent, GameCore::WarTypes warType,
                            GameCore::FixedPoint goalScore) {
    m_warKnowledge[int(opponent)].Initialize(opponent, warType, goalScore);
}

// Linux XP2 RVA 0x2001fb0
void CivKnowledge::InitializePlayer(GameCore::PlayerTypes player) {
    const int index = GameCore::Player::Manager::GetInstance().GetPlayerToIndex()[int(player)];
    if (index >= int(m_playerKnowledge.size())) return;
    m_playerKnowledge[index].Initialize(player);
    m_tradeKnowledge.Initialize(player);
}

// Linux XP2 RVA 0x2002030
const GameCore::AI::PlayerKnowledge & CivKnowledge::GetPlayerKnowledge(GameCore::PlayerTypes player) const {
    return m_playerKnowledge[GameCore::Player::Manager::GetInstance().GetPlayerToIndex()[int(player)]];
}

// Linux XP2 RVA 0x20045e0
CivKnowledge::ArmyUnitInfo::ArmyUnitInfo(GameCore::UnitTypes unit, const GameCore::PlotCoord & location)
    : UnitType(unit), Num(1), Location(location) {}

// Linux XP2 RVA 0x1ffdbe0
AutoVariableString CivKnowledge::toString() const {
    AutoVariableString text;
    text.sprintf("Player %d, Cities: ", m_owner);
    text << m_knownCities;
    for (int player = 0; player < 64; ++player) {
        text.append_sprintf("Army %d: ", static_cast<int>(player));
        text << m_playerArmies[player];
    }
    for (int player = 0; player < 64; ++player) {
        text.append_sprintf("Player Knowledge %d: %3.1f",
        static_cast<int>(player), m_playerKnowledge[player].VictoryProgress().AsFloat());
        text.append_sprintf("War %d: %3.1f of %3.1f", m_warKnowledge[player].Opponent(),
            m_warKnowledge[player].CurrentWarScore().AsFloat(), m_warKnowledge[player].Goal().AsFloat());
    }
    text.append(" Barbs: ");
    text << m_barbarians;
    text.append("Yields & errors: ");
    text << m_yieldAverage;
    text << m_yieldError;
    return text;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x1ffdb90
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::CivKnowledge & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
