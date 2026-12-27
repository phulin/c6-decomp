#include "FixedPointT.inl"
#include "GameCore/Definition/Building_XP2.inl"
#include "GameCore/AI/CivArmyKnowledge.inl"
#include "GameCore/Definition/BuildingPower.inl"
#include "GameCore/Definition/BuildingPlacement.inl"
#include "GameCore/Definition/Building.inl"
#include "GameCore/Definition/DistrictTypeHash.inl"
#include "GameCore/Definition/District.inl"
#include "GameCore/Definition/DistrictPlacement.inl"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/Definition/UnitPromotionClass.inl"
#include "GameCore/Definition/UnitPromotionClassReference.inl"
#include "GameCore/AI/ArmyKnowledge.hpp"
#include "GameCore/AI/CivKnowledge.hpp"
#include "GameCore/AI/CivicAnalysis.hpp"
#include "GameCore/AI/CongressSupport.hpp"
#include "GameCore/AI/Espionage.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/City/BuildingTypeArray.hpp"
#include "GameCore/City/CityHexspace.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatWorkObjectType.inl"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Strategy.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Victory.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/IndexList.inl"
#include "GameCore/IndexListDestructor.inl"
#include "Types/ptr64.inl"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Manager.inl"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "RecycledIDContainer.inl"
#include "GameCore/Definition/BuildingTraits.inl"
#include "au/GameCore/AI/CongressSupport.cpp.h"

#include <algorithm>
#include <limits>
#include <map>
#include <utility>

namespace GameCore::AI {

// Linux XP2 RVA 0x209c9e0
CongressSupport::CongressSupport() = default;

// Linux XP2 RVA 0x209ca10
void CongressSupport::Initialize() {
    {
        auto slot = Message::Slot(this, &CongressSupport::BorderControlTarget);
        const uint hash = Utilities::MakeHash("BorderControlTarget");
        m_selectorFunctions[hash] = std::move(slot);
    }
    {
        auto slot = Message::Slot(this, &CongressSupport::District);
        const uint hash = Utilities::MakeHash("District");
        m_selectorFunctions[hash] = std::move(slot);
    }
    {
        auto slot = Message::Slot(this, &CongressSupport::FeatureType);
        const uint hash = Utilities::MakeHash("FeatureType");
        m_selectorFunctions[hash] = std::move(slot);
    }
    {
        auto slot = Message::Slot(this, &CongressSupport::Government);
        const uint hash = Utilities::MakeHash("Government");
        m_selectorFunctions[hash] = std::move(slot);
    }
    {
        auto slot = Message::Slot(this, &CongressSupport::GreatPersonClass);
        const uint hash = Utilities::MakeHash("GreatPersonClass");
        m_selectorFunctions[hash] = std::move(slot);
    }
    {
        auto slot = Message::Slot(this, &CongressSupport::GreatPersonPatronage);
        const uint hash = Utilities::MakeHash("GreatPersonPatronage");
        m_selectorFunctions[hash] = std::move(slot);
    }
    {
        auto slot = Message::Slot(this, &CongressSupport::GreatWorkObjectType);
        const uint hash = Utilities::MakeHash("GreatWorkObjects");
        m_selectorFunctions[hash] = std::move(slot);
    }
    {
        auto slot = Message::Slot(this, &CongressSupport::GrievancesType);
        const uint hash = Utilities::MakeHash("GrievancesType");
        m_selectorFunctions[hash] = std::move(slot);
    }
    {
        auto slot = Message::Slot(this, &CongressSupport::MigrationTarget);
        const uint hash = Utilities::MakeHash("MigrationTarget");
        m_selectorFunctions[hash] = std::move(slot);
    }
    {
        auto slot = Message::Slot(this, &CongressSupport::MinorCivBonus);
        const uint hash = Utilities::MakeHash("MinorCivBonus");
        m_selectorFunctions[hash] = std::move(slot);
    }
    {
        auto slot = Message::Slot(this, &CongressSupport::MostCommonLuxury);
        const uint hash = Utilities::MakeHash("MostCommonLuxury");
        m_selectorFunctions[hash] = std::move(slot);
    }
    {
        auto slot = Message::Slot(this, &CongressSupport::PlayerOrDiploLeader);
        const uint hash = Utilities::MakeHash("PlayerOrDiploLeader");
        m_selectorFunctions[hash] = std::move(slot);
    }
    {
        auto slot = Message::Slot(this, &CongressSupport::Policy);
        const uint hash = Utilities::MakeHash("Policy");
        m_selectorFunctions[hash] = std::move(slot);
    }
    {
        auto slot = Message::Slot(this, &CongressSupport::PowerBuilding);
        const uint hash = Utilities::MakeHash("PowerBuilding");
        m_selectorFunctions[hash] = std::move(slot);
    }
    {
        auto slot = Message::Slot(this, &CongressSupport::Project);
        const uint hash = Utilities::MakeHash("Project");
        m_selectorFunctions[hash] = std::move(slot);
    }
    {
        auto slot = Message::Slot(this, &CongressSupport::ReligiousTarget);
        const uint hash = Utilities::MakeHash("ReligiousTarget");
        m_selectorFunctions[hash] = std::move(slot);
    }
    {
        auto slot = Message::Slot(this, &CongressSupport::SpyOperation);
        const uint hash = Utilities::MakeHash("SpyOperationType");
        m_selectorFunctions[hash] = std::move(slot);
    }
    {
        auto slot = Message::Slot(this, &CongressSupport::TradingPartners);
        const uint hash = Utilities::MakeHash("TradingPartners");
        m_selectorFunctions[hash] = std::move(slot);
    }
    {
        auto slot = Message::Slot(this, &CongressSupport::UnitBuildYield);
        const uint hash = Utilities::MakeHash("UnitBuildYield");
        m_selectorFunctions[hash] = std::move(slot);
    }
    {
        auto slot = Message::Slot(this, &CongressSupport::UnitPromotionClass);
        const uint hash = Utilities::MakeHash("UnitPromotionType");
        m_selectorFunctions[hash] = std::move(slot);
    }
}

// Linux XP2 RVA 0x209fdf0
void CongressSupport::Uninitialize() {
    m_selectorFunctions.clear();
}

// Linux XP2 RVA 0x209fe00
bool CongressSupport::FindTarget(uint hash, const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output) const {
    return m_selectorFunctions.find(hash) != m_selectorFunctions.end() &&
           m_selectorFunctions.find(hash)->second(owner, option, output);
}

// Linux XP2 RVA 0x209e4f0
bool CongressSupport::MinorCivBonus(const GameCore::Player::Instance& owner, int option, GameCore::AI::GameModifierAnalysis& output) {
    using BonusCounts = IndexList<int, Definition::DefinitionCollectionWithTypeIndex<Definition::MinorCivBonus>,
                                  &Definitions::GetMinorCivBonusDefinitions, void>;
    if (option == 1) {
        BonusCounts allMinors(0);
        BonusCounts ourMinors(0);
        for (const auto* pMinor : Player::Manager::GetInstance().GetAliveMinors()) {
            const int iBonus = static_cast<int>(pMinor->GetMinorCivBonus());
            if (allMinors.IsValidIndex(iBonus)) {
                ++allMinors[iBonus];
                if (pMinor->GetInfluence().GetSuzerain() == owner.GetID()) {
                    ++ourMinors[iBonus];
                }
            }
        }
        auto best = std::max_element(ourMinors.begin(), ourMinors.end());
        if (*best > 0) {
            output.MinorCivType = static_cast<MinorCivBonusTypes>(std::distance(ourMinors.begin(), best));
        } else {
            best = std::max_element(allMinors.begin(), allMinors.end());
            output.MinorCivType = static_cast<MinorCivBonusTypes>(std::distance(allMinors.begin(), best));
        }
    } else {
        BonusCounts allMinors(0);
        BonusCounts theirMinors(0);
        for (const auto* pMinor : Player::Manager::GetInstance().GetAliveMinors()) {
            const int iBonus = static_cast<int>(pMinor->GetMinorCivBonus());
            if (allMinors.IsValidIndex(iBonus)) {
                ++allMinors[iBonus];
                if (pMinor->GetInfluence().GetSuzerain() != owner.GetID()) {
                    ++theirMinors[iBonus];
                }
            }
        }
        auto best = std::max_element(theirMinors.begin(), theirMinors.end());
        if (*best > 0) {
            output.MinorCivType = static_cast<MinorCivBonusTypes>(std::distance(theirMinors.begin(), best));
        } else {
            best = std::max_element(allMinors.begin(), allMinors.end());
            output.MinorCivType = static_cast<MinorCivBonusTypes>(std::distance(allMinors.begin(), best));
        }
    }
    return true;
}

// Linux XP2 RVA 0x209e890
bool CongressSupport::MostCommonLuxury(const GameCore::Player::Instance& owner, int option, GameCore::AI::GameModifierAnalysis& output) {
    if (option == 1) {
        int iThreshold = 0;
        for (const auto& pResource : Definitions::GetResourceDefinitions()) {
            if (pResource->GetResourceClassTypeHash() == Utilities::MakeHash("RESOURCECLASS_LUXURY")) {
                const int iAmount = owner.GetResources().GetResourceAmount(
                    static_cast<ResourceTypes>(pResource->GetCollectionIndex()), static_cast<ResourceOwnershipTypes>(0), true);
                if (iAmount > iThreshold) {
                    output.Resource = static_cast<ResourceTypes>(pResource->GetCollectionIndex());
                    iThreshold = iAmount;
                }
            }
        }
        return true;
    }
    if (option == 2) {
        int iThreshold = -1;
        for (const auto& pResource : Definitions::GetResourceDefinitions()) {
            if (pResource->GetResourceClassTypeHash() == Utilities::MakeHash("RESOURCECLASS_LUXURY") &&
                owner.GetResources().GetResourceAmount(static_cast<ResourceTypes>(pResource->GetCollectionIndex()),
                                                       static_cast<ResourceOwnershipTypes>(0), true) == 0) {
                int iAmount = 0;
                for (const PlayerTypes ePlayer : Context::Globals::GetPlayerManager().GetAliveMajorIDs()) {
                    if (ePlayer != owner.GetID() && !owner.GetDiplomacy().HasAllied(ePlayer)) {
                        iAmount += Player::Manager::GetInstance().GetPlayer(ePlayer).GetResources().GetResourceAmount(
                            static_cast<ResourceTypes>(pResource->GetCollectionIndex()), static_cast<ResourceOwnershipTypes>(0), true);
                    }
                }
                if (iAmount > iThreshold) {
                    output.Resource = static_cast<ResourceTypes>(pResource->GetCollectionIndex());
                    iThreshold = iAmount;
                }
            }
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x209f6d0
bool CongressSupport::ReligiousTarget(const GameCore::Player::Instance& owner, int option, GameCore::AI::GameModifierAnalysis& output) {
    output.Religion = static_cast<ReligionTypes>(-1);
    int iThreshold = 0;
    for (const auto& religion : Game::Religion::Get().GetReligions()) {
        if (religion.m_eFounder == owner.GetID() && option == 1) {
            output.Religion = religion.m_eReligion;
        } else if (option == 2 && religion.m_eFounder != owner.GetID()) {
            const int iCities =
                Context::Globals::GetPlayer(religion.m_eFounder).GetStats().GetNumCitiesFollowingReligion(true);
            if (iCities > iThreshold) {
                output.Religion = religion.m_eReligion;
                iThreshold = iCities;
            }
        }
    }
    return output.Religion != static_cast<ReligionTypes>(-1);
}

// Linux XP2 RVA 0x209dfc0
bool CongressSupport::GreatWorkObjectType(const GameCore::Player::Instance& owner, int option, GameCore::AI::GameModifierAnalysis& output) {
    output.GreatWorkObject = static_cast<GreatWorkObjectTypes>(-1);
    std::map<GreatWorkObjectTypes, int> gwObjectTypesCount;
    for (const auto& city : owner.GetCities()) {
        for (auto* greatWorkObject : Definitions::GetGreatWorkObjectTypeDefinitions()) {
            GreatWorkObjectTypes eType =
                static_cast<GreatWorkObjectTypes>(greatWorkObject->GetCollectionIndex());
            int iNumGWObjects = city.GetBuildings().GetNumGreatWorks(eType);
            gwObjectTypesCount[eType] += iNumGWObjects;
        }
    }
    if (option == 1) {
        int iThreshold = -1;
        for (auto itr = gwObjectTypesCount.begin(); itr != gwObjectTypesCount.end(); ++itr) {
            if (itr->second > iThreshold) {
                output.GreatWorkObject = itr->first;
                iThreshold = itr->second;
            }
        }
    } else {
        int iThreshold = 0x7fffffff;
        for (auto itr = gwObjectTypesCount.begin(); itr != gwObjectTypesCount.end(); ++itr) {
            if (itr->second < iThreshold) {
                output.GreatWorkObject = itr->first;
                iThreshold = itr->second;
            }
        }
    }
    return output.GreatWorkObject != static_cast<GreatWorkObjectTypes>(-1);
}

// Linux XP2 RVA 0x209ec30
bool CongressSupport::Policy(const GameCore::Player::Instance& owner, int, GameCore::AI::GameModifierAnalysis& output) {
    output.Policy = static_cast<PolicyTypes>(-1);
    if (owner.GetCulture().GetNumPolicySlots() > 0) {
        int slot = 0;
        int iThreshold = -1;
        do {
            const PolicyTypes ePolicy = owner.GetCulture().GetSlotPolicy(slot);
            if (ePolicy != static_cast<PolicyTypes>(-1)) {
                const auto* pPrereqCivic =
                    Definitions::GetPolicyDefinitions().At(static_cast<uint>(ePolicy))->GetPrereqCivicReference();
                if (pPrereqCivic && pPrereqCivic->GetCost() > iThreshold) {
                    iThreshold = pPrereqCivic->GetCost();
                    output.Policy = ePolicy;
                }
            }
            ++slot;
        } while (slot < owner.GetCulture().GetNumPolicySlots());
    }
    return output.Policy != static_cast<PolicyTypes>(-1);
}

// Linux XP2 RVA 0x209d700
bool CongressSupport::Government(const GameCore::Player::Instance& owner, int option, GameCore::AI::GameModifierAnalysis& output) {
    if (option == 1) {
        output.Government = owner.GetCulture().GetCurrentGovernment();
    } else if (option == 2) {
        const GovernmentTypes eOurGovernment = owner.GetCulture().GetCurrentGovernment();
        IndexList<int, Definition::DefinitionCollectionWithTypeIndex<Definition::Government>,
                  &Definitions::GetGovernmentDefinitions, void> governmentScores;
        governmentScores.Reset(0);
        for (const auto* pPlayer : Player::Manager::GetInstance().GetAliveMajors()) {
            if (pPlayer != &owner && !owner.GetDiplomacy().HasAllied(pPlayer->GetID()) &&
                pPlayer->GetCulture().GetCurrentGovernment() != eOurGovernment) {
                const int iScore = owner.GetDiplomacy().IsAtWarWith(pPlayer->GetID()) ? 2 : 1;
                if (pPlayer->GetCulture().GetCurrentGovernment() != static_cast<GovernmentTypes>(-1)) {
                    governmentScores[static_cast<int>(pPlayer->GetCulture().GetCurrentGovernment())] += iScore;
                }
            }
        }
        const auto best = std::max_element(governmentScores.begin(), governmentScores.end());
        if (best != governmentScores.end()) {
            output.Government = static_cast<GovernmentTypes>(std::distance(governmentScores.begin(), best));
        }
    }
    return output.Government != static_cast<GovernmentTypes>(-1);
}

// Linux XP2 RVA 0x209f000
bool CongressSupport::Project(const GameCore::Player::Instance& owner, int option, GameCore::AI::GameModifierAnalysis& output) {
    int iScienceStrategy = -1;
    int iConquestStrategy = -1;
    for (const auto* pStrategy : Definitions::GetStrategyDefinitions()) {
        if (pStrategy->GetVictoryReference()) {
            const uint uiVictory = pStrategy->GetVictoryReference()->GetVictoryTypeHash();
            if (uiVictory == Utilities::MakeHash("VICTORY_CONQUEST")) {
                iConquestStrategy = pStrategy->GetCollectionIndex();
            } else if (uiVictory == Utilities::MakeHash("VICTORY_TECHNOLOGY")) {
                iScienceStrategy = pStrategy->GetCollectionIndex();
            }
        }
    }
    const bool bPursuingScience =
        iScienceStrategy != -1 && owner.GetGrandStrategicAI().IsPursuingStrategy(iScienceStrategy);
    const bool bPursuingConquest =
        iConquestStrategy != -1 && owner.GetGrandStrategicAI().IsPursuingStrategy(iConquestStrategy);
    output.Project = static_cast<ProjectTypes>(-1);
    int iThreshold = 0;
    if (option == 1) {
        if (bPursuingScience) {
            for (const auto* pProject : Definitions::GetProjectDefinitions()) {
                if (pProject->IsSpaceRace() && pProject->GetCost() > iThreshold) {
                    const ProjectTypes eProject = static_cast<ProjectTypes>(pProject->GetCollectionIndex());
                    for (const auto& city : owner.GetCities()) {
                        if (city.GetBuildQueue().CanAdvance(eProject, true, nullptr, false)) {
                            output.Project = eProject;
                            iThreshold = pProject->GetCost();
                        }
                    }
                }
            }
        } else if (bPursuingConquest) {
            for (const auto* pProject : Definitions::GetProjectDefinitions()) {
                if (pProject->IsWMD() && pProject->GetCost() > iThreshold) {
                    const ProjectTypes eProject = static_cast<ProjectTypes>(pProject->GetCollectionIndex());
                    for (const auto& city : owner.GetCities()) {
                        if (city.GetBuildQueue().CanAdvance(eProject, true, nullptr, false)) {
                            output.Project = eProject;
                            iThreshold = pProject->GetCost();
                        }
                    }
                }
            }
        }
    } else if (option == 2) {
        if (!bPursuingScience) {
            for (const auto* pProject : Definitions::GetProjectDefinitions()) {
                if (pProject->IsSpaceRace() && pProject->GetCost() > iThreshold) {
                    const ProjectTypes eProject = static_cast<ProjectTypes>(pProject->GetCollectionIndex());
                    for (const auto* pPlayer : Player::Manager::GetInstance().GetAliveMajors()) {
                        if (pPlayer->GetID() != owner.GetID()) {
                            for (const auto& city : pPlayer->GetCities()) {
                                if (city.GetBuildQueue().CanAdvance(eProject, true, nullptr, false)) {
                                    output.Project = eProject;
                                    iThreshold = pProject->GetCost();
                                }
                            }
                        }
                    }
                }
            }
        } else if (!bPursuingConquest) {
            for (const auto* pProject : Definitions::GetProjectDefinitions()) {
                if (pProject->IsWMD() && pProject->GetCost() > iThreshold) {
                    const ProjectTypes eProject = static_cast<ProjectTypes>(pProject->GetCollectionIndex());
                    for (const auto* pPlayer : Player::Manager::GetInstance().GetAliveMajors()) {
                        if (pPlayer->GetID() != owner.GetID()) {
                            for (const auto& city : pPlayer->GetCities()) {
                                if (city.GetBuildQueue().CanAdvance(eProject, true, nullptr, false)) {
                                    output.Project = eProject;
                                    iThreshold = pProject->GetCost();
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return output.Project != static_cast<ProjectTypes>(-1);
}

// Linux XP2 RVA 0x209d160
bool CongressSupport::District(const GameCore::Player::Instance& owner, int option, GameCore::AI::GameModifierAnalysis& output) {
    output.District = static_cast<DistrictTypes>(-1);
    const int iNumDistricts = static_cast<int>(Definitions::GetDistrictDefinitions().GetCount());
    IndexList<int, Definition::DistrictCollection, &Definitions::GetDistrictDefinitions, void> districtScores(0);
    for (const auto* pDistrict : Definitions::GetDistrictDefinitions()) {
        if (!pDistrict->IsInternalOnly() && !pDistrict->GetTraitReference()) {
            for (const auto* pBuilding : Definitions::GetBuildingDefinitions()) {
                if (pBuilding->GetPrereqDistrictReference() &&
                    pBuilding->GetPrereqDistrictReference()->GetTypeHash() == pDistrict->GetTypeHash()) {
                    for (const auto& city : owner.GetCities()) {
                        if (city.GetBuildQueue().CanConstruct(
                                static_cast<BuildingTypes>(pBuilding->GetCollectionIndex()), false, PlotCoord(), nullptr,
                                false, false, false, false, false)) {
                            const bool bCityCenter = pDistrict->IsCityCenter();
                            int& iScore = districtScores[pDistrict->GetCollectionIndex()];
                            iScore = iScore + (bCityCenter ? 1 : 6);
                        }
                    }
                }
            }
        }
    }
    if (option == 1) {
        int iThreshold = 0;
        for (int i = 0; i < iNumDistricts; ++i) {
            if (districtScores[i] > iThreshold) {
                output.District = static_cast<DistrictTypes>(i);
                iThreshold = districtScores[i];
            }
        }
    } else if (option == 2) {
        int iThreshold = std::numeric_limits<int>::max();
        for (int i = 0; i < iNumDistricts; ++i) {
            const auto* pDistrict = Definitions::GetDistrictDefinitions().At(i);
            if (pDistrict && !pDistrict->IsInternalOnly() && !pDistrict->GetTraitReference() &&
                districtScores[i] < iThreshold) {
                output.District = static_cast<DistrictTypes>(i);
                iThreshold = districtScores[i];
            }
        }
    }
    return output.District != static_cast<DistrictTypes>(-1);
}

// Linux XP2 RVA 0x209d920
bool CongressSupport::GreatPersonClass(const GameCore::Player::Instance& owner, int, GameCore::AI::GameModifierAnalysis& output) {
    output.GreatPersonClass = static_cast<GreatPersonClassTypes>(-1);
    GameCore::FixedPoint xThreshold(0);
    for (auto* kGreatPersonClassDef : Definitions::GetGreatPersonClassDefinitions()) {
        const GreatPersonClassTypes eGreatPersonClass =
            static_cast<GreatPersonClassTypes>(kGreatPersonClassDef->GetCollectionIndex());
        const GameCore::FixedPoint xPPT =
            owner.GetGreatPeoplePoints().GetCachedPointsPerTurn(eGreatPersonClass);
        if (xPPT > xThreshold) {
            xThreshold = xPPT;
            output.GreatPersonClass = eGreatPersonClass;
        }
    }
    return output.GreatPersonClass != static_cast<GreatPersonClassTypes>(-1);
}

// Linux XP2 RVA 0x209d9f0
bool CongressSupport::GreatPersonPatronage(const GameCore::Player::Instance& owner, int option, GameCore::AI::GameModifierAnalysis& output) {
    output.GreatPersonClass = static_cast<GreatPersonClassTypes>(-1);
    const auto& greatPeople = Game::GreatPeople::Get();
    GreatPersonClassTypes eBestClass = static_cast<GreatPersonClassTypes>(-1);
    if (option == 1) {
        GameCore::FixedPoint xThreshold(0);
        bool bBestIsLast = false;
        for (const auto& pClass : Definitions::GetGreatPersonClassDefinitions()) {
            const GreatPersonClassTypes eClass = static_cast<GreatPersonClassTypes>(pClass->GetCollectionIndex());
            if (greatPeople.IsClassAvailable(eClass)) {
                const GameCore::FixedPoint xOurPoints = owner.GetGreatPeoplePoints().GetCachedPointsPerTurn(eClass);
                GameCore::FixedPoint xLargestLead(0);
                bool bIsLast = true;
                for (const auto& pPlayer : Player::Manager::GetInstance().GetAliveMajors()) {
                    if (pPlayer->GetID() != owner.GetID()) {
                        const GameCore::FixedPoint xLead =
                            xOurPoints - pPlayer->GetGreatPeoplePoints().GetCachedPointsPerTurn(eClass);
                        xLargestLead = std::max(xLargestLead, xLead);
                        if (xLead < 0) {
                            bIsLast = false;
                        }
                    }
                }
                if (xLargestLead > xThreshold || (!bBestIsLast && bIsLast)) {
                    xThreshold = xLargestLead;
                    bBestIsLast = bIsLast;
                    eBestClass = eClass;
                }
            }
        }
    } else if (option == 2) {
        GameCore::FixedPoint xNeutralThreshold(0);
        GameCore::FixedPoint xEnemyThreshold(0);
        GreatPersonClassTypes eNeutralClass = static_cast<GreatPersonClassTypes>(-1);
        GreatPersonClassTypes eEnemyClass = static_cast<GreatPersonClassTypes>(-1);
        const auto& available = Game::GreatPeople::Get();
        for (const auto& pClass : Definitions::GetGreatPersonClassDefinitions()) {
            const GreatPersonClassTypes eClass = static_cast<GreatPersonClassTypes>(pClass->GetCollectionIndex());
            if (greatPeople.IsClassAvailable(eClass)) {
                const GreatPersonIndividualTypes eIndividual = available.GetAvailablePersonByClass(eClass);
                if (eIndividual != static_cast<GreatPersonIndividualTypes>(-1)) {
                    const GameCore::FixedPoint xOurTotal = owner.GetGreatPeoplePoints().GetPointsTotal(eClass);
                    const GameCore::FixedPoint xOurPerTurn =
                        owner.GetGreatPeoplePoints().GetPointsEarnedThisTurn(eClass);
                    bool bBehindInTotal = false;
                    bool bBehindPerTurn = false;
                    for (const auto& pPlayer : Player::Manager::GetInstance().GetAliveMajors()) {
                        if (pPlayer->GetID() != owner.GetID() && !owner.GetDiplomacy().HasAllied(pPlayer->GetID())) {
                            const GameCore::FixedPoint xTotal = pPlayer->GetGreatPeoplePoints().GetPointsTotal(eClass);
                            const GameCore::FixedPoint xPerTurn =
                                pPlayer->GetGreatPeoplePoints().GetPointsEarnedThisTurn(eClass);
                            if (xTotal > xOurTotal) {
                                bBehindInTotal = true;
                            }
                            if (xPerTurn > xOurPerTurn) {
                                bBehindPerTurn = true;
                            }
                        }
                    }
                    if (bBehindInTotal && bBehindPerTurn) {
                        for (const auto& pPlayer : Player::Manager::GetInstance().GetAliveMajors()) {
                            if (pPlayer->GetID() != owner.GetID() &&
                                !owner.GetDiplomacy().HasAllied(pPlayer->GetID())) {
                                const GameCore::FixedPoint xRemaining =
                                    GameCore::FixedPoint(available.GetRecruitCost(pPlayer->GetID(), eIndividual)) -
                                    pPlayer->GetGreatPeoplePoints().GetPointsTotal(eClass);
                                if (owner.GetDiplomacy().IsAtWarWith(pPlayer->GetID())) {
                                    if (xRemaining < xEnemyThreshold || eEnemyClass == static_cast<GreatPersonClassTypes>(-1)) {
                                        xEnemyThreshold = xRemaining;
                                        eEnemyClass = eClass;
                                    }
                                } else if (xRemaining < xNeutralThreshold ||
                                           eNeutralClass == static_cast<GreatPersonClassTypes>(-1)) {
                                    xNeutralThreshold = xRemaining;
                                    eNeutralClass = eClass;
                                }
                            }
                        }
                    }
                }
            }
        }
        eBestClass = eEnemyClass != static_cast<GreatPersonClassTypes>(-1) ? eEnemyClass : eNeutralClass;
    }
    output.GreatPersonClass = eBestClass;
    return output.GreatPersonClass != static_cast<GreatPersonClassTypes>(-1);
}

// Linux XP2 RVA 0x209fb50
bool CongressSupport::UnitPromotionClass(const GameCore::Player::Instance& owner, int option, GameCore::AI::GameModifierAnalysis& output) {
    IndexList<int, Definition::DefinitionCollectionWithTypeIndex<Definition::UnitPromotionClass>,
              &Definitions::GetUnitPromotionClassDefinitions, void> classScores(0);
    const auto& knowledge = owner.GetTargets().GetKnowledgeBase();
    for (const PlayerTypes& ePlayer : Player::Manager::GetInstance().GetAliveMajorIDs()) {
        if (ePlayer == owner.GetID() || owner.GetDiplomacy().IsAtWarWith(ePlayer)) {
            const auto& army = knowledge.GetArmyKnowledge(ePlayer);
            for (const auto& pUnit : Definitions::GetUnitDefinitions()) {
                if (pUnit->GetPromotionClassReference()) {
                    const int iCount = army[pUnit->GetCollectionIndex()];
                    if (ePlayer == owner.GetID()) {
                        classScores[pUnit->GetPromotionClassReference()->GetCollectionIndex()] += iCount;
                    } else if (owner.GetDiplomacy().IsAtWarWith(ePlayer)) {
                        classScores[pUnit->GetPromotionClassReference()->GetCollectionIndex()] -= iCount;
                    }
                }
            }
        }
    }
    output.UnitPromotionClass = static_cast<UnitPromotionClassTypes>(
        std::distance(classScores.begin(), option == 1 ? std::max_element(classScores.begin(), classScores.end())
                                                       : std::min_element(classScores.begin(), classScores.end())));
    return output.UnitPromotionClass != UnitPromotionClassTypes::NO_PROMOTION_CLASS;
}

// Linux XP2 RVA 0x209d4c0
bool CongressSupport::FeatureType(const GameCore::Player::Instance& owner, int, GameCore::AI::GameModifierAnalysis& output) {
    int iForests = 0;
    int iJungles = 0;
    int iMarshes = 0;
    const auto& features = Definitions::GetFeatureDefinitions();
    for (const auto& city : owner.GetCities()) {
        const int iNumPlots = static_cast<int>(City::CityHexspace::GetNumPlots());
        for (int i = 0; i < iNumPlots; ++i) {
            const auto* pPlot = City::CityHexspace::GetPlotFromCityIndex(&city, i);
            if (pPlot && pPlot->GetCityAttributes().GetOwningCity().GetOwner() == city.GetOwner() &&
                pPlot->GetCityAttributes().GetOwningCity().GetID() == city.GetID()) {
                const FeatureTypes eFeature = pPlot->GetFeatureType();
                if (eFeature != static_cast<FeatureTypes>(-1)) {
                    switch (static_cast<FeatureTypes>(
                        features.At(static_cast<uint>(eFeature))->GetFeatureTypeHash())) {
                    case FeatureTypes::FEATURE_FOREST:
                        ++iForests;
                        break;
                    case FeatureTypes::FEATURE_JUNGLE:
                        ++iJungles;
                        break;
                    case FeatureTypes::FEATURE_MARSH:
                        iMarshes += city.GetGrowth().GetHousing() > city.GetPopulation() + 1 ? 3 : 1;
                        break;
                    }
                }
            }
        }
    }
    if (iForests > iJungles && iForests > iMarshes) {
        output.Feature = FeatureTypes::FEATURE_FOREST;
    } else if (iJungles > iMarshes) {
        output.Feature = FeatureTypes::FEATURE_JUNGLE;
    } else {
        output.Feature = FeatureTypes::FEATURE_MARSH;
    }
    return output.Feature != static_cast<FeatureTypes>(-1);
}

// Linux XP2 RVA 0x209ed00
bool CongressSupport::PowerBuilding(const GameCore::Player::Instance& owner, int option, GameCore::AI::GameModifierAnalysis& output) {
    const uint uiHash = Utilities::MakeHash("DISTRICT_INDUSTRIAL_ZONE");
    const auto* pIndustrialZone = Definitions::GetDistrictDefinitions().Find(uiHash);
    if (pIndustrialZone) {
        const DistrictTypes eDistrict = owner.GetDistricts().GetBuildDistrict(
            static_cast<DistrictTypes>(pIndustrialZone->GetCollectionIndex()));
        const auto& buildings = Definitions::GetBuildingDefinitions();
        for (const auto& district : owner.GetDistricts()) {
            if (district.GetType() == eDistrict) {
                const auto* pCity = district.GetCity();
                GameCore::City::BuildingTypeArray kBuildings;
                pCity->GetBuildings().GetBuildingsAtLocation(district.GetPlot()->GetIndex(), kBuildings);
                for (const BuildingTypes& eBuilding : kBuildings) {
                    const auto* pBaseBuilding = buildings.At(static_cast<uint>(eBuilding));
                    const auto* pBuilding =
                        Definitions::GetBuilding_XP2Definitions().Find(pBaseBuilding->GetBuildingTypeHash());
                    if (pBuilding) {
                        pBuilding->GetResourceTypeConvertedToPowerReference();
                    }
                }
            }
        }
    }
    GameCore::FixedPoint xThreshold(-1);
    for (const auto& pBuilding : Definitions::GetBuilding_XP2Definitions()) {
        if (pBuilding->GetResourceTypeConvertedToPowerReference()) {
            const BuildingTypes eBuilding =
                static_cast<BuildingTypes>(pBuilding->GetBuildingReference()->GetCollectionIndex());
            const ResourceTypes eResource = static_cast<ResourceTypes>(
                pBuilding->GetResourceTypeConvertedToPowerReference()->GetCollectionIndex());
            if (owner.GetResources().IsResourceVisible(eResource)) {
                const GameCore::FixedPoint xAccumulation =
                    owner.GetResources().GetResourceAccumulationPerTurn(eResource);
                if (xThreshold < 0 || (option == 1 && xAccumulation < xThreshold) ||
                    (option == 2 && xAccumulation > xThreshold)) {
                    output.Building = eBuilding;
                    xThreshold = xAccumulation;
                }
            }
        }
    }
    return output.Building != static_cast<BuildingTypes>(-1);
}

// Linux XP2 RVA 0x209d040
bool CongressSupport::BorderControlTarget(const GameCore::Player::Instance& owner, int option, GameCore::AI::GameModifierAnalysis& output) {
    if (option == 1) {
        output.Opponent = owner.GetID();
        return true;
    }
    if (option == 2) {
        const int iThreshold = std::numeric_limits<int>::max();
        for (const auto& pPlayer : Player::Manager::GetInstance().GetAliveMajors()) {
            if (pPlayer != &owner && owner.GetDiplomacy().HasMet(pPlayer->GetID()) &&
                !owner.GetDiplomacy().AreAdjacentEmpires(pPlayer->GetID()) &&
                pPlayer->GetStats().GetPopulation() < iThreshold) {
                output.Opponent = pPlayer->GetID();
                pPlayer->GetStats().GetPopulation();
            }
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x209e220
bool CongressSupport::GrievancesType(const GameCore::Player::Instance& owner, int option, GameCore::AI::GameModifierAnalysis& output) {
    if (option == 1) {
        int iThreshold = 0;
        const auto& diplomacy = owner.GetDiplomacy();
        for (const PlayerTypes ePlayer : Player::Manager::GetInstance().GetAliveMajorIDs()) {
            if (ePlayer != owner.GetID() && (diplomacy.IsAtWarWith(ePlayer) || diplomacy.HasDenounced(ePlayer))) {
                const int iGrievances = diplomacy.GetGrievancesFromPlayer(ePlayer);
                if (iGrievances > iThreshold) {
                    output.Opponent = ePlayer;
                    iThreshold = iGrievances;
                }
            }
        }
    } else if (option == 2) {
        output.Opponent = owner.GetID();
    }
    return output.Opponent != static_cast<PlayerTypes>(-1);
}

// Linux XP2 RVA 0x209e310
bool CongressSupport::MigrationTarget(const GameCore::Player::Instance& owner, int option, GameCore::AI::GameModifierAnalysis& output) {
    if (option == 1) {
        if (GetNumCitiesWithLoyaltyIssues(owner) <= 0 &&
            GetNumCitiesWithHousingRoom(owner) * 2 > static_cast<int>(owner.GetCities().GetCount())) {
            output.Opponent = owner.GetID();
            return true;
        }
        int iThreshold = -10000;
        for (const PlayerTypes ePlayer : Context::Globals::GetPlayerManager().GetAliveMajorIDs()) {
            const auto& player = Context::Globals::GetPlayer(ePlayer);
            if (owner.GetDiplomacy().HasAllied(ePlayer) || owner.GetDiplomacy().HasDeclaredFriendship(ePlayer)) {
                const int iHousingRoom = GetNumCitiesWithHousingRoom(player);
                const int iScore = iHousingRoom - GetNumCitiesWithLoyaltyIssues(player) * 3;
                if (iScore > iThreshold) {
                    output.Opponent = ePlayer;
                    iThreshold = iScore;
                }
            }
        }
        return true;
    }
    if (option == 2) {
        if (GetNumCitiesWithLoyaltyIssues(owner) > 0) {
            output.Opponent = owner.GetID();
            return true;
        }
        int iThreshold = -10000;
        for (const PlayerTypes ePlayer : Context::Globals::GetPlayerManager().GetAliveMajorIDs()) {
            const auto& player = Context::Globals::GetPlayer(ePlayer);
            if (owner.GetDiplomacy().HasAllied(ePlayer) || owner.GetDiplomacy().HasDeclaredFriendship(ePlayer)) {
                const int iScore = GetNumCitiesWithLoyaltyIssues(player);
                if (iScore > iThreshold) {
                    output.Opponent = ePlayer;
                    iThreshold = iScore;
                }
            }
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x209eae0
bool CongressSupport::PlayerOrDiploLeader(const GameCore::Player::Instance& owner, int option, GameCore::AI::GameModifierAnalysis& output) {
    if (option == 1) {
        output.Opponent = owner.GetID();
        return true;
    }
    if (option == 2) {
        int iThreshold = -1;
        for (const auto& pPlayer : Player::Manager::GetInstance().GetAliveMajors()) {
            if (pPlayer != &owner && owner.GetDiplomacy().HasMet(pPlayer->GetID()) &&
                pPlayer->GetStats().GetDiplomaticVictoryPoints().Value().AsInt() > iThreshold) {
                output.Opponent = pPlayer->GetID();
                iThreshold = pPlayer->GetStats().GetDiplomaticVictoryPoints().Value().AsInt();
            }
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x209f7d0
bool CongressSupport::SpyOperation(const GameCore::Player::Instance & owner, int, GameCore::AI::GameModifierAnalysis & output) {
    output.UnitOperation = owner.GetEspionageAI().GetMostUsedSpyMission();
    return output.UnitOperation != static_cast<UnitOperationTypes>(-1);
}

// Linux XP2 RVA 0x209f7f0
bool CongressSupport::TradingPartners(const GameCore::Player::Instance& owner, int option, GameCore::AI::GameModifierAnalysis& output) {
    output.Opponent = static_cast<PlayerTypes>(-1);
    GameCore::FixedPoint xThreshold(0);
    for (const PlayerTypes ePlayer : Context::Globals::GetPlayerManager().GetAliveMajorIDs()) {
        if (ePlayer == owner.GetID() || !owner.GetDiplomacy().HasMet(ePlayer)) {
            continue;
        }
        const GameCore::FixedPoint xModifier = owner.GetDiplomacy().GetBlackboard().GetDiplomaticModifier(ePlayer, static_cast<DiplomaticVisibilityTypes>(-1));
        if (option == 1 && (owner.GetDiplomacy().IsAtWarWith(ePlayer) || xModifier < xThreshold)) {
            continue;
        }
        if (option == 2 && (owner.GetDiplomacy().HasAllied(ePlayer) || xModifier > xThreshold)) {
            continue;
        }
        xThreshold = xModifier;
        output.Opponent = ePlayer;
    }
    return output.Opponent != static_cast<PlayerTypes>(-1);
}

// Linux XP2 RVA 0x209f950
bool CongressSupport::UnitBuildYield(const GameCore::Player::Instance& owner, int option, GameCore::AI::GameModifierAnalysis& output) {
    struct YieldPerTurn {
        YieldPerTurn(GameCore::YieldTypes eYield, GameCore::FixedPoint xAmount) : m_eYield(eYield), m_xAmount(xAmount) {}

        GameCore::YieldTypes m_eYield;
        GameCore::FixedPoint m_xAmount;
    };

    output.Yield = static_cast<YieldTypes>(-1);
    ::Types::Vector<YieldPerTurn, ::Types::LinearAlloc::Default<1, 0>> yields;
    yields.push_back(YieldPerTurn(static_cast<YieldTypes>(1), owner.GetStats().GetYield(static_cast<YieldTypes>(1), true)));
    yields.push_back(YieldPerTurn(static_cast<YieldTypes>(2), owner.GetYieldRate(static_cast<YieldTypes>(2))));
    yields.push_back(YieldPerTurn(static_cast<YieldTypes>(5), owner.GetYieldRate(static_cast<YieldTypes>(5))));
    YieldPerTurn* pBest = nullptr;
    if (option == 1) {
        pBest = std::max_element(yields.begin(), yields.end(), [](const YieldPerTurn& lhs, const YieldPerTurn& rhs) {
            return lhs.m_xAmount > rhs.m_xAmount;
        });
    } else if (option == 2) {
        pBest = std::min_element(yields.begin(), yields.end(), [](const YieldPerTurn& lhs, const YieldPerTurn& rhs) {
            return lhs.m_xAmount > rhs.m_xAmount;
        });
    }
    if (pBest && pBest != yields.end()) {
        output.Yield = pBest->m_eYield;
    }
    return output.Yield != static_cast<YieldTypes>(-1);
}

// Linux XP2 RVA 0x209fea0
int CongressSupport::GetNumCitiesWithLoyaltyIssues(const GameCore::Player::Instance& owner) const {
    int iCount = 0;
    for (const auto& city : owner.GetCities()) {
        if (city.GetCulturalIdentity().GetConversionOutcome() == IdentityConversionOutcome::LOSING_LOYALTY) {
            ++iCount;
        }
    }
    return iCount;
}

// Linux XP2 RVA 0x209ff40
int CongressSupport::GetNumCitiesWithHousingRoom(const GameCore::Player::Instance& owner) const {
    int iCount = 0;
    for (const auto& city : owner.GetCities()) {
        if (city.GetGrowth().GetHousing() > city.GetPopulation() + 1) {
            ++iCount;
        }
    }
    return iCount;
}

} // namespace GameCore::AI
