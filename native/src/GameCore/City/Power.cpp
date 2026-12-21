#include "GameCore/City/Power.hpp"
#include "GameCore/ParentPtr.inl"

namespace GameCore::City {

// Linux XP2 RVA 0x28c0130
const GameCore::City::Instance & Power::GetCity() const {
    return *m_pCity;
}

GameCore::City::Instance & Power::EditCity() {
    return *m_pCity.edit();
}

} // namespace GameCore::City

#include "FixedPointT.inl"
#include "AutoVariableString.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x28be590
Power::Power()
    : m_xFreePower(0),
      m_xTemporaryPower(0),
      m_xRequiredPowerTotal(0),
      m_xRequiredPowerFromModifiers(0),
      m_bEverGeneratedPower(false),
      m_iTurnLastNotifiedNeedPower(0),
      m_iModifiedFreePower(0) {}

// Linux XP2 RVA 0x28be660
Power::~Power() = default;

// Linux XP2 RVA 0x28be6e0
void Power::DoTurnActivate() {
    RecalculatePower();
}

// Linux XP2 RVA 0x271d3a0
const GameCore::City::FreePowerSourceList & Power::GetFreePowerSources() const {
    return m_vFreePowerSources;
}

// Linux XP2 RVA 0x28c0140
int Power::GetModifiedFreePower() const {
    return m_iModifiedFreePower;
}

// Linux XP2 RVA 0x28bf090
void Power::ChangeModifiedFreePower(int iChange) {
    m_iModifiedFreePower += iChange;
    RecalculatePower();
}

// Linux XP2 RVA 0x21d6920
GameCore::FixedPoint Power::GetTemporaryPower() const {
    return m_xTemporaryPower;
}

// Linux XP2 RVA 0x271d440
const GameCore::City::TemporaryPowerSourceList & Power::GetTemporaryPowerSources() const {
    return m_vTemporaryPowerSources;
}

// Linux XP2 RVA 0x271d4e0
const GameCore::City::RequiredPowerSourceList & Power::GetRequiredPowerSources() const {
    return m_vRequiredPowerSources;
}

// Linux XP2 RVA 0x271d570
const GameCore::City::GeneratedPowerSourceList & Power::GetGeneratedPowerSources() const {
    return m_vGeneratedPowerSources;
}

// Linux XP2 RVA 0x28be6a0
void Power::Initialize(GameCore::City::Instance * pCity) {
    m_pCity = pCity;
    InitializeLists();
}

// Linux XP2 RVA 0x28be540
void Power::InitializeLists() {
    m_vFreePowerSources.clear();
    m_vFreePowerSources.reserve(5);
    m_vTemporaryPowerSources.clear();
    m_vRequiredPowerSources.clear();
    m_vGeneratedPowerSources.clear();
}

// Linux XP2 RVA 0x28bec70
GameCore::FixedPoint Power::GetRequiredPower() const {
    return m_xRequiredPowerTotal;
}

// Linux XP2 RVA 0x28bf870
void Power::ResetRequiredPower() {
    m_xRequiredPowerTotal = 0;
    m_vRequiredPowerSources.clear();
}

} // namespace GameCore::City
