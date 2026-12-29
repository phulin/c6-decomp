#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/InfluenceMap.cpp.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.parts/UnitInfluenceJob.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_RangeAttack.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.parts/MovementAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "CivTech/Libs/Platform/Windows/Platform_CriticalSection.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "au/GameCore/AI/InfluenceMap.cpp.h"
#include <algorithm>
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/ConductRaid.inl"
#include "au/GameCore/AI/UnitInfluenceJob.cpp.h"
#include "Reconstruction/src/Platform/CompareExchange.hpp"

namespace Serialization {

// Linux XP2 RVA 0x2140e00
OStream& operator<<(OStream& stream, const GameCore::AI::InfluenceMap& value) {
    const unsigned int version = 2;
    stream << version;
    stream << value.m_influence;
    stream << value.m_religiousInfluence;
    return stream;
}

// Linux XP2 RVA 0x2140e50
IStream& operator>>(IStream& stream, GameCore::AI::InfluenceMap& value) {
    unsigned int version;
    stream >> version;
    stream >> value.m_influence;
    ReadVersioned(stream, value.m_religiousInfluence, version, 2, value.m_religiousInfluence);
    return stream;
}

} // namespace Serialization

namespace GameCore::AI {

// Linux XP2 RVA 0x2140eb0
InfluenceMap::InfluenceMap()
    : m_syncArchive(*this, AutoVariableString("AI::InfluenceMap"), AutoVariable::GetSyncManager()),
      m_player(nullptr),
      m_influence("m_influence", m_syncArchive),
      m_religiousInfluence("m_religiousInfluence", m_syncArchive) {}

// Linux XP2 RVA 0x2140fe0
InfluenceMap::~InfluenceMap() {
    Uninitialize();
}

// Linux XP2 RVA 0x21411b0
void InfluenceMap::Allocate() {
    if (Context::Globals::GetMap()) {
        const int numPlots = Context::Globals::GetMap()->GetPlotCount();
        if (numPlots > 0) {
            m_influence.edit().assign(static_cast<unsigned>(numPlots), 0);
            m_religiousInfluence.edit().assign(static_cast<unsigned>(numPlots), 0);
        }
    }
}

// Linux XP2 RVA 0x2141060
void InfluenceMap::Uninitialize() {
    m_syncArchive.SetID(0xffffffffu);
    m_influence.edit().clear();
    if (m_player)
        Context::Globals::GetGame()->GetSignals().OnUnitDestroyed.Unsubscribe(m_unitDiedHandle);
    m_player = nullptr;
}

// Linux XP2 RVA 0x21410c0
void InfluenceMap::Initialize(GameCore::Player::Instance * player) {
    Uninitialize();
    m_syncArchive.SetID(Player::ComponentID(player->GetID(), 0, Player::ComponentID::AI_INFLUENCEMAP).GetBits());
    m_player = player;
    m_unitDiedHandle = Context::Globals::GetGame()->GetSignals().OnUnitDestroyed.Subscribe(
        // Linux XP2 RVA 0x21425b0
        [this](Unit::Instance *) {
            if (m_player->IsHuman() && m_player->IsTurnActive())
                UpdateInfluenceMap();
        });
}

// Linux XP2 RVA 0x2141d50
uint InfluenceMap::NumCells() const {
    return m_influence.get().size();
}

// Linux XP2 RVA 0x2142490
bool InfluenceMap::ShouldIgnoreCity(const GameCore::City::Instance & city) const {
    const auto& visibility = Context::Globals::GetPlayerVisibility(m_player->GetID());
    return !visibility.IsVisible(city.GetPlot()->GetIndex());
}

// Linux XP2 RVA 0x2141230
void InfluenceMap::UpdateInfluenceMap() {
    if (m_influence.get().size() == 0 || m_religiousInfluence.get().size() == 0)
        Allocate();

    const Map::Instance& map = Context::Globals::GetGame()->GetMap();
    const int numPlots = map.GetPlotCount();
    std::fill(m_influence.edit().begin(), m_influence.edit().end(), 0);
    std::fill(m_religiousInfluence.edit().begin(), m_religiousInfluence.edit().end(), 0);

    for (PlayerTypes ePlayer : Player::Manager::GetInstance().GetAliveIDs()) {
        const Player::Instance& enemyPlayer = Context::Globals::GetPlayer(ePlayer);
        if (ShouldIgnorePlayer(enemyPlayer))
            continue;

        {
            UnitVector aUnits;
            for (auto it = enemyPlayer.GetUnits().Begin(); it != enemyPlayer.GetUnits().End(); ++it) {
                const Unit::Instance& enemyUnit = *it;
                if (!ShouldIgnoreUnit(enemyUnit))
                    aUnits.push_back(&enemyUnit);
            }

            const uint uiWorkSize = aUnits.size();
            if (uiWorkSize > 0) {
                Game::GetInstance().IncrementGameStateLock();
                uint uiThreadCount = Formation::Movement::GetInstance().GetMaxPathFinders();
                uiThreadCount = std::min(uiWorkSize, uiThreadCount);
                if (uiThreadCount <= 1) {
                    UnitInfluenceJob kJob;
                    kJob.Intialize(m_player->GetID(), &aUnits, nullptr, &m_influence.edit(),
                                   &m_religiousInfluence.edit(), nullptr);
                    for (uint uiIndex = 0; uiIndex < aUnits.size(); ++uiIndex)
                        kJob.ExecuteIndex(uiIndex);
                } else {
                    AvailableUnitsVector aAvailableUnits;
                    aAvailableUnits.resize(aUnits.size(), 0);
                    ::Types::Vector<UnitInfluenceJob, ::Types::LinearAlloc::Default<1, 0> > kJobs;
                    kJobs.resize(uiThreadCount);
                    Platform::CriticalSection kInfluenceLock;
                    for (auto& kJob : kJobs)
                        kJob.Intialize(m_player->GetID(), &aUnits, &aAvailableUnits, &m_influence.edit(),
                                       &m_religiousInfluence.edit(), &kInfluenceLock);

                    GlobalAi& globalAi = Game::GetInstance().GetGlobalAi();
                    for (uint uiJobInstance = 1; uiJobInstance < kJobs.size(); ++uiJobInstance)
                        globalAi.SubmitJob(kJobs[uiJobInstance], "AI Influence Map");
                    globalAi.RunJobs();
                    kJobs[0].Execute(0);
                    globalAi.WaitForJobs();
                }
                Game::GetInstance().DecrementGameStateLock();
            }
        }

        for (auto districtIt = enemyPlayer.GetDistricts().Begin();
             districtIt != enemyPlayer.GetDistricts().End(); ++districtIt) {
            const District::Instance& enemyDistrict = *districtIt;
            if (ShouldIgnoreDistrict(enemyDistrict))
                continue;

            const Map::Plot::Instance* curPlot = enemyDistrict.GetPlot();
            if (enemyDistrict.GetDefenseStrength(false) > FixedPointT<8>(0))
                m_influence.edit()[curPlot->GetIndex()] += enemyDistrict.GetDefenseStrength(false).AsInt();

            if (enemyDistrict.CanAttack()) {
                const short attackValue = static_cast<short>(enemyDistrict.GetAttackStrength(false).AsInt());
                const int attackRange = enemyDistrict.GetAttackRange();
                for (int dX = -attackRange; dX <= attackRange; ++dX) {
                    for (int dY = -attackRange; dY <= attackRange; ++dY) {
                        const Map::Plot::Instance* rangedPlot = map.GetPlotFromDeltaWithRangeCheck(
                            curPlot->GetLocation(), dX, dY, attackRange);
                        if (rangedPlot && (dX != 0 || dY != 0))
                            m_influence.edit()[rangedPlot->GetIndex()] += attackValue;
                    }
                }
            } else {
                // Linux XP2 RVA 0x21426b0
                map.IterateRing(curPlot, 1, [this](const Map::Plot::Instance* plot) {
                    ++m_influence.edit()[plot->GetIndex()];
                });
            }
        }
    }

    const Player::Districts& kPlayerDistricts = m_player->GetDistricts();
    for (auto districtIt = kPlayerDistricts.Begin(); districtIt != kPlayerDistricts.End(); ++districtIt) {
        const District::Instance& myDistrict = *districtIt;
        const Map::Plot::Instance* curPlot = myDistrict.GetPlot();
        if (myDistrict.GetDefenseStrength(false) > FixedPointT<8>(0))
            m_influence.edit()[curPlot->GetIndex()] = 0;

        if (myDistrict.CanAttack()) {
            const PlotCoord & location = myDistrict.GetLocation();
            const short attackValue = static_cast<short>(myDistrict.GetAttackStrength(false).AsInt());
            const int attackRange = myDistrict.GetAttackRange();
            // Linux XP2 RVA 0x21427f0
            auto reduceInfluenceForCityAttack = [this, attackValue, location](const Map::Plot::Instance* plot) {
                if (plot->GetLocation() != location) {
                    if (m_influence.get().at(plot->GetIndex()) > 0) {
                        short influence = 1;
                        if (m_influence.get().at(plot->GetIndex()) - attackValue > 1)
                            influence = m_influence.get().at(plot->GetIndex()) - attackValue;
                        m_influence.edit()[plot->GetIndex()] = influence;
                    }
                }
            };
            map.IterateNeighbors(curPlot, attackRange, reduceInfluenceForCityAttack);
        }
    }

    for (int i = 0; i < numPlots; ++i) {
        const FeatureTypes plotFeature = map.GetPlot(i)->GetFeatureType();
        if (plotFeature != static_cast<FeatureTypes>(-1))
            m_influence.edit()[i] += Definitions::GetFeatureDefinitions().At(static_cast<uint>(plotFeature))->GetDangerValue();
    }
}

// Linux XP2 RVA 0x2141bf0
bool InfluenceMap::ShouldIgnorePlayer(const GameCore::Player::Instance & player) const {
    return !player.IsAtWarWith(m_player->GetID());
}

// Linux XP2 RVA 0x2141c10
bool InfluenceMap::ShouldIgnoreUnit(const GameCore::Unit::Instance & unit) const {
    const auto& visibility = Context::Globals::GetPlayerVisibility(m_player->GetID());
    if (!unit.IsDelayedDeath() && unit.IsCombat() && unit.GetLocation().IsValid() &&
        visibility.IsVisible(&unit)) {
        return false;
    }
    return true;
}

// Linux XP2 RVA 0x2141c80
bool InfluenceMap::ShouldIgnoreDistrict(const GameCore::District::Instance & district) const {
    const auto& visibility = Context::Globals::GetPlayerVisibility(m_player->GetID());
    return !visibility.IsVisible(district.GetPlot()->GetIndex());
}

// Linux XP2 RVA 0x2141d60
int InfluenceMap::GetInfluence(int index) const {
    const unsigned size = m_influence.get().size();
    if (size > 0 && index >= 0 && index < m_influence.get().size())
        return m_influence.get()[index];
    return 0;
}

// Linux XP2 RVA 0x2141db0
int InfluenceMap::GetInfluence(const GameCore::PlotCoord & plot) const {
    return GetInfluence(Context::Globals::GetMap()->GetPlotIndex(plot));
}

// Linux XP2 RVA 0x2141e30
const Map::Plot::Instance* InfluenceMap::GetSafestMovePlotFor(Unit::Instance* unit, FixedPointT<8>,
    const LocationVector* excludedPlots, bool canSwap, PlotCoord goal, int needMovesLeft) const {
    int lowestDanger = 0;
    bool resultHasZeroDangerMove = false;
    bool resultInTerritory = false;
    bool resultInCity = false;
    int resultDistFromStart = 0;
    bool resultInWater = false;
    FixedPointT<8> movesRemaining(0);
    int distToGoal = -1;
    const auto* map = Context::Globals::GetMap();
    const Map::Plot::Instance* bestPlot = nullptr;
    const auto* movePlots = unit->GetAiPlanner();
    if (!movePlots) return nullptr;
    const PlotCoord unitLocation = unit->GetLocation();
    const auto& falloutManager = Game::Fallout::Manager::Get();
    const bool useReligiousInfluence = unit->GetReligion().GetSpreadCharges() > 0;

    for (const auto& loc : *movePlots) {
        if (loc.NumTurns > 1 || (excludedPlots &&
            std::find(excludedPlots->begin(), excludedPlots->end(), loc.ReachablePosition) != excludedPlots->end()) ||
            loc.MovesRemaining < FixedPointT<8>(needMovesLeft))
            continue;
        const auto* evalPlot = map->GetPlot(loc.ReachablePosition);
        if (falloutManager.HasFallout(evalPlot->GetIndex())) continue;

        const auto plotOwner = evalPlot->GetCityAttributes().GetWorkingCity().GetPlayer();
        const auto plotDistrict = evalPlot->GetCityAttributes().GetDistrictType();
        const auto& plotUnits = map->GetUnits().GetUnits(loc.ReachablePosition, unit->GetLocationLayer());
        bool hasEnemyCombatUnit = false;
        if ((!canSwap && Unit::Placement::GetFriendlyUnitsOfTypeCount(unit->GetFormation(), plotUnits, false) != 0) ||
            (Unit::Placement::HasVisibleEnemyUnit(unit->GetFormation(), plotUnits, &hasEnemyCombatUnit) &&
             hasEnemyCombatUnit))
            continue;

        int danger = GetInfluence(evalPlot->GetIndex());
        if (useReligiousInfluence)
            danger += GetReligiousInfluence(evalPlot->GetIndex());
        const bool isZeroDanger = danger <= 0;
        const bool isInCity = plotOwner == unit->GetOwner() && plotDistrict != static_cast<DistrictTypes>(-1) &&
            Definitions::GetDistrictDefinitions().At(static_cast<uint>(plotDistrict))->GetHitPoints().IsValid();
        const bool isInTerritory = evalPlot->GetOwner() == unit->GetOwner();
        const bool isInWater = evalPlot->IsWater();
        const int distFromStart = map->GetPlotDistance(unit->GetLocation(), loc.ReachablePosition);
        bool updateBestValue = false;
        if (!bestPlot) {
            updateBestValue = true;
        } else if (!resultInWater && unit->GetCombat(true) == 0 &&
                   unit->GetFormation()->GetUnitCount() == 1 && isInWater && danger > 0) {
            updateBestValue = false;
        } else if (isInCity) {
            if (!resultInCity || danger < lowestDanger)
                updateBestValue = true;
        } else if (isZeroDanger && !resultInCity) {
            if (!resultHasZeroDangerMove || (!resultInTerritory && isInTerritory) ||
                loc.MovesRemaining < movesRemaining) updateBestValue = true;
        } else if (isInTerritory) {
            if (!resultHasZeroDangerMove && !resultInCity &&
                (!resultInTerritory || danger < lowestDanger ||
                 (danger == lowestDanger && loc.MovesRemaining < movesRemaining)))
                updateBestValue = true;
        } else if (goal.IsValid() &&
                   (distToGoal < 0 || map->GetPlotDistance(loc.ReachablePosition, goal) < distToGoal) &&
                   (unit->GetCombat(false) > 0 || map->GetPlotDistance(loc.ReachablePosition, goal) > 0)) {
            updateBestValue = true;
        } else if (danger < lowestDanger) {
            updateBestValue = true;
        } else if (danger == lowestDanger && distFromStart > resultDistFromStart) {
            updateBestValue = true;
        }
        if (updateBestValue) {
            movesRemaining = loc.MovesRemaining;
            if (goal.IsValid()) distToGoal = map->GetPlotDistance(loc.ReachablePosition, goal);
            bestPlot = evalPlot;
            resultDistFromStart = distFromStart;
            resultInWater = isInWater;
            resultInCity = isInCity;
            resultInTerritory = isInTerritory;
            resultHasZeroDangerMove = isZeroDanger;
            lowestDanger = danger;
        }
    }
    return bestPlot;
}

} // namespace GameCore::AI

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x21434c0
void UnitInfluenceJob::Execute(const uint32) {
    const uint uiCount = m_paAvailableUnits->size();
    for (uint uiIndex = 0; uiIndex < uiCount; ++uiIndex) {
        if (Platform::CompareExchange(
                reinterpret_cast<volatile int *>(&m_paAvailableUnits->at(uiIndex)), 1, 0) == 0)
            ExecuteIndex(uiIndex);
    }
}

} // namespace GameCore::AI
