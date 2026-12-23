#include "FixedPointT.inl"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/CongressSupport.hpp"
#include "GameCore/AI/CivicAnalysis.hpp"
#include "GameCore/AI/Espionage.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Utilities/Functions.hpp"

#include <map>
#include <utility>

namespace GameCore::AI {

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

// Linux XP2 RVA 0x209d920
bool CongressSupport::GreatPersonClass(const GameCore::Player::Instance& owner, int, GameCore::AI::GameModifierAnalysis& output) {
    output.GreatPersonClass = GreatPersonClassTypes{-1};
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
    return output.GreatPersonClass != GreatPersonClassTypes{-1};
}

// Linux XP2 RVA 0x209dfc0
bool CongressSupport::GreatWorkObjectType(const GameCore::Player::Instance& owner, int option, GameCore::AI::GameModifierAnalysis& output) {
    output.GreatWorkObject = GreatWorkObjectTypes{-1};
    std::map<GreatWorkObjectTypes, int> gwObjectTypesCount;
    const auto& cities = owner.GetCities();
    auto cityIterator = cities.begin();
    auto cityEnd = cities.end();
    if (cityIterator != cityEnd) {
        do {
            const auto& city = *cityIterator;
            for (auto* greatWorkObject : Definitions::GetGreatWorkObjectTypeDefinitions()) {
                GreatWorkObjectTypes eType =
                    static_cast<GreatWorkObjectTypes>(greatWorkObject->GetCollectionIndex());
                int iNumGWObjects = city.GetBuildings().GetNumGreatWorks(eType);
                gwObjectTypesCount[eType] += iNumGWObjects;
            }
            ++cityIterator;
        } while (cityIterator != cityEnd);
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
    return output.GreatWorkObject != GreatWorkObjectTypes{-1};
}

// Linux XP2 RVA 0x209ec30
bool CongressSupport::Policy(const GameCore::Player::Instance& owner, int, GameCore::AI::GameModifierAnalysis& output) {
    output.Policy = PolicyTypes{-1};
    if (owner.GetCulture().GetNumPolicySlots() > 0) {
        int slot = 0;
        int iThreshold = -1;
        do {
            const PolicyTypes ePolicy = owner.GetCulture().GetSlotPolicy(slot);
            if (ePolicy != PolicyTypes{-1}) {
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
    return output.Policy != PolicyTypes{-1};
}

// Linux XP2 RVA 0x209f7d0
bool CongressSupport::SpyOperation(const GameCore::Player::Instance & owner, int, GameCore::AI::GameModifierAnalysis & output) {
    output.UnitOperation = owner.GetEspionageAI().GetMostUsedSpyMission();
    return output.UnitOperation != UnitOperationTypes{-1};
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

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x209c9e0
CongressSupport::CongressSupport() = default;

} // namespace GameCore::AI
