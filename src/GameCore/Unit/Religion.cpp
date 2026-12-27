#include "GameCore/Unit/PlunderFaith.inl"
#include "GameCore/ParentPtr.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Unit/Instance.hpp"

// Linux XP2 RVA 0x20e0910
bool GameCore::Unit::Religion::IsNoForeignSpread() const {
    return m_bNoForeignSpread;
}

// Linux XP2 RVA 0x2422700
void GameCore::Unit::Religion::SetConvertsBarbarians(bool bNewValue) {
    this->m_bConvertsBarbarians = bNewValue;
}

// Linux XP2 RVA 0x2422d20
void GameCore::Unit::Religion::SetNoForeignSpread(bool bNewValue) {
    this->m_bNoForeignSpread = bNewValue;
}

// Linux XP2 RVA 0x2ce6460
bool GameCore::Unit::Religion::IsConvertsBarbarians() const {
    return m_bConvertsBarbarians;
}

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c43e30
Religion::Religion() = default;

// Linux XP2 RVA 0x2c43e60
Religion::~Religion() = default;

// Linux XP2 RVA 0x213ccc0
int Religion::GetSpreadCharges() const {
    return m_iSpreadCharges;
}

// Linux XP2 RVA 0x213ccf0
int Religion::GetEvictPercent() const {
    return m_iEvictPercent;
}

// Linux XP2 RVA 0x2422840
void Religion::ChangeEvictPercent(int iDelta) {
    m_iEvictPercent += iDelta;
}

// Linux XP2 RVA 0x2422920
void Religion::ChangeForeignSpreadModifier(int iDelta) {
    m_iForeignSpreadModifier += iDelta;
}

// Linux XP2 RVA 0x2422bb0
void Religion::SetInitiationYield(YieldTypes eYield) {
    m_eInitiationYield = eYield;
}

// Linux XP2 RVA 0x2422bc0
void Religion::SetInitiationAmount(int iNewValue) {
    m_iInitiationAmount = iNewValue;
}

// Linux XP2 RVA 0x2422be0
void Religion::AddLandVictorySpread() {
    ++m_iLandVictorySpread;
}

// Linux XP2 RVA 0x2422bf0
void Religion::RemoveLandVictorySpread() {
    --m_iLandVictorySpread;
}

// Linux XP2 RVA 0x2422ce0
void Religion::ChangeNWDeferredCharges(int iChange) {
    m_iNWDeferredCharges += iChange;
}

// Linux XP2 RVA 0x2423080
void Religion::SetRelicUponDeath(RelicSource eSource) {
    m_eRelicSource = eSource;
}

// Linux XP2 RVA 0x2428fc0
void Religion::ChangeDistrictFaithOnPlunder(int bNewValue) {
    m_iPlunderDistrictFaithYield += bNewValue;
}

// Linux XP2 RVA 0x2428fe0
void Religion::ChangeImprovementFaithOnPlunder(int bNewValue) {
    m_iPlunderImprovementFaithYield += bNewValue;
}

// Linux XP2 RVA 0x28e0430
RelicSource Religion::IsRelicUponDeath() const {
    return m_eRelicSource;
}

// Linux XP2 RVA 0x28e1200
bool Religion::IsLandVictorySpread() const {
    return m_iLandVictorySpread > 0;
}

// Linux XP2 RVA 0x2bf0eb0
int Religion::GetNWDeferredCharges() const {
    return m_iNWDeferredCharges;
}

// Linux XP2 RVA 0x2c43e80
void Religion::Initialize(Instance* pUnit) {
    m_pUnit = pUnit;
    Reset();
}

// Linux XP2 RVA 0x2c43fa0
void Religion::SetReligionType(ReligionTypes eNewValue) {
    m_eReligionType = Types::GetIndex(eNewValue);
}

// Linux XP2 RVA 0x2ce6290
void Religion::ChangeReligiousStrength(int iChange) {
    m_iReligiousStrength += iChange;
}

// Linux XP2 RVA 0x2ce63e0
void Religion::SetEvictPercent(int iNewValue) {
    m_iEvictPercent = iNewValue;
}

// Linux XP2 RVA 0x2ce63f0
int Religion::GetForeignSpreadModifier() const {
    return m_iForeignSpreadModifier;
}

// Linux XP2 RVA 0x2ce6400
void Religion::SetForeignSpreadModifier(int iNewValue) {
    m_iForeignSpreadModifier = iNewValue;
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
        Reporting::Event::Send(Reporting::Event::Type(0xb2176dc4u), m_pUnit->GetComponentID(),
                               m_iSpreadCharges, previous);
    }
}

// Linux XP2 RVA 0x2c44100
void Religion::ChangeReligiousHealCharges(int iChange) {
    const int previous = m_iReligiousHealCharges;
    m_iReligiousHealCharges += iChange;
    if (iChange && !m_pUnit.IsNULL()) {
        Reporting::Event::Send(Reporting::Event::Type(0xb2176dc4u), m_pUnit->GetComponentID(),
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
