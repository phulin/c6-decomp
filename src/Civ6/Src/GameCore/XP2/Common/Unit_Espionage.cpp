#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace Serialization {

static const int CurrentVersion = 7;

// Linux XP2 RVA 0x2c15aa0
OStream& operator<<(OStream& stream, const GameCore::Unit::EspionageBonus& value) {
    stream << CurrentVersion;
    stream << value.m_eOperationType;
    stream << value.m_bOffensive;
    stream << value.m_iAmount;
    return stream;
}

// Linux XP2 RVA 0x2c15af0
IStream& operator>>(IStream& stream, GameCore::Unit::EspionageBonus& value) {
    int version;
    stream >> version;
    stream >> value.m_eOperationType;
    stream >> value.m_bOffensive;
    stream >> value.m_iAmount;
    return stream;
}

// Linux XP2 RVA 0x2c15b40
OStream& operator<<(OStream& stream, const GameCore::Unit::EspionageTimeReduction& value) {
    stream << CurrentVersion;
    stream << value.m_eOperationType;
    stream << value.m_iReductionPercent;
    return stream;
}

// Linux XP2 RVA 0x2c15b80
IStream& operator>>(IStream& stream, GameCore::Unit::EspionageTimeReduction& value) {
    int version;
    stream >> version;
    stream >> value.m_eOperationType;
    stream >> value.m_iReductionPercent;
    return stream;
}

// Linux XP2 RVA 0x2c15bc0
OStream& operator<<(OStream& stream, const GameCore::Unit::Espionage& value) {
    stream << CurrentVersion;
    stream << value.m_aEspionageBonuses;
    stream << value.m_aEspionageTimeReductions;
    stream << value.m_eOperation;
    stream << value.m_iOperationEndTurn;
    stream << value.m_kOperationEndDestination;
    stream << value.m_iEstablishInCityTimeReduction;
    stream << value.m_iEscapeBoost;
    stream << value.m_iBoostAllSpies;
    stream << value.m_iNerfAllEnemySpies;
    stream << value.m_iVisibilityReductionAllCities;
    stream << value.m_bCounterSpyEntireCity;
    stream << value.m_iCounterSpyAdjacentLevelBoost;
    stream << value.m_eEscapeRoute;
    stream << value.m_bEscaping;
    stream << value.m_eStolenBoost;
    stream << value.m_iSiphonedGold;
    stream << value.m_iStolenGreatWorkIndex;
    return stream;
}

// Linux XP2 RVA 0x2c15cc0
IStream& operator>>(IStream& stream, GameCore::Unit::Espionage& value) {
    int version;
    stream >> version;
    stream >> value.m_aEspionageBonuses;
    ReadVersioned(stream, value.m_aEspionageTimeReductions, version, 2,
                  value.m_aEspionageTimeReductions);
    ReadVersioned(stream, value.m_eOperation, version, 6,
                  static_cast<GameCore::UnitOperationTypes>(-1));
    ReadVersioned(stream, value.m_iOperationEndTurn, version, 2, 0);
    ReadVersioned(stream, value.m_kOperationEndDestination, version, 3,
                  GameCore::PlotCoord(-9999, -9999));
    ReadVersioned(stream, value.m_iEstablishInCityTimeReduction, version, 2, 0);
    ReadVersioned(stream, value.m_iEscapeBoost, version, 2, 0);
    ReadVersioned(stream, value.m_iBoostAllSpies, version, 2, 0);
    ReadVersioned(stream, value.m_iNerfAllEnemySpies, version, 7, 0);
    ReadVersioned(stream, value.m_iVisibilityReductionAllCities, version, 2, 0);
    ReadVersioned(stream, value.m_bCounterSpyEntireCity, version, 2, false);
    ReadVersioned(stream, value.m_iCounterSpyAdjacentLevelBoost, version, 7, 0);
    ReadVersioned(stream, value.m_eEscapeRoute, version, 4,
                  static_cast<GameCore::DistrictTypes>(-1));
    ReadVersioned(stream, value.m_bEscaping, version, 5, false);
    ReadVersioned(stream, value.m_eStolenBoost, version, 2,
                  static_cast<GameCore::TechTypes>(-1));
    ReadVersioned(stream, value.m_iSiphonedGold, version, 2, 0);
    ReadVersioned(stream, value.m_iStolenGreatWorkIndex, version, 2,
                  static_cast<GameCore::GreatWorkListIndex>(-1));
    return stream;
}

} // namespace Serialization

#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"
#include "Reconstruction/inc/GameCore/Rules/Espionage/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyZombify.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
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
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitOperationDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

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
        if (entry.m_eOperationType != operation) {
            m_aEspionageTimeReductions.push_back(entry);
        } else {
            const auto reduction = entry.m_iReductionPercent - iReductionPercent;
            if (!reduction) continue;
            const EspionageTimeReduction updated{operation, reduction};
            m_aEspionageTimeReductions.push_back(updated);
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
            result = Localization::Lookup("LOC_ESPIONAGEOVERVIEW_MISSIONOUTCOME_GOLD");
        }
        result << GetSiphonedGold();
        return result;
    }

    if (GetStolenBoost() != -1) {
        {
            result = Localization::Lookup("LOC_ESPIONAGE_ESCAPE_BOOST_LOOT");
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
