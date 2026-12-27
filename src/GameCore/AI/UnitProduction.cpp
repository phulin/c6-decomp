#include "GameCore/Definition/UnitProductionTraits.inl"
#include "GameCore/Definition/Unit_XP2Resources.inl"
#include "GameCore/AI/GlobalAiUnitEfficiency.inl"
#include "GameCore/Game/GlobalParametersUnitProduction.inl"
#include "GameCore/Definition/UnitCombatRange.inl"
#include "GameCore/Definition/UnitPseudoYield.inl"
#include "GameCore/Context/Parameters.inl"
#include "GameCore/Player/AliveIDs.inl"
#include "GameCore/Definition/UnitAiType.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/Definition/Resource.inl"
#include "GameCore/Definition/PseudoYield.inl"
#include "GameCore/Game/Instance.inl"
#include "RecycledIDContainer.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/InstanceResources.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "FixedPointT.inl"
#include "Types/Vector.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/UnitProduction.hpp"
#include "GameCore/AI/CivKnowledge.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/UnitEfficiencyManager.hpp"
#include "GameCore/AI/UnitEfficiencyInfo.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/Definition/Unit_XP2.hpp"
#include "GameCore/Definition/Unit_XP2Collection.hpp"
#include "GameCore/Game/GlobalParameters.inl"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Rules/Units/Functions.hpp"
#include "GameCore/Rules/Units/Instance.hpp"
#include "GameCore/PseudoYieldTypes.hpp"
#include "GameCore/ResourceTypes.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameCore/Utilities/WeightedVector.inl"
#include "ASL/StdLib/Sort.inl"
#include <algorithm>
#include <functional>

// The Unit collection lookups at 0x21be496 and 0x21be4cd have no unwind edge.
// Instantiate the indexed vector access before At through the name lookup.
template const GameCore::Definition::Unit*
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::Find(const char*) const;

// The final FixedPoint copy in the generated analysis records can unwind in XP2.
extern template FixedPointT<8>::FixedPointT(const FixedPointT&);

// The efficiency iteration at 0x21bfedf has an unwind edge on begin().
extern template GameCore::AI::UnitEfficiencyInfo* GameCore::AI::EfficiencyInfoList::begin();

namespace Types {
template<class T, unsigned int N, bool grow = true, unsigned int pool = 0>
using InlineVector = Vector<T, LinearAlloc::DefaultInline<T, N, grow, pool>>;
}

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_UNIT_COMBAT;
extern PseudoYieldTypes PSEUDOYIELD_UNIT_NAVAL_COMBAT;
extern PseudoYieldTypes PSEUDOYIELD_UNIT_AIR_COMBAT;
}

// Linux XP2 RVA 0x21bee70
void GameCore::AI::UnitProduction::Reset() {
    this->m_hasTargets = false;
}

// Linux XP2 RVA 0x21c0030
void GameCore::AI::UnitProduction::Init(int numFlavors) {
}

namespace GameCore::AI {

// Linux XP2 RVA 0x21bde90
UnitProduction::UnitProduction() : m_player(nullptr), m_hasTargets(false) {}

// Linux XP2 RVA 0x21bdee0
void UnitProduction::Initialize(GameCore::Player::Instance * player) {
    m_player = player;
}

// Linux XP2 RVA 0x21bdef0
void UnitProduction::Uninitialize() {
    m_player = nullptr;
}

// Linux XP2 RVA 0x21bee80
bool UnitProduction::IsReady() const {
    return m_hasTargets && m_offenseUnits.size() != 0;
}

// Linux XP2 RVA 0x20dfff0
UnitProduction::const_iterator UnitProduction::begin() const {
    return m_offenseUnits.begin();
}

// Linux XP2 RVA 0x20e0000
UnitProduction::const_iterator UnitProduction::end() const {
    return m_offenseUnits.end();
}

// Linux XP2 RVA 0x21bedf0
bool UnitProduction::OffenseSort(const GameCore::AI::UnitEfficiencyInfo & a,
                                 const GameCore::AI::UnitEfficiencyInfo & b) {
    if (a.CanBuild != b.CanBuild) return a.CanBuild;
    if (a.EfficiencyAgainstAllEnemies != b.EfficiencyAgainstAllEnemies)
        return a.EfficiencyAgainstAllEnemies > b.EfficiencyAgainstAllEnemies;
    if (a.EfficiencyAgainstEveryone != b.EfficiencyAgainstEveryone)
        return a.EfficiencyAgainstEveryone > b.EfficiencyAgainstEveryone;
    return a.MainCombatStrength > b.MainCombatStrength;
}

// Linux XP2 RVA 0x21bdf00
void UnitProduction::CalculateBestUnits() {
    EfficiencyInfoList unitList;
    uint seaDomainHash = Utilities::MakeHash("DOMAIN_SEA");
    uint civilianFormation = Utilities::MakeHash("FORMATION_CLASS_CIVILIAN");
    (void)civilianFormation;
    m_hasTargets = true;
    if (m_player == nullptr) return;

    const GameCore::Definition::UnitCollection& units = Definitions::GetUnitDefinitions();
    const auto& units_XP2 = Definitions::GetUnit_XP2Definitions();
    for (auto it = units.begin(); it != units.end(); ++it) {
        const GameCore::Definition::UnitReference unit = *it;
        UnitEfficiencyInfo unitInfo;
        GameCore::UnitTypes unitType = UnitTypes(unit->GetCollectionIndex());
        const GameCore::Definition::Unit_XP2 * const& unitDef_XP2 = units_XP2.Find(unsigned(unitType));
        bool isObsoleteUnit = Rules::Units::Get().IsUnitObsolete(unitType, *m_player);
        bool hasPrereqs = m_player->GetTechs().HasTechFor(unitType) &&
            m_player->GetCulture().HasCivicsFor(unitType);
        if (!m_player->GetUnits().CanEverTrain(unitType)) continue;
        if (isObsoleteUnit && m_player->GetUnits().GetNumUnitsOfType(unitType) <= 0) continue;
        if (!hasPrereqs && !m_player->GetSignals().NeedsUnitEfficiency.Dispatch(unitType)) continue;

        unitInfo.UnitType = unitType;
        unitInfo.MaxDamage = Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
        unitInfo.IsObsolete = isObsoleteUnit;
        unitInfo.IsRanged = unit->GetRangedCombat() > 0 || unit->GetBombard() > 0;
        unitInfo.IsNaval = unit->GetDomainHash() == seaDomainHash;
        unitInfo.HasZoneOfControl = unit->IsZoneOfControl();
        unitInfo.CivUnique = unit->GetTraitReference() != nullptr;
        unitInfo.ExcludeFromEfficiencyCalculation =
            unit->GetPseudoYieldReference() != nullptr &&
            PseudoYieldTypes(unit->GetPseudoYieldReference()->GetCollectionIndex()) != PSEUDOYIELD_UNIT_COMBAT;

        unitInfo.CanBuild = m_player->GetTechs().HasTechFor(unitType) &&
            m_player->GetCulture().HasCivicsFor(unitType) &&
            (unit->GetStrategicResourceReference() == nullptr ||
             m_player->GetResources().GetResourceAmount(
                 ResourceTypes(unit->GetStrategicResourceReference()->GetCollectionIndex()),
                 ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true) > 0);
        unitInfo.Speed = unit->GetBaseMoves();
        unitInfo.Range = unit->GetRange();
        unitInfo.MainCombatStrength = unit->GetCombat() > unit->GetRangedCombat()
            ? unit->GetCombat() : unit->GetRangedCombat();
        unitInfo.Defense = unit->GetCombat();
        unitInfo.RawEfficiency = 0;
        unitInfo.EfficiencyAgainstEveryone = 0;
        unitInfo.EfficiencyAgainstAllEnemies = 0;
        unitInfo.EfficiencyAgainstPlayer.assign(64, FixedPoint(0));
        if (unitDef_XP2 != nullptr && unitDef_XP2->GetResourceReference() != nullptr) {
            unitInfo.MaintenainceResource = ResourceTypes(unitDef_XP2->GetResourceReference()->GetCollectionIndex());
            unitInfo.NumResourceNeeded = unitDef_XP2->GetResourceMaintenanceAmount();
        }
        unitList.push_back(unitInfo);
    }

    uint numUnits = Definitions::GetUnitDefinitions().GetCount();
    const auto& efficiencies = Context::Globals::GetGame()->GetGlobalAi().GetUnitEfficiencyManager();
    const auto& knowledge = m_player->GetTargets().GetKnowledgeBase();
    ::Types::InlineVector<int, 64> numUnitsPerPlayer;
    numUnitsPerPlayer.assign(64, 0);
    ::Types::InlineVector<int, 64> playerUnitsCounted;
    playerUnitsCounted.assign(64, 0);
    int unitsCounted = 0;
    int enemyUnitsCounted = 0;

    for (uint unit = 0; unit < numUnits; ++unit) {
        if (units.At(unit)->GetCombat() == 0 ||
            Rules::Units::Get().IsUnitObsolete(UnitTypes(unit), *m_player)) continue;

        PseudoYieldTypes pseudoYieldType = units.At(unit)->GetPseudoYieldReference() != nullptr
            ? PseudoYieldTypes(units.At(unit)->GetPseudoYieldReference()->GetCollectionIndex())
            : PSEUDOYIELD_UNIT_COMBAT;
        if (pseudoYieldType != PSEUDOYIELD_UNIT_COMBAT &&
            pseudoYieldType != PSEUDOYIELD_UNIT_NAVAL_COMBAT &&
            pseudoYieldType != PSEUDOYIELD_UNIT_AIR_COMBAT) continue;

        int numTotalUnits = 0;
        int numEnemyUnits = 0;
        for (GameCore::PlayerTypes ePlayer : Player::Manager::GetInstance().GetAliveIDs()) {
            bool isEnemy = m_player->IsAtWarWith(ePlayer);
            const int numUnits = knowledge.GetNumKnownUnits(ePlayer, UnitTypes(unit));
            numTotalUnits += numUnits;
            numUnitsPerPlayer[std::size_t(int(ePlayer))] = numUnits;
            if (isEnemy) numEnemyUnits += numUnits;
        }
        if (numTotalUnits <= 0) continue;

        std::transform(numUnitsPerPlayer.begin(), numUnitsPerPlayer.end(),
                       playerUnitsCounted.begin(), playerUnitsCounted.begin(), std::plus<int>());
        unitsCounted += numTotalUnits;
        enemyUnitsCounted += numEnemyUnits;
        for (auto it = unitList.begin(); it != unitList.end(); ++it) {
            FixedPoint curEfficiency = efficiencies.GetEfficiency(UnitTypes(unit), it->UnitType);
            it->EfficiencyAgainstEveryone += curEfficiency * FixedPoint(numTotalUnits);
            it->EfficiencyAgainstAllEnemies += curEfficiency * FixedPoint(numEnemyUnits);
            for (uint i = 0; i < numUnitsPerPlayer.size(); ++i) {
                if (numUnitsPerPlayer[i] > 0)
                    it->EfficiencyAgainstPlayer[i] += curEfficiency * FixedPoint(numUnitsPerPlayer[i]);
            }
        }
    }

    if (unitsCounted == 0) {
        // XP2 resets the counts per entry, leaving them alone on an empty list.
        for (auto& unitInfo : unitList) {
            unitInfo.EfficiencyAgainstEveryone = 1;
            unitInfo.EfficiencyAgainstAllEnemies = 1;
            unitInfo.EfficiencyAgainstPlayer.assign(64, FixedPoint(1));
            unitsCounted = 1;
            enemyUnitsCounted = 1;
            playerUnitsCounted.assign(64, 1);
        }
    }

    for (UnitEfficiencyInfo& unitInfo : unitList) {
        FixedPoint effectiveCost(m_player->GetUnits().GetCost(unitInfo.UnitType));
        effectiveCost /= m_player->GetUnits().GetUnitProductionMultiplier(unitInfo.UnitType) *
            FixedPoint(m_player->GetUnits().GetExtraUnitCopy(unitInfo.UnitType) + 1);
        if (!unitInfo.HasZoneOfControl)
            effectiveCost *= FixedPoint(1.0f + Context::Globals::GetParameters()->AI_ZONE_OF_CONTROL_DISCOUNT());

        if (unitInfo.EfficiencyAgainstEveryone > FixedPoint(0)) {
            unitInfo.RawEfficiency = FixedPoint(unitsCounted) / unitInfo.EfficiencyAgainstEveryone;
            unitInfo.EfficiencyAgainstEveryone = FixedPoint(unitsCounted) / unitInfo.EfficiencyAgainstEveryone;
            if (enemyUnitsCounted > 0 && unitInfo.EfficiencyAgainstAllEnemies > FixedPoint(0))
                unitInfo.EfficiencyAgainstAllEnemies = FixedPoint(enemyUnitsCounted) / unitInfo.EfficiencyAgainstAllEnemies;
            // Linux XP2 RVA 0x21c0140
            const auto perPlayer = [](const int& count, const FixedPoint& curEfficiency) {
                return FixedPoint(count) / std::max(curEfficiency, FixedPoint(1));
            };
            std::transform(playerUnitsCounted.begin(), playerUnitsCounted.end(),
                           unitInfo.EfficiencyAgainstPlayer.begin(), unitInfo.EfficiencyAgainstPlayer.begin(),
                           perPlayer);
        }
        if (unitInfo.CivUnique) {
            unitInfo.RawEfficiency *= FixedPoint(1.25f);
            unitInfo.EfficiencyAgainstEveryone *= FixedPoint(1.25f);
            unitInfo.EfficiencyAgainstAllEnemies *= FixedPoint(1.25f);
        }
        if (unitInfo.MaintenainceResource != static_cast<ResourceTypes>(-1)) {
            const auto& playerResources = m_player->GetResources();
            FixedPoint netResource = playerResources.GetResourceAccumulationPerTurn(unitInfo.MaintenainceResource) -
                playerResources.GetUnitResourceDemandPerTurn(unitInfo.MaintenainceResource);
            if (netResource < FixedPoint(unitInfo.NumResourceNeeded)) {
                FixedPoint divisor = -netResource + FixedPoint(unitInfo.NumResourceNeeded);
                if (divisor > FixedPoint(1)) {
                    unitInfo.RawEfficiency /= divisor;
                    unitInfo.EfficiencyAgainstEveryone /= divisor;
                    unitInfo.EfficiencyAgainstAllEnemies /= divisor;
                }
            }
        }
    }

    const auto& kPlayerUnits = m_player->GetUnits();
    for (auto it = kPlayerUnits.Begin(); it != kPlayerUnits.End(); ++it) {
        GameCore::UnitTypes type = it->GetType();
        for (auto infoIt = unitList.begin(); infoIt != unitList.end(); ++infoIt) {
            if (infoIt->UnitType == type) {
                ++infoIt->NumInUse;
                break;
            }
        }
    }
    std::stable_sort(unitList.begin(), unitList.end(), OffenseSort);
    m_offenseUnits = unitList;
}

// Linux XP2 RVA 0x21bf4a0
bool UnitProduction::HasUnitAiType(GameCore::UnitTypes unit, GameCore::UnitAITypes aiType) {
    if (unit == static_cast<UnitTypes>(-1) || aiType == static_cast<UnitAITypes>(-1)) return false;
    if (!GlobalAi::IsInstanced() || !GlobalAi::Get().IsInitialized()) return false;
    return Context::Globals::GetGame()->GetGlobalAi().GetUnitEfficiencyManager().HasAiType(unit, aiType);
}

// Linux XP2 RVA 0x21bfd00
bool UnitProduction::HasUnitTagHashes(
    GameCore::UnitTypes unit,
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > desiredUnitTagHash,
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > forbiddenUnitTagHash) {
    ::Types::Vector<GameCore::UnitAITypes, ::Types::LinearAlloc::Default<1, 0> > desiredTypes;
    ::Types::Vector<GameCore::UnitAITypes, ::Types::LinearAlloc::Default<1, 0> > forbiddenTypes;
    const auto & aiTypes = Definitions::GetUnitAiTypeDefinitions();
    for (const unsigned int & desiredHash : desiredUnitTagHash) {
        // Linux XP2 RVA 0x21c0ee0
        const auto aiTypeRef = std::find_if(aiTypes.begin(), aiTypes.end(), [desiredHash](
            const GameCore::Definition::UnitAiType * const & aiType) {
            return aiType->GetAiTypeHash() == desiredHash;
        });
        if (aiTypeRef != aiTypes.end())
            desiredTypes.push_back(GameCore::UnitAITypes((*aiTypeRef)->GetCollectionIndex()));
    }
    for (const unsigned int & forbiddenHash : forbiddenUnitTagHash) {
        // Linux XP2 RVA 0x21c0f00
        const auto aiTypeRef = std::find_if(aiTypes.begin(), aiTypes.end(), [forbiddenHash](
            const GameCore::Definition::UnitAiType * const & aiType) {
            return aiType->GetAiTypeHash() == forbiddenHash;
        });
        if (aiTypeRef != aiTypes.end())
            forbiddenTypes.push_back(GameCore::UnitAITypes((*aiTypeRef)->GetCollectionIndex()));
    }

    FixedPoint bestOverallEfficiency(-1);
    FixedPoint bestEnemyEfficiency(-1);
    for (const GameCore::AI::UnitEfficiencyInfo & unitInfo : m_offenseUnits) {
        if (unitInfo.UnitType != unit) continue;
        if (unitInfo.CanBuild && !unitInfo.IsObsolete) {
            bool hasDesiredType = false;
            bool hasForbiddenType = false;
            for (const GameCore::UnitAITypes & desiredType : desiredTypes) {
                if (HasUnitAiType(unitInfo.UnitType, desiredType)) {
                    hasDesiredType = true;
                    break;
                }
            }
            for (const GameCore::UnitAITypes & forbiddenType : forbiddenTypes) {
                if (HasUnitAiType(unitInfo.UnitType, forbiddenType)) {
                    hasForbiddenType = true;
                    break;
                }
            }
            if (hasDesiredType && !hasForbiddenType) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x21bf500
GameCore::UnitTypes UnitProduction::GetBestUnitWith(unsigned int aiTypeHash) const {
    const auto& definitions = Definitions::GetUnitAiTypeDefinitions();
    const auto it = std::find_if(definitions.begin(), definitions.end(),
        [&aiTypeHash](const Definition::UnitAiType* const& definition) {
            return definition->GetAiTypeHash() == aiTypeHash;
        });
    if (it != definitions.end())
        return GetBestUnitWith(static_cast<UnitAITypes>((*it)->GetCollectionIndex()));
    return static_cast<UnitTypes>(-1);
}

// Linux XP2 RVA 0x21beea0
GameCore::UnitTypes UnitProduction::GetBestUnitWith(
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > desiredUnitTagHash,
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > forbiddenUnitTagHash,
    GameCore::PlayerTypes enemy) const {
    GameCore::UnitTypes bestType = static_cast<GameCore::UnitTypes>(-1);
    GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1> bestTypes;
    bestTypes.reserve(static_cast<unsigned int>(m_offenseUnits.size()));
    ::Types::Vector<GameCore::UnitAITypes, ::Types::LinearAlloc::Default<1, 0> > desiredTypes;
    ::Types::Vector<GameCore::UnitAITypes, ::Types::LinearAlloc::Default<1, 0> > forbiddenTypes;
    const auto & aiTypes = Definitions::GetUnitAiTypeDefinitions();
    for (const unsigned int & desiredHash : desiredUnitTagHash) {
        // Linux XP2 RVA 0x21c01a0
        const auto aiTypeRef = std::find_if(aiTypes.begin(), aiTypes.end(), [desiredHash](
            const GameCore::Definition::UnitAiType * const & aiType) {
            return aiType->GetAiTypeHash() == desiredHash;
        });
        if (aiTypeRef != aiTypes.end())
            desiredTypes.push_back(GameCore::UnitAITypes((*aiTypeRef)->GetCollectionIndex()));
    }
    for (const unsigned int & forbiddenHash : forbiddenUnitTagHash) {
        // Linux XP2 RVA 0x21c01c0
        const auto aiTypeRef = std::find_if(aiTypes.begin(), aiTypes.end(), [forbiddenHash](
            const GameCore::Definition::UnitAiType * const & aiType) {
            return aiType->GetAiTypeHash() == forbiddenHash;
        });
        if (aiTypeRef != aiTypes.end())
            forbiddenTypes.push_back(GameCore::UnitAITypes((*aiTypeRef)->GetCollectionIndex()));
    }

    EfficiencyInfoList curUnits = m_offenseUnits;
    // Linux XP2 RVA 0x21c0920
    ASL::StdLib::Sort::sort(curUnits.begin(), curUnits.end(), [enemy](
        const GameCore::AI::UnitEfficiencyInfo & a,
        const GameCore::AI::UnitEfficiencyInfo & b) {
        return OffenseSortAgainst(a, b, enemy);
    });
    FixedPoint bestOverallEfficiency(-1);
    FixedPoint bestEnemyEfficiency(-1);
    bool bestUnitIsPreferred = false;
    for (const GameCore::AI::UnitEfficiencyInfo & unitInfo : curUnits) {
        if (unitInfo.CanBuild && !unitInfo.IsObsolete) {
            bool hasDesiredType = false;
            bool hasForbiddenType = false;
            bool hasPreferredType = false;
            for (const GameCore::UnitAITypes & desiredType : desiredTypes) {
                if (HasUnitAiType(unitInfo.UnitType, desiredType)) {
                    if (Definitions::GetUnitAiTypeDefinitions()
                        .At(static_cast<unsigned int>(desiredType))->IsPriority().IsValid() &&
                        Definitions::GetUnitAiTypeDefinitions()
                        .At(static_cast<unsigned int>(desiredType))->IsPriority().Get()) {
                        hasPreferredType = true;
                    }
                    hasDesiredType = true;
                    break;
                }
            }
            for (const GameCore::UnitAITypes & forbiddenType : forbiddenTypes) {
                if (HasUnitAiType(unitInfo.UnitType, forbiddenType)) {
                    hasForbiddenType = true;
                    break;
                }
            }
            if (!hasDesiredType || hasForbiddenType || (bestUnitIsPreferred && !hasPreferredType)) continue;
            if (unitInfo.MaintenainceResource != static_cast<GameCore::ResourceTypes>(-1)) {
                const auto & playerResources = m_player->GetResources();
                if (playerResources.GetResourceAccumulationPerTurn(unitInfo.MaintenainceResource) <=
                    playerResources.GetUnitResourceDemandPerTurn(unitInfo.MaintenainceResource) +
                    playerResources.GetPowerResourceDemandPerTurn(unitInfo.MaintenainceResource)) continue;
            }
            FixedPoint efficiencyAgainstAll = unitInfo.EfficiencyAgainstEveryone;
            FixedPoint efficiencyAgainstEnemy = unitInfo.EfficiencyAgainstAllEnemies;
            if ((!bestUnitIsPreferred && hasPreferredType) ||
                (efficiencyAgainstAll > bestOverallEfficiency && efficiencyAgainstEnemy > bestEnemyEfficiency)) {
                bestType = unitInfo.UnitType;
                bestTypes.push_back(unitInfo.UnitType, 1);
                bestOverallEfficiency = efficiencyAgainstAll;
                bestEnemyEfficiency = efficiencyAgainstEnemy;
                bestUnitIsPreferred = hasPreferredType;
            }
        }
    }
    if (bestTypes.size() == 1) return bestType;
    if (bestTypes.size() > 1) return bestType;
    return static_cast<GameCore::UnitTypes>(-1);
}

// Linux XP2 RVA 0x21bf7b0
bool UnitProduction::IsUnitOfConcern(GameCore::UnitTypes unit, bool ignoreObsoleteUnits) const {
    const auto* row = std::find_if(m_offenseUnits.begin(), m_offenseUnits.end(),
        // Linux XP2 RVA 0x21c0ea0
        [unit](const UnitEfficiencyInfo& entry) { return entry.UnitType == unit; });
    return row != m_offenseUnits.end() && (!ignoreObsoleteUnits || !row->IsObsolete);
}

// Linux XP2 RVA 0x21bf840
bool UnitProduction::IsObsoleteUnitOfConcern(GameCore::UnitTypes unit) const {
    const auto* row = std::find_if(m_offenseUnits.begin(), m_offenseUnits.end(),
        // Linux XP2 RVA 0x21c0eb0
        [unit](const UnitEfficiencyInfo& entry) { return entry.UnitType == unit; });
    return row != m_offenseUnits.end() && row->IsObsolete;
}

// Linux XP2 RVA 0x21bf970
GameCore::FixedPoint UnitProduction::GetUnitEfficiency(GameCore::UnitTypes unit) const {
    const auto* row = std::find_if(m_offenseUnits.begin(), m_offenseUnits.end(),
        // Linux XP2 RVA 0x21c0ed0
        [&unit](const UnitEfficiencyInfo& entry) { return entry.UnitType == unit; });
    return row != m_offenseUnits.end() ? row->RawEfficiency : FixedPoint{0.0f};
}

// Linux XP2 RVA 0x21bfa20
void UnitProduction::CalculateBestUnitsInCity(const GameCore::City::Instance * city,
                                               GameCore::AI::EfficiencyInfoList & efficiencies) const {
    if (!city) return;
    efficiencies = m_offenseUnits;
    const auto& buildQueue = city->GetBuildQueue();
    for (auto& unitInfo : efficiencies) {
        if (unitInfo.UnitType == static_cast<UnitTypes>(-1)) continue;
        unitInfo.EfficiencyAgainstEveryone *= FixedPoint(buildQueue.GetExtraUnitCopy(unitInfo.UnitType) + 1);
        unitInfo.EfficiencyAgainstAllEnemies *= FixedPoint(buildQueue.GetExtraUnitCopy(unitInfo.UnitType) + 1);
    }
    std::stable_sort(efficiencies.begin(), efficiencies.end(), OffenseSort);
}

// Linux XP2 RVA 0x21bfc80
GameCore::UnitAITypes UnitProduction::DefaultUnitAi(GameCore::UnitTypes unit) {
    if (!GlobalAi::IsInstanced() || !GlobalAi::Get().IsInitialized()) return static_cast<UnitAITypes>(-1);
    const auto& manager = Context::Globals::GetGame()->GetGlobalAi().GetUnitEfficiencyManager();
    for (int role = 3; role >= 0; --role)
        if (manager.HasAiType(unit, UnitAITypes(role))) return UnitAITypes(role);
    return static_cast<UnitAITypes>(-1);
}

// Linux XP2 RVA 0x21c0040
bool UnitProduction::OffenseSortAgainst(const GameCore::AI::UnitEfficiencyInfo& a,
                                         const GameCore::AI::UnitEfficiencyInfo& b,
                                         GameCore::PlayerTypes enemy) {
    if (a.CanBuild != b.CanBuild) return a.CanBuild;
    if (int(enemy) != -1 &&
        a.EfficiencyAgainstPlayer[std::size_t(int(enemy))] !=
            b.EfficiencyAgainstPlayer[std::size_t(int(enemy))])
        return a.EfficiencyAgainstPlayer[std::size_t(int(enemy))] >
            b.EfficiencyAgainstPlayer[std::size_t(int(enemy))];
    if (a.EfficiencyAgainstAllEnemies != b.EfficiencyAgainstAllEnemies)
        return a.EfficiencyAgainstAllEnemies > b.EfficiencyAgainstAllEnemies;
    if (a.EfficiencyAgainstEveryone != b.EfficiencyAgainstEveryone)
        return a.EfficiencyAgainstEveryone > b.EfficiencyAgainstEveryone;
    return a.MainCombatStrength > b.MainCombatStrength;
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x21bdec0
UnitProduction::~UnitProduction() = default;

// Linux XP2 RVA 0x21bf5b0
GameCore::UnitTypes UnitProduction::GetBestUnitWith(GameCore::UnitAITypes aiType) const {
    GameCore::UnitTypes bestType = static_cast<GameCore::UnitTypes>(-1);
    GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1> bestTypes;
    bestTypes.reserve(static_cast<unsigned int>(m_offenseUnits.size()));
    FixedPoint bestOverallEfficiency(-1);
    FixedPoint bestEnemyEfficiency(-1);
    for (const GameCore::AI::UnitEfficiencyInfo & unitInfo : m_offenseUnits) {
        if (!unitInfo.CanBuild || !HasUnitAiType(unitInfo.UnitType, aiType)) continue;
        FixedPoint overallEfficiency = unitInfo.EfficiencyAgainstEveryone;
        FixedPoint enemyEfficiency = unitInfo.EfficiencyAgainstAllEnemies;
        // Scouts are worth more the faster they are.
        if (aiType == GameCore::UnitAITypes(2)) {
            overallEfficiency *= FixedPoint(unitInfo.Speed);
            enemyEfficiency *= FixedPoint(unitInfo.Speed);
        }
        if (overallEfficiency > bestOverallEfficiency && enemyEfficiency > bestEnemyEfficiency) {
            bestType = unitInfo.UnitType;
            bestTypes.push_back(unitInfo.UnitType, 1);
            bestOverallEfficiency = overallEfficiency;
            bestEnemyEfficiency = enemyEfficiency;
        }
    }
    if (bestTypes.size() == 1) return bestType;
    if (bestTypes.size() > 1) return bestType;
    return GameCore::UnitTypes(-1);
}

} // namespace GameCore::AI
