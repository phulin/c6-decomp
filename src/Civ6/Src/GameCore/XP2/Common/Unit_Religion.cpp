#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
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
#include "Reconstruction/src/Serialization/GameContainers.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_STL.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesArray.h"

namespace Serialization {

static const int InitiationYieldPopulation_CurrentVersion = 1;

// Linux XP2 RVA 0x2c43db0
OStream& operator<<(OStream& stream, const GameCore::Unit::InitiationYieldPopulation& value) {
    stream << InitiationYieldPopulation_CurrentVersion;
    stream << value.m_eYieldType;
    stream << value.m_iPopulationAmount;
    return stream;
}

// Linux XP2 RVA 0x2c43df0
IStream& operator>>(IStream& stream, GameCore::Unit::InitiationYieldPopulation& value) {
    int version;
    stream >> version;
    stream >> value.m_eYieldType;
    stream >> value.m_iPopulationAmount;
    return stream;
}

static const int CurrentVersion = 8;

// Linux XP2 RVA 0x2c43ad0
OStream& operator<<(OStream& stream, const GameCore::Unit::Religion& value) {
    stream << CurrentVersion;
    stream << value.m_iReligiousStrength;
    stream << value.m_eReligionType;
    stream << value.m_iSpreadCharges;
    stream << value.m_iReligiousHealCharges;
    stream << value.m_iNWDeferredCharges;
    stream << value.m_eInitiationYield;
    stream << value.m_iInitiationAmount;
    stream << value.m_iEvictPercent;
    stream << value.m_iForeignSpreadModifier;
    stream << value.m_bConvertsBarbarians;
    stream << value.m_bNoForeignSpread;
    stream << value.m_bRelicUponDeath;
    stream << value.m_bLandVictorySpread;
    stream << value.m_iLandVictorySpread;
    stream << value.m_iPlunderImprovementFaithYield;
    stream << value.m_iPlunderDistrictFaithYield;
    stream << value.m_aInitiationYieldPopulation;
    stream << value.m_eRelicSource;
    return stream;
}

// Linux XP2 RVA 0x2c43bd0
IStream& operator>>(IStream& stream, GameCore::Unit::Religion& value) {
    int version;
    stream >> version;
    stream >> value.m_iReligiousStrength;
    stream >> value.m_eReligionType;
    stream >> value.m_iSpreadCharges;
    ReadVersioned(stream, value.m_iReligiousHealCharges, version, 3, false);
    stream >> value.m_iNWDeferredCharges;
    stream >> value.m_eInitiationYield;
    stream >> value.m_iInitiationAmount;
    stream >> value.m_iEvictPercent;
    stream >> value.m_iForeignSpreadModifier;
    stream >> value.m_bConvertsBarbarians;
    stream >> value.m_bNoForeignSpread;
    ReadVersioned(stream, value.m_bRelicUponDeath, version, 2, false);
    ReadVersioned(stream, value.m_bLandVictorySpread, version, 4, false);
    ReadVersioned(stream, value.m_iLandVictorySpread, version, 7, 0);
    ReadVersioned(stream, value.m_iPlunderImprovementFaithYield, version, 5, 0);
    ReadVersioned(stream, value.m_iPlunderDistrictFaithYield, version, 5, 0);
    ReadVersioned(stream, value.m_aInitiationYieldPopulation, version, 6, value.m_aInitiationYieldPopulation);
    ReadVersioned(stream, value.m_eRelicSource, version, 8, static_cast<GameCore::RelicSource>(-1));
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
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
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c43e80
void Religion::Initialize(Instance* pUnit) {
    m_pUnit = pUnit;
    Reset();
}

// Linux XP2 RVA 0x2c43fa0
void Religion::SetReligionType(ReligionTypes eNewValue) {
    m_eReligionType = Types::GetIndex(eNewValue);
}

// Linux XP2 RVA 0x2c43ec0
void Religion::Reset() {
    const auto& units = Definitions::GetUnitDefinitions();
    m_iReligiousStrength = units.At(static_cast<uint>(m_pUnit->GetType()))->GetReligiousStrength();
    m_eReligionType = ReligionTypes::NO_RELIGION;
    m_iSpreadCharges = units.At(static_cast<uint>(m_pUnit->GetType()))->GetSpreadCharges();
    m_iReligiousHealCharges = units.At(static_cast<uint>(m_pUnit->GetType()))->GetReligiousHealCharges();
    m_iNWDeferredCharges = 0;
    m_eInitiationYield = YieldTypes::NO_YIELD;
    m_iInitiationAmount = 0;
    m_iEvictPercent = units.At(static_cast<uint>(m_pUnit->GetType()))->GetReligionEvictPercent();
    m_iForeignSpreadModifier = 0;
    m_bConvertsBarbarians = m_bNoForeignSpread = m_bRelicUponDeath = m_bLandVictorySpread = false;
    m_iLandVictorySpread = 0;
    m_iPlunderImprovementFaithYield = m_iPlunderDistrictFaithYield = 0;
    m_eRelicSource = RelicSource::NO_RELIC_SOURCE;
    m_aInitiationYieldPopulation.clear();
}

// Linux XP2 RVA 0x2c44090
void Religion::ChangeSpreadCharges(int iChange) {
    const int previous = m_iSpreadCharges;
    m_iSpreadCharges += iChange;
    if (iChange && !m_pUnit.IsNULL()) {
        Reporting::Event::Send(0xb2176dc4u, m_pUnit->GetComponentID(),
                               m_iSpreadCharges, previous);
    }
}

// Linux XP2 RVA 0x2c44100
void Religion::ChangeReligiousHealCharges(int iChange) {
    const int previous = m_iReligiousHealCharges;
    m_iReligiousHealCharges += iChange;
    if (iChange && !m_pUnit.IsNULL()) {
        Reporting::Event::Send(0xb2176dc4u, m_pUnit->GetComponentID(),
                               m_iReligiousHealCharges, previous);
    }
}

// Linux XP2 RVA 0x2c44170
void Religion::ChangeInitiationYieldPopulation(YieldTypes eYield, int iPopulationAmount) {
    if (iPopulationAmount > 0) {
        const InitiationYieldPopulation entry{eYield, iPopulationAmount};
        m_aInitiationYieldPopulation.push_back(entry);
    } else if (iPopulationAmount < 0) {
        auto previous = m_aInitiationYieldPopulation;
        m_aInitiationYieldPopulation.clear();
        for (const auto& entry : previous) {
            if (entry.m_eYieldType != eYield || entry.m_iPopulationAmount != -iPopulationAmount)
                m_aInitiationYieldPopulation.push_back(entry);
        }
    }
}

// Linux XP2 RVA 0x2c44230
int Religion::GetInitiationYieldPopulation(YieldTypes eYield) const {
    int amount = 0;
    for (const auto& entry : m_aInitiationYieldPopulation) {
        if (entry.m_eYieldType == eYield) amount += entry.m_iPopulationAmount;
    }
    return amount;
}

// Linux XP2 RVA 0x2c43fb0
AutoVariableString Religion::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_iReligiousStrength: %i m_eReligionType: %i m_iSpreadCharges: %i _iSReligiousHealCharges: %i m_iNWDeferredCharges: %i m_eInitiationYield: %i m_iInitiationAmount: %i m_iEvictPercent: %i m_iForeignSpreadModifier: %i m_bConvertsBarbarians: %i m_bNoForeignSpread: %i m_bRelicUponDeath: %i m_iLandVictorySpread %i m_iPlunderImprovementFaithYield %i m_iPlunderDistrictFaithYield %i m_eRelicSource %i",
        m_iReligiousStrength, m_eReligionType, m_iSpreadCharges, m_iReligiousHealCharges,
        m_iNWDeferredCharges, m_eInitiationYield, m_iInitiationAmount, m_iEvictPercent,
        m_iForeignSpreadModifier, m_bConvertsBarbarians, m_bNoForeignSpread, m_bRelicUponDeath,
        m_iLandVictorySpread, m_iPlunderImprovementFaithYield, m_iPlunderDistrictFaithYield,
        m_eRelicSource);
    return text;
}

} // namespace GameCore::Unit

// Linux XP2 RVA 0x2c44280
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::Religion & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::Unit {
Religion::Religion() = default;
}

namespace GameCore::Unit {
Religion::~Religion() = default;
}
