#include "GameCore/PlotCoordXY.inl"
#include "GameCore/Unit/EspionageEscape.inl"
#include "GameCore/ParentPtr.inl"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Types/Functions.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Culture.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Reporting/Notification/Instance.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/SpyZombify.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Utilities/Queue.hpp"
#include "Localization/Functions.hpp"
#include "au/GameCore/Unit/Espionage.cpp.h"

namespace GameCore::Unit {














































// Linux XP2 RVA 0x2c16000
void Espionage::Initialize(Instance* pUnit) {
    m_pUnit = pUnit;
    Reset();
}

// Linux XP2 RVA 0x2c160b0
void Espionage::SetOperation(UnitOperationTypes eOperation) {
    m_eOperation = Types::GetIndex(eOperation);
}


// Linux XP2 RVA 0x2c16040
void Espionage::Reset() {
    m_aEspionageBonuses.clear();
    m_aEspionageTimeReductions.clear();
    m_eOperation = UnitOperationTypes::NO_OPERATION;
    m_iOperationEndTurn = 0;
    m_kOperationEndDestination = PlotCoord(PlotCoord::INVALID_COORD, PlotCoord::INVALID_COORD);
    m_bCounterSpyEntireCity = m_bEscaping = false;
    m_iEstablishInCityTimeReduction = m_iEscapeBoost = 0;
    m_iBoostAllSpies = m_iNerfAllEnemySpies = 0;
    m_iVisibilityReductionAllCities = m_iCounterSpyAdjacentLevelBoost = 0;
    m_eEscapeRoute = DistrictTypes::NO_DISTRICT;
    m_eStolenBoost = TechTypes::NO_TECH;
    m_iSiphonedGold = 0;
    m_iStolenGreatWorkIndex = GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM;
}

// Linux XP2 RVA 0x2c160c0
void Espionage::AddEspionageBonus(UnitOperationTypes eOperation, bool bOffensive, int iAmount) {
    const auto operation = Types::GetIndex(eOperation);
    for (auto& bonus : m_aEspionageBonuses) {
        if (bonus.m_eOperationType == operation && bonus.m_bOffensive == bOffensive) {
            bonus.m_iAmount += iAmount;
            return;
        }
    }
    const EspionageBonus entry{operation, bOffensive, iAmount};
    m_aEspionageBonuses.push_back(entry);
}

// Linux XP2 RVA 0x2c16140
void Espionage::RemoveEspionageBonus(UnitOperationTypes eOperation, bool bOffensive, int iAmount) {
    const auto operation = Types::GetIndex(eOperation);
    EspionageBonusList previous;
    previous = m_aEspionageBonuses;
    m_aEspionageBonuses.clear();
    for (auto it = previous.begin(); it != previous.end(); ++it) {
        const auto& bonus = *it;
        if (bonus.m_eOperationType == operation && bonus.m_bOffensive == bOffensive) {
            const auto amount = bonus.m_iAmount - iAmount;
            if (!amount) continue;
            const EspionageBonus updated{operation, bOffensive, amount};
            m_aEspionageBonuses.push_back(updated);
        } else {
            m_aEspionageBonuses.push_back(bonus);
        }
    }
}

// Linux XP2 RVA 0x2c16240
int Espionage::GetEspionageBonus(UnitOperationTypes eOperation, bool bOffensive) const {
    const auto operation = Types::GetIndex(eOperation);
    for (auto it = m_aEspionageBonuses.begin(); it != m_aEspionageBonuses.end(); ++it) {
        const auto& bonus = *it;
        if (bonus.m_eOperationType == operation && bonus.m_bOffensive == bOffensive) return bonus.m_iAmount;
    }
    return 0;
}

// Linux XP2 RVA 0x2c162c0
void Espionage::AddEspionageTimeReduction(UnitOperationTypes eOperation, int iReductionPercent) {
    const auto operation = Types::GetIndex(eOperation);
    for (auto& entry : m_aEspionageTimeReductions) {
        if (entry.m_eOperationType == operation) {
            entry.m_iReductionPercent += iReductionPercent;
            return;
        }
    }
    const EspionageTimeReduction entry{operation, iReductionPercent};
    m_aEspionageTimeReductions.push_back(entry);
}

// Linux XP2 RVA 0x2c16340
void Espionage::RemoveEspionageTimeReduction(UnitOperationTypes eOperation, int iReductionPercent) {
    const auto operation = Types::GetIndex(eOperation);
    EspionageTimeReductionList previous;
    previous = m_aEspionageTimeReductions;
    m_aEspionageTimeReductions.clear();
    for (auto it = previous.begin(); it != previous.end(); ++it) {
        const auto& entry = *it;
        if (entry.m_eOperationType == operation) {
            const auto reduction = entry.m_iReductionPercent - iReductionPercent;
            if (!reduction) continue;
            const EspionageTimeReduction updated{operation, reduction};
            m_aEspionageTimeReductions.push_back(updated);
        } else {
            m_aEspionageTimeReductions.push_back(entry);
        }
    }
}

// Linux XP2 RVA 0x2c16420
int Espionage::GetEspionageTimeReduction(UnitOperationTypes eOperation) const {
    const auto operation = Types::GetIndex(eOperation);
    // XP2 advances on equality at 0x2c16475.
    for (auto it = m_aEspionageTimeReductions.begin(); it != m_aEspionageTimeReductions.end(); ++it) {
        const auto& entry = *it;
        if (entry.m_eOperationType == operation) continue;
        return entry.m_iReductionPercent;
    }
    return 0;
}

// Linux XP2 RVA 0x2c16680
AutoVariableString Espionage::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_eOperation: %d, m_iOperationEndTurn: %d, m_iEstablishInCityTimeReduction: %d, m_iEscapeBoost: %d, m_iBoostAllSpies: %d, m_iNerfAllEnemySpies: %d, m_iVisibilityReductionAllCities: %d, m_bCounterSpyEntireCity: %d, m_iCounterSpyAdjacentLevelBoost: %d, m_eEscapeRoute: %d, m_bEscaping: %d, m_eStolenBoost: %d, m_iSiphonedGold: %d, m_iStolenGreatWorkIndex: %d",
        m_eOperation, m_iOperationEndTurn, m_iEstablishInCityTimeReduction, m_iEscapeBoost,
        m_iBoostAllSpies, m_iNerfAllEnemySpies, m_iVisibilityReductionAllCities,
        m_bCounterSpyEntireCity, m_iCounterSpyAdjacentLevelBoost, m_eEscapeRoute, m_bEscaping,
        m_eStolenBoost, m_iSiphonedGold, m_iStolenGreatWorkIndex);
    return text;
}

} // namespace GameCore::Unit

// Linux XP2 RVA 0x2c16490
Localization::String GameCore::Unit::Espionage::GetLootName() const {
    const auto& greatWorkDefinitions = GameCore::Definitions::GetGreatWorkDefinitions();
    const auto& technologyDefinitions = GameCore::Definitions::GetTechnologyDefinitions();
    auto result = Localization::Lookup("LOC_ESPIONAGE_NO_LOOT");

    if (GetSiphonedGold() > 0) {
        {
            auto goldLoot = Localization::Lookup("LOC_ESPIONAGEOVERVIEW_MISSIONOUTCOME_GOLD");
            result = goldLoot;
        }
        result << GetSiphonedGold();
        return result;
    }

    if (GetStolenBoost() != -1) {
        {
            auto boostLoot = Localization::Lookup("LOC_ESPIONAGE_ESCAPE_BOOST_LOOT");
            result = boostLoot;
        }
        result << technologyDefinitions.At(static_cast<uint32_t>(GetStolenBoost()))->GetName();
        return result;
    }

    if (GetStolenGreatWork() != GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM) {
        const auto& culture = GameCore::Game::Culture::Get();
        const auto type = culture.GetGreatWorks()[
            static_cast<uint32_t>(GetStolenGreatWork())].m_eType;
        (void)type;
        result = greatWorkDefinitions.At(static_cast<uint32_t>(GetStolenGreatWork()))->GetName();
    }

    return result;
}

// Linux XP2 RVA 0x2c16600
Localization::String GameCore::Unit::Espionage::GetPursuingSpyName() const {
    auto* counterSpy = GameCore::Rules::Espionage::Get().GetCounterSpy(
        m_pUnit->GetPlot()->GetLocation());
    if (counterSpy) return Localization::String(counterSpy->GetName());
    return Localization::String("");
}

// Linux XP2 RVA 0x2c16750
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::Espionage & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::Unit {
Espionage::~Espionage() = default;
}

namespace GameCore::Unit {
Espionage::Espionage() = default;
}
