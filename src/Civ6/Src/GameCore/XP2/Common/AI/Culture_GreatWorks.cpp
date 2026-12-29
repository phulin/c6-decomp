#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.parts/GreatWorkBuildingInfo.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.parts/GreatWorkComboInfo.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatWork.parts/Building_GreatWork.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWork.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.parts/GreatWorkObjectType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkSlotType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_ValidSubType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_YieldChange.parts/GreatWork_YieldChange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/GENERALIZEDASSIGNMENT_ALGORITHM/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerOperations.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/MathAlgorithm_BoundedKnapsack.parts/BoundedKnapsack.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "au/GameCore/AI/CultureAi_GreatWorks.cpp.h"

#include <algorithm>

// XP2 unwinds the artifact vector if constructing the art vector throws at 0x20559d2.

namespace GameCore {
extern GreatWorkObjectTypes GREATWORKOBJECT_ARTIFACT;
extern GreatWorkObjectTypes GREATWORKOBJECT_HERO;
extern GreatWorkObjectTypes GREATWORKOBJECT_LANDSCAPE;
extern GreatWorkObjectTypes GREATWORKOBJECT_PORTRAIT;
extern GreatWorkObjectTypes GREATWORKOBJECT_SCULPTURE;
extern GreatWorkObjectTypes GREATWORKOBJECT_RELIGIOUS;
extern GreatWorkObjectTypes GREATWORKOBJECT_WRITING;
extern GreatWorkObjectTypes GREATWORKOBJECT_MUSIC;
extern GreatWorkObjectTypes GREATWORKOBJECT_RELIC;
extern GreatWorkObjectTypes GREATWORKOBJECT_PRODUCT;
extern PseudoYieldTypes PSEUDOYIELD_TOURISM;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2053f80
CultureAi_GreatWorks::CultureAi_GreatWorks()
    : m_doneOffTurn(false) {}

// Linux XP2 RVA 0x2054010
void CultureAi_GreatWorks::Initialize(GameCore::Player::Instance * player) {
    m_player = player;
    m_doneOffTurn = false;
    m_requests.clear();
}

// Linux XP2 RVA 0x2054050
void CultureAi_GreatWorks::DoTurnActivate() {
    m_greatWorkValues = m_workingGreatWorkValues;
}

// Linux XP2 RVA 0x2054060
void CultureAi_GreatWorks::ExecuteRequests() {
    for (const auto& request : m_requests) {
        if (GameCore::Player::Operations::Manager::CanStart(
                m_player->GetID(), request, false, nullptr)) {
            GameCore::Messages::PlayerOperation operation(m_player->GetID(), request);
            operation.Execute();
        }
    }
    m_requests.clear();
}

// Linux XP2 RVA 0x2054130
GameCore::FixedPoint CultureAi_GreatWorks::GetGreatWorkValue(
        GameCore::GreatWorkListIndex index) const {
    const int i = static_cast<int>(index);
    if (i >= 0 && i < static_cast<int>(m_greatWorkValues.size()))
        return m_greatWorkValues[i];
    return GameCore::FixedPoint{100000};
}

// Linux XP2 RVA 0x2054d10
void CultureAi_GreatWorks::Execute(const uint32) {
    using namespace GameCore::GENERALIZEDASSIGNMENT_ALGORITHM;
    using Combo = GameCore::AI::GreatWorkComboInfo;
    using BuildingVector = ::Types::Vector<GameCore::AI::GreatWorkBuildingInfo,
        ::Types::LinearAlloc::Default<1, 0>>;
    using ComboVector = ::Types::Vector<Combo, ::Types::LinearAlloc::Default<1, 0>>;
    BuildingVector buildings;
    ComboVector works;

    buildings.reserve(m_player->GetCities().GetCount() * 5);
    works.reserve(GameCore::Game::Culture::Get().GetGreatWorks().size() *
                  GameCore::Game::Culture::Get().GetGreatWorks().size());

    for (const auto& city : m_player->GetCities()) {
        for (const auto& greatWorkBuilding : city.GetBuildings().GetGreatWorkBuildings()) {
            uint slotIndex = 0;
            for (const auto* const& slotDefinition : GameCore::Definitions::GetBuildingDefinitions()
                     .At(static_cast<uint>(greatWorkBuilding.m_eBuilding))->GetGreatWorkCollection()) {
                uint buildingIndex = buildings.size();
                buildings.emplace_back(greatWorkBuilding.m_eBuilding, city.GetID(), buildingIndex,
                                       slotDefinition, m_player.get());
                for (uint slot = 0; slot < slotDefinition->GetNumSlots(); ++slot) {
                    const auto& currentSlot = greatWorkBuilding.m_kSlots[slotIndex + slot];
                    if (currentSlot.m_eGreatWorkIndex != GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM) {
                        uint workIndex = works.size();
                        works.emplace_back(currentSlot.m_eGreatWorkIndex, workIndex, buildingIndex,
                                           slotIndex + slot, m_player.get());
                    } else {
                        buildings.back().EmptySlots.push_back(slotIndex + slot);
                    }
                }
                slotIndex += slotDefinition->GetNumSlots();
            }
        }
    }

    const uint originalSize = works.size();
    for (uint i = 0; i < originalSize; ++i) {
        for (uint j = i + 1; j < originalSize; ++j) {
            const uint combinedIndex = works.size();
            if (!works[i].CanCombine(works[j]))
                continue;
            works.push_back(works[i] + works[j]);
            works.back().Index = combinedIndex;
            const Combo combinedWork = works.back();
            for (uint k = j + 1; k < originalSize; ++k) {
                if (!combinedWork.CanCombine(works[k]))
                    continue;
                works.push_back(combinedWork + works[k]);
                works.back().Index = works.size() - 1;
            }
        }
    }

    // Linux XP2 RVA 0x2056a10
    const auto profit = [&works, &buildings](uint workIndex, uint buildingIndex, uint) {
        const auto& building = buildings[buildingIndex];
        const auto& work = works[workIndex];
        bool validObjects = true;
        for (const auto& object : work.ObjectTypes) {
            bool valid = false;
            for (const auto& rule :
                    GameCore::Definitions::GetGreatWork_ValidSubTypeDefinitions()) {
                if (GameCore::GreatWorkSlotTypes(rule->GetSlotReference()->GetCollectionIndex()) ==
                        building.SlotType &&
                    GameCore::GreatWorkObjectTypes(rule->GetObjectReference()->GetCollectionIndex()) ==
                        object) {
                    valid = true;
                    break;
                }
            }
            validObjects &= valid;
        }
        if (!validObjects)
            return -1000;

        GameCore::FixedPoint score{std::max(
            0, static_cast<int>(work.GreatWorkListIndices.size()) - 1)};
        if (work.Building >= 0 && work.Building == static_cast<int>(buildingIndex))
            score += GameCore::FixedPoint{1};

        if (building.ThemedByCreator) {
            if (work.ThemedByCreator) {
                if (work.GreatWorkListIndices.size() == 3) {
                    score += (work.BaseTourismScore.ScaleByPercentage(
                                  GameCore::FixedPoint{100 + building.ThemedTourismBonus}, nullptr) +
                              work.BaseYieldScore.ScaleByPercentage(
                                  GameCore::FixedPoint{100 + building.ThemedYieldBonus}, nullptr)) *
                             GameCore::FixedPoint{static_cast<int>(work.GreatWorkListIndices.size())};
                } else {
                    score += (work.BaseTourismScore + work.BaseYieldScore) *
                             GameCore::FixedPoint{static_cast<int>(work.GreatWorkListIndices.size())};
                }
            } else {
                score += (work.BaseTourismScore + work.BaseYieldScore) *
                             GameCore::FixedPoint{static_cast<int>(
                                 work.GreatWorkListIndices.size()) -
                                 static_cast<int>(work.DuplicateCreators)} +
                         (building.NonUniqueTourismScore + building.NonUniqueYieldScore) *
                             GameCore::FixedPoint{static_cast<int>(work.DuplicateCreators)};
            }
        } else if (building.ThemedByEra) {
            if (work.ThemedByEra) {
                if (work.GreatWorkListIndices.size() == 3) {
                    score += (work.BaseTourismScore.ScaleByPercentage(
                                  GameCore::FixedPoint{100 + building.ThemedTourismBonus}, nullptr) +
                              work.BaseYieldScore.ScaleByPercentage(
                                  GameCore::FixedPoint{100 + building.ThemedYieldBonus}, nullptr)) *
                             GameCore::FixedPoint{static_cast<int>(work.GreatWorkListIndices.size())};
                } else {
                    score += (work.BaseTourismScore + work.BaseYieldScore) *
                             GameCore::FixedPoint{static_cast<int>(work.GreatWorkListIndices.size())};
                }
            } else {
                score += (work.BaseTourismScore + work.BaseYieldScore) *
                             GameCore::FixedPoint{static_cast<int>(
                                 work.GreatWorkListIndices.size()) -
                                 static_cast<int>(work.DuplicateEras)} +
                         (building.NonUniqueTourismScore + building.NonUniqueYieldScore) *
                             GameCore::FixedPoint{static_cast<int>(work.DuplicateEras)};
            }
        } else {
            score += (work.BaseTourismScore + work.BaseYieldScore) *
                     GameCore::FixedPoint{static_cast<int>(
                         work.GreatWorkListIndices.size())};
        }
        return (score - work.AssignedScore).AsInt();
    };

    // Linux XP2 RVA 0x2056fa0
    const auto weight = [&](uint workIndex, uint) {
        return works[workIndex].GreatWorkListIndices.size();
    };
    // Linux XP2 RVA 0x2057090
    const auto capacity = [&](uint buildingIndex) {
        return buildings[buildingIndex].Capacity;
    };
    // Linux XP2 RVA 0x2057170
    const auto assign = [&](uint workIndex, uint buildingIndex, uint, int) {
        const auto& work = works[workIndex];
        if (work.GreatWorkListIndices.size() == 3 &&
            (work.ThemedByCreator || work.ThemedByEra)) {
            const auto& building = buildings[buildingIndex];
            const auto delta =
                (work.BaseTourismScore * GameCore::FixedPoint{3}).ScaleByPercentage(
                    GameCore::FixedPoint{building.ThemedTourismBonus}, nullptr) +
                (work.BaseYieldScore * GameCore::FixedPoint{3}).ScaleByPercentage(
                    GameCore::FixedPoint{building.ThemedYieldBonus}, nullptr);
            for (const auto& index : work.GreatWorkListIndices) {
                for (auto& other : works) {
                    auto& indices = other.GreatWorkListIndices;
                    if (std::find(indices.begin(), indices.end(), index) != indices.end())
                        other.AssignedScore += delta;
                }
            }
        } else if (work.DuplicateCreators || work.DuplicateEras) {
            const auto& building = buildings[buildingIndex];
            const auto delta =
                (building.NonUniqueTourismScore - work.BaseTourismScore) +
                (building.NonUniqueYieldScore - work.BaseYieldScore);
            for (uint i = 0; i < work.GreatWorkListIndices.size(); ++i) {
                if (i != 0) {
                    const auto creator = std::find(work.Creators.begin(), work.Creators.end(),
                                                   work.Creators[i]);
                    const auto civilization = std::find(work.Civilizations.begin(),
                                                        work.Civilizations.end(),
                                                        work.Civilizations[i]);
                    if (i <= static_cast<uint>(creator - work.Creators.begin()) &&
                        i <= static_cast<uint>(civilization - work.Civilizations.begin()))
                        continue;
                } else {
                    continue;
                }
                for (auto& other : works) {
                    auto& indices = other.GreatWorkListIndices;
                    if (std::find(indices.begin(), indices.end(), work.GreatWorkListIndices[i]) !=
                        indices.end())
                        other.AssignedScore += delta;
                }
            }
        } else {
            for (uint i = 0; i < work.GreatWorkListIndices.size(); ++i) {
                for (auto& other : works) {
                    auto& indices = other.GreatWorkListIndices;
                    if (std::find(indices.begin(), indices.end(), work.GreatWorkListIndices[i]) !=
                        indices.end())
                        other.AssignedScore += GameCore::FixedPoint{1};
                }
            }
        }
        return 0;
    };

    // Linux XP2 RVA 0x20577d0
    const auto knapsack = [&](IntVector weights, IntVector profits, uint limit) {
        for (uint i = 0; i < works.size(); ++i)
            works[i].WorkingScore = profits[i];
        auto candidates = works;
        // Linux XP2 RVA 0x2057f30
        const auto better = [](const Combo& first, const Combo& second) {
            return first.WorkingScore > second.WorkingScore;
        };
        // Linux XP2 RVA 0x2057f10
        const auto size = [](const Combo& work) {
            return work.GreatWorkListIndices.size();
        };
        const auto last = GameCore::BOUNDEDKNAPSACK_ALGORITHM::bounded_knapsack(
            candidates.begin(), candidates.end(), limit, better, size);
        IntVector selected;
        selected.assign(weights.size(), 0);
        int order = 1;
        for (auto candidate = candidates.begin(); candidate != last; ++candidate) {
            // Linux XP2 RVA 0x2058a70
            const auto matches = [candidate](const Combo& work) {
                return work.Index == candidate->Index;
            };
            const auto found = std::find_if(works.begin(), works.end(), matches);
            const auto index = found - works.begin();
            selected[index] = order++;
        }
        return selected;
    };

    auto assignments = GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::generalized_assignment(
        works.size(), buildings.size(), [](IntVector&) {}, profit, weight, capacity,
        assign, knapsack, 1);
    for (uint i = 0; i < assignments.size(); ++i) {
        if (assignments[i] < 0)
            continue;
        const int toBuilding = assignments[i];
        auto& greatWork = works[i];
        for (auto& workIndex : greatWork.GreatWorkListIndices) {
            for (auto& ownedWork : works) {
                if (ownedWork.GreatWorkListIndices.size() > 1) break;
                if (ownedWork.GreatWorkListIndices.size() && ownedWork.GreatWorkListIndices[0] == workIndex)
                    ownedWork.GoalBuilding = toBuilding;
            }
        }
    }

    for (auto& work : works) {
        if (work.GreatWorkListIndices.size() > 1) break;
        if (work.GoalBuilding < 0 || work.GoalBuilding == work.Building) continue;

        GameCore::Player::Operations::Request request;
        Data::TypedVariantVectorMap greatWorkData;
        greatWorkData.SetVariant(0x0483191c, static_cast<int>(m_player->GetID()));
        greatWorkData.SetVariant(0x262cb79e, buildings[work.Building].CityId);
        greatWorkData.SetVariant(0x84dbad68, static_cast<int>(buildings[work.Building].BuildingType));
        greatWorkData.SetVariant(0xe5f2cf9b, buildings[work.GoalBuilding].CityId);
        greatWorkData.SetVariant(0xb18e6fa8, static_cast<int>(buildings[work.GoalBuilding].BuildingType));
        greatWorkData.SetVariant(0xdc6e26b0,
            static_cast<int>(work.GreatWorkListIndices[0]));

        if (!buildings[work.GoalBuilding].EmptySlots.empty()) {
            const int goalSlot = buildings[work.GoalBuilding].EmptySlots.back();
            greatWorkData.SetVariant(0x2baddf94, goalSlot);
            buildings[work.GoalBuilding].EmptySlots.resize(buildings[work.GoalBuilding].EmptySlots.size() - 1);
            buildings[work.Building].EmptySlots.push_back(work.OriginalSlot);
            work.OriginalSlot = goalSlot;
            work.Building = work.GoalBuilding;
        } else {
            for (auto& otherWork : works) {
                if (otherWork.GreatWorkListIndices.size() > 1) break;
                if (otherWork.Building == work.GoalBuilding && otherWork.GoalBuilding != work.GoalBuilding) {
                    greatWorkData.SetVariant(0x2baddf94, otherWork.OriginalSlot);
                    const int otherWorkSlot = otherWork.OriginalSlot;
                    otherWork.Building = work.Building;
                    otherWork.OriginalSlot = work.OriginalSlot;
                    work.Building = work.GoalBuilding;
                    work.OriginalSlot = otherWorkSlot;
                    break;
                }
            }
        }

        m_requests.push_back();
        GameCore::Player::Operations::Manager::MakeRequest(
            m_player->GetID(), GameCore::Player::Operations::Types::MOVE_GREAT_WORK,
            greatWorkData, &m_requests.back());
    }
    CalculateGreatWorkValues();
    m_doneOffTurn = true;
}

// Linux XP2 RVA 0x2055950
void CultureAi_GreatWorks::CalculateGreatWorkValues() {
    using namespace GameCore::Definitions;
    using Counts = ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>;
    struct OwnedArtifacts {
        int NumFromEra;
        Counts NumFromCiv;

        // Linux XP2 RVA 0x2058c10
        OwnedArtifacts() : NumFromEra(0) {
            NumFromCiv.assign(64, 0);
        }
        // Linux XP2 RVA 0x2058cc0
        OwnedArtifacts(OwnedArtifacts&&) = default;
        // Linux XP2 RVA 0x2058b30
        ~OwnedArtifacts() = default;
    };
    struct OwnedArt {
        int NumOfType;
        Counts NumFromCreator;

        // Linux XP2 RVA 0x2058e70
        OwnedArt() : NumOfType(0) {
            NumFromCreator.assign(GetGreatPersonIndividualDefinitions().GetCount(), 0);
        }
        // Linux XP2 RVA 0x2058f30
        OwnedArt(OwnedArt&&) = default;
        // Linux XP2 RVA 0x2058d90
        ~OwnedArt() = default;
    };

    const auto& gameGreatWorks = GameCore::Game::Culture::Get().GetGreatWorks();
    m_workingGreatWorkValues.assign(gameGreatWorks.size(), GameCore::FixedPoint{0});

    ::Types::Vector<OwnedArtifacts, ::Types::LinearAlloc::Default<1, 0>> artifacts;
    artifacts.resize(GetEraDefinitions().GetCount());
    ::Types::Vector<OwnedArt, ::Types::LinearAlloc::Default<1, 0>> art;
    art.resize(GetGreatWorkObjectTypeDefinitions().GetCount());

    for (const auto& city : m_player->GetCities()) {
        for (const auto& greatWorkBuilding : city.GetBuildings().GetGreatWorkBuildings()) {
            const auto* const& buildingDefinition = GetBuildingDefinitions().At(
                static_cast<uint>(greatWorkBuilding.m_eBuilding));
            GameCore::FixedPoint themedYieldBonus{1};
            GameCore::FixedPoint themedTourismBonus{1};
            if (buildingDefinition) {
                for (const auto* const& slotDefinition :
                        buildingDefinition->GetGreatWorkCollection()) {
                    if (!slotDefinition)
                        continue;
                    themedYieldBonus += GameCore::FixedPoint{
                        slotDefinition->GetThemingYieldMultiplier() * 0.01f};
                    themedTourismBonus += GameCore::FixedPoint{
                        slotDefinition->GetThemingTourismMultiplier() * 0.01f};
                }
            }

            const bool isThemed = city.GetBuildings().IsBuildingThemedCorrectly(
                greatWorkBuilding.m_eBuilding);
            for (const auto& greatWorkSlot : greatWorkBuilding.m_kSlots) {
                const GameCore::GreatWorkListIndex workIndex = greatWorkSlot.m_eGreatWorkIndex;
                if (static_cast<int>(workIndex) == -1)
                    continue;
                const auto& gameGreatWork = gameGreatWorks[static_cast<uint>(workIndex)];
                const auto& greatWorkDefinition = GetGreatWorkDefinitions().At(
                    static_cast<uint>(gameGreatWork.m_eType));
                for (const auto* const& yieldChange :
                        greatWorkDefinition->GetYieldChanges()) {
                    if (!yieldChange)
                        continue;
                    m_workingGreatWorkValues[static_cast<int>(workIndex)] +=
                        GameCore::AI::ValueManager::NormalizeYields(
                            GameCore::FixedPoint{yieldChange->GetYieldChange()},
                            GameCore::YieldTypes(yieldChange->GetYieldReference()->GetCollectionIndex()),
                            m_player.get()) *
                        (isThemed ? themedYieldBonus : GameCore::FixedPoint{1});
                }

                m_workingGreatWorkValues[static_cast<int>(workIndex)] +=
                    GameCore::AI::ValueManager::NormalizePseudoYields(
                        GameCore::FixedPoint{greatWorkDefinition->GetTourism()},
                        GameCore::PSEUDOYIELD_TOURISM, m_player.get(), GameCore::PlayerTypes(-1)) *
                    (isThemed ? themedTourismBonus : GameCore::FixedPoint{1});

                if (isThemed)
                    continue;
                const int objectType = static_cast<int>(
                    greatWorkDefinition->GetGreatWorkObjectReference()->GetCollectionIndex());
                if (objectType == static_cast<int>(GameCore::GREATWORKOBJECT_ARTIFACT) ||
                    objectType == static_cast<int>(GameCore::GREATWORKOBJECT_HERO)) {
                    const auto artifactCiv = gameGreatWork.m_ePlayer;
                    if (!greatWorkDefinition->GetEraReference())
                        continue;
                    const int eraIndex = static_cast<int>(
                        greatWorkDefinition->GetEraReference()->GetCollectionIndex());
                    if (eraIndex == -1)
                        continue;
                    ++artifacts[eraIndex].NumFromEra;
                    ++artifacts[eraIndex].NumFromCiv[static_cast<int>(artifactCiv)];
                } else if (objectType == static_cast<int>(GameCore::GREATWORKOBJECT_LANDSCAPE) ||
                           objectType == static_cast<int>(GameCore::GREATWORKOBJECT_PORTRAIT) ||
                           objectType == static_cast<int>(GameCore::GREATWORKOBJECT_SCULPTURE) ||
                           objectType == static_cast<int>(GameCore::GREATWORKOBJECT_RELIGIOUS)) {
                    if (!greatWorkDefinition->GetGreatPersonReference())
                        continue;
                    const int creatorIndex = static_cast<int>(
                        greatWorkDefinition->GetGreatPersonReference()->GetCollectionIndex());
                    if (creatorIndex == -1)
                        continue;
                    ++art[objectType].NumOfType;
                    ++art[objectType].NumFromCreator[creatorIndex];
                }
            }
        }
    }

    const GameCore::FixedPoint discount = m_player->GetGrandStrategicAI().GetPlayerDiscount();
    const int horizon = GameCore::Context::Globals::GetGame()->GetGlobalAi().GetHorizon(
        GameCore::AI::ValueHorizon::STANDARD);
    for (uint i = 0; i < gameGreatWorks.size(); ++i) {
        if (m_workingGreatWorkValues[i] > GameCore::FixedPoint{0}) {
            m_workingGreatWorkValues[i] = GameCore::AI::ValueManager::DiscountTimedIncomeStream(
                m_workingGreatWorkValues[i], discount, 0, horizon);
            continue;
        }

        const auto& gameGreatWork = gameGreatWorks[i];
        const auto* greatWorkDefinition = GetGreatWorkDefinitions().At(
            static_cast<uint>(gameGreatWork.m_eType));
        if (!greatWorkDefinition)
            continue;
        const int objectType = static_cast<int>(
            greatWorkDefinition->GetGreatWorkObjectReference()->GetCollectionIndex());

        if (objectType == static_cast<int>(GameCore::GREATWORKOBJECT_WRITING) ||
            objectType == static_cast<int>(GameCore::GREATWORKOBJECT_MUSIC) ||
            objectType == static_cast<int>(GameCore::GREATWORKOBJECT_RELIC) ||
            objectType == static_cast<int>(GameCore::GREATWORKOBJECT_PRODUCT)) {
            for (const auto* const& yieldChange : greatWorkDefinition->GetYieldChanges()) {
                if (!yieldChange)
                    continue;
                m_workingGreatWorkValues[i] += GameCore::AI::ValueManager::NormalizeYields(
                    GameCore::FixedPoint{yieldChange->GetYieldChange()},
                    GameCore::YieldTypes(yieldChange->GetYieldReference()->GetCollectionIndex()), m_player.get());
            }
            m_workingGreatWorkValues[i] += GameCore::AI::ValueManager::NormalizePseudoYields(
                GameCore::FixedPoint{greatWorkDefinition->GetTourism()}, GameCore::PSEUDOYIELD_TOURISM, m_player.get(),
                GameCore::PlayerTypes(-1));
        } else if (objectType == static_cast<int>(GameCore::GREATWORKOBJECT_ARTIFACT) ||
                   objectType == static_cast<int>(GameCore::GREATWORKOBJECT_HERO)) {
            for (const auto* const& yieldChange : greatWorkDefinition->GetYieldChanges()) {
                if (!yieldChange)
                    continue;
                m_workingGreatWorkValues[i] += GameCore::AI::ValueManager::NormalizeYields(
                    GameCore::FixedPoint{yieldChange->GetYieldChange()},
                    GameCore::YieldTypes(yieldChange->GetYieldReference()->GetCollectionIndex()), m_player.get());
            }
            m_workingGreatWorkValues[i] += GameCore::AI::ValueManager::NormalizePseudoYields(
                GameCore::FixedPoint{greatWorkDefinition->GetTourism()}, GameCore::PSEUDOYIELD_TOURISM, m_player.get(),
                GameCore::PlayerTypes(-1));
            const auto artifactCiv = gameGreatWork.m_ePlayer;
            if (greatWorkDefinition->GetEraReference()) {
                const int eraIndex = static_cast<int>(
                    greatWorkDefinition->GetEraReference()->GetCollectionIndex());
                if (eraIndex != -1) {
                    if (!artifacts[eraIndex].NumFromEra ||
                        artifacts[eraIndex].NumFromCiv[static_cast<int>(artifactCiv)] > 0)
                        m_workingGreatWorkValues[i] *= GameCore::FixedPoint{0.5f};
                    else if (artifacts[eraIndex].NumFromEra >= 2)
                        m_workingGreatWorkValues[i] *= GameCore::FixedPoint{2};
                }
            }
        } else {
            for (const auto* const& yieldChange : greatWorkDefinition->GetYieldChanges()) {
                if (!yieldChange)
                    continue;
                m_workingGreatWorkValues[i] += GameCore::AI::ValueManager::NormalizeYields(
                    GameCore::FixedPoint{yieldChange->GetYieldChange()},
                    GameCore::YieldTypes(yieldChange->GetYieldReference()->GetCollectionIndex()), m_player.get());
            }
            m_workingGreatWorkValues[i] += GameCore::AI::ValueManager::NormalizePseudoYields(
                GameCore::FixedPoint{greatWorkDefinition->GetTourism()}, GameCore::PSEUDOYIELD_TOURISM, m_player.get(),
                GameCore::PlayerTypes(-1));
            if (greatWorkDefinition->GetGreatPersonReference()) {
                const int creatorIndex = static_cast<int>(
                    greatWorkDefinition->GetGreatPersonReference()->GetCollectionIndex());
                if (creatorIndex != -1) {
                    if (!art[objectType].NumOfType || art[objectType].NumFromCreator[creatorIndex] > 0)
                        m_workingGreatWorkValues[i] *= GameCore::FixedPoint{0.5f};
                    else if (art[objectType].NumOfType >= 2)
                        m_workingGreatWorkValues[i] *= GameCore::FixedPoint{2};
                }
            }
        }

        m_workingGreatWorkValues[i] = GameCore::AI::ValueManager::DiscountTimedIncomeStream(
            m_workingGreatWorkValues[i], discount, 0, horizon);
    }
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x2053ef0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::CultureAi_GreatWorks & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
