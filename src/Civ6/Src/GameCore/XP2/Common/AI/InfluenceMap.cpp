#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"

#include "Reconstruction/inc/Libraries.hpp"

namespace Platform { class CriticalSection; }

namespace GameCore::AI {

using AvailableUnitsVector = ::Types::Vector<std::int64_t, ::Types::LinearAlloc::Default<1, 0> >;

using InfluenceVector = ::Types::Vector<short, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::AI

namespace GameCore::Unit { class Instance; }

namespace GameCore::AI {

using UnitVector = ::Types::Vector<const GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::AI {

class UnitInfluenceJob : public ::Platform::Job {
    GameCore::PlayerTypes m_eForPlayer;
    GameCore::AI::UnitVector * m_paUnits;
    GameCore::AI::AvailableUnitsVector * m_paAvailableUnits;
    GameCore::AI::InfluenceVector * m_paInfluence;
    GameCore::AI::InfluenceVector * m_paReligiousInfluence;
    ::Platform::CriticalSection * m_pkInfluenceLock;
public:
    // XP2 declaration 0x2142af0
    UnitInfluenceJob();
    // XP2 declaration 0x2142b20
    void Intialize(GameCore::PlayerTypes eForPlayer, GameCore::AI::UnitVector * paUnits, GameCore::AI::AvailableUnitsVector * paAvailableUnits, GameCore::AI::InfluenceVector * paInfluence, GameCore::AI::InfluenceVector * paReligiousInfluence, ::Platform::CriticalSection * pkInfluenceLock);
    // XP2 declaration 0x21434c0
    virtual void Execute(const uint32 nThreadID);
    // XP2 declaration 0x2142b40
    void ExecuteIndex(uint uiIndex);
};

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "CivTech/Libs/Platform/Windows/Platform_CriticalSection.h"

#include <algorithm>

namespace GameCore::AI {

// Linux XP2 RVA 0x2142b20
inline void UnitInfluenceJob::Intialize(GameCore::PlayerTypes eForPlayer, UnitVector * paUnits,
                                        AvailableUnitsVector * paAvailableUnits, InfluenceVector * paInfluence,
                                        InfluenceVector * paReligiousInfluence,
                                        Platform::CriticalSection * pkInfluenceLock) {
    m_eForPlayer = eForPlayer;
    m_paUnits = paUnits;
    m_paAvailableUnits = paAvailableUnits;
    m_paInfluence = paInfluence;
    m_paReligiousInfluence = paReligiousInfluence;
    m_pkInfluenceLock = pkInfluenceLock;
}

// Linux XP2 RVA 0x2142b40
inline void UnitInfluenceJob::ExecuteIndex(uint uiIndex) {
    const Unit::Instance * pkEnemyUnit = m_paUnits->at(uiIndex);
    int movesRemaining = pkEnemyUnit->GetRange();
    [[maybe_unused]] int range = pkEnemyUnit->GetMaxMoves();
    bool isReligiousCombat = false;
    short combatValue;
    if (pkEnemyUnit->GetBombardCombat() > 0) {
        combatValue = pkEnemyUnit->GetCombat(false) > pkEnemyUnit->GetBombardCombat() -
            Context::Globals::GetParameters()->COMBAT_BOMBARD_VS_UNIT_STRENGTH_MODIFIER()
            ? pkEnemyUnit->GetCombat(false)
            : pkEnemyUnit->GetBombardCombat() -
                Context::Globals::GetParameters()->COMBAT_BOMBARD_VS_UNIT_STRENGTH_MODIFIER();
    } else {
        combatValue = pkEnemyUnit->GetCombat(false) > pkEnemyUnit->GetRangedCombat()
            ? pkEnemyUnit->GetCombat(false) : pkEnemyUnit->GetRangedCombat();
    }
    if (pkEnemyUnit->GetReligion().GetSpreadCharges() > 0) {
        combatValue = pkEnemyUnit->GetReligion().GetReligiousStrength();
        isReligiousCombat = true;
    }

    int combatRange = pkEnemyUnit->GetRange();
    const PlotCoord unitLocation = pkEnemyUnit->GetLocation();
    Planning::PlotsOnly movablePlots;
    const Map::Instance & map = Map::GetInstance();
    const DomainTypes eDomain = pkEnemyUnit->GetDomain();
    if (eDomain == static_cast<DomainTypes>(1)) {
        if (m_pkInfluenceLock)
            m_pkInfluenceLock->Enter();
        for (int dX = -combatRange; dX <= combatRange; ++dX) {
            for (int dY = -combatRange; dY <= combatRange; ++dY) {
                const int iPlotIndex = map.GetPlotIndexFromDeltaWithRangeCheck(
                    unitLocation, dX, dY, combatRange);
                if (iPlotIndex >= 0)
                    m_paInfluence->at(iPlotIndex) += combatValue;
            }
        }
        if (m_pkInfluenceLock)
            m_pkInfluenceLock->Leave();
    } else {
        movablePlots.Initialize(pkEnemyUnit, movesRemaining > 0, 1);
        Formation::Movement::BreadthFirstSearch(pkEnemyUnit->GetFormation(), movablePlots,
                                                 true, 1, 0x311);
        PlotCoordVector shootablePlots;
        shootablePlots.reserve(36);
        for (PlotCoord & plotCoord : movablePlots) {
            const int curDistance = map.GetPlotDistance(plotCoord, unitLocation);
            (void)curDistance;
            for (int dX = -combatRange; dX <= combatRange; ++dX) {
                for (int dY = -combatRange; dY <= combatRange; ++dY) {
                    const Map::Plot::Instance * rangedPlot = map.GetPlotFromDeltaWithRangeCheck(
                        plotCoord, dX, dY, combatRange);
                    if (!rangedPlot)
                        continue;
                    if (std::find(movablePlots.begin(), movablePlots.end(), rangedPlot->GetLocation()) !=
                        movablePlots.end())
                        continue;
                    if (std::find(shootablePlots.begin(), shootablePlots.end(), rangedPlot->GetLocation()) ==
                        shootablePlots.end())
                        shootablePlots.push_back(rangedPlot->GetLocation());
                }
            }
        }

        if (pkEnemyUnit->GetCombatModifiers().CanConductRaid()) {
            // Linux XP2 RVA 0x21437b0
            const auto checkForCoast = [&shootablePlots](const Map::Plot::Instance * pkPlot) {
                if (!pkPlot->IsWater() &&
                    std::find(shootablePlots.begin(), shootablePlots.end(), pkPlot->GetLocation()) ==
                        shootablePlots.end()) {
                    shootablePlots.push_back(pkPlot->GetLocation());
                }
            };
            for (const PlotCoord & plotCoord : movablePlots)
                map.IterateRing(plotCoord, 1, checkForCoast);
        }

        if (m_pkInfluenceLock)
            m_pkInfluenceLock->Enter();
        for (PlotCoord & plotCoord : movablePlots) {
            if (!isReligiousCombat)
                m_paInfluence->at(map.GetPlotIndex(plotCoord)) += combatValue;
            else
                m_paReligiousInfluence->at(map.GetPlotIndex(plotCoord)) += combatValue;
        }
        for (PlotCoord & plotCoord : shootablePlots)
            m_paInfluence->at(map.GetPlotIndex(plotCoord)) += static_cast<short>(combatValue);
        if (m_pkInfluenceLock)
            m_pkInfluenceLock->Leave();
    }
}

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_RangeAttack.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_BitField.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"

namespace GameCore::AI {
inline UnitInfluenceJob::UnitInfluenceJob() {
    m_pkInfluenceLock = nullptr;
    m_paUnits = nullptr;
    m_paAvailableUnits = nullptr;
    m_paInfluence = nullptr;
}
}

#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"
#include <algorithm>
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

// Linux XP2 RVA 0x2141de0
int InfluenceMap::GetReligiousInfluence(int index) const {
    const unsigned size = m_religiousInfluence.get().size();
    if (index >= 0 && size > 0 && index < m_religiousInfluence.get().size())
        return m_religiousInfluence.get()[index];
    return 0;
}

} // namespace GameCore::AI
