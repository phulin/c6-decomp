#include "AutoVariable/ToString.inl"
#include "GameCore/City/Power.hpp"
#include "GameCore/City/Power.inl"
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
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Project_XP2.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/City/BuildQueue.inl"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Localization/Functions.hpp"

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

// Linux XP2 RVA 0x28bec90
GameCore::FixedPoint Power::GetFreePower() const {
    const int iModifier = GetModifiedFreePower();
    const GameCore::FixedPoint & xFreePower = m_xFreePower;
    if (iModifier > 0) {
        GameCore::FixedPoint xPercentage(GetModifiedFreePower() + 100);
        return xFreePower.ScaleByPercentage(xPercentage, nullptr);
    }
    return xFreePower;
}

// Linux XP2 RVA 0x28bec20
bool Power::IsFullyPowered() const {
    return GetMissingPower() <= GameCore::FixedPoint(0) || IsFullyPoweredByActiveProject();
}

// Linux XP2 RVA 0x21d5390
GameCore::FixedPoint Power::GetMissingPower() const {
    return GetRequiredPower() - GetFreePower() - GetTemporaryPower();
}

// Linux XP2 RVA 0x271d3a0
const GameCore::City::FreePowerSourceList & Power::GetFreePowerSources() const {
    return m_vFreePowerSources;
}

// Linux XP2 RVA 0x28bf090
void Power::ChangeModifiedFreePower(int iChange) {
    m_iModifiedFreePower += iChange;
    RecalculatePower();
}

// Linux XP2 RVA 0x28bed00
GameCore::FixedPoint Power::GetFreePowerAtPlot(GameCore::PlotCoord kLocation) const {
    if (GetModifiedFreePower() > 0) {
        const GameCore::City::FreePowerSource * pkFound = eastl::find_if(
            m_vFreePowerSources.begin(), m_vFreePowerSources.end(),
            [kLocation](GameCore::City::FreePowerSource kSource) {
                return kSource.m_kLocation == kLocation;
            });
        if (pkFound != nullptr && pkFound != m_vFreePowerSources.end()) {
            const GameCore::FixedPoint xFreePower = pkFound->m_xAmount;
            GameCore::FixedPoint xPercentage(GetModifiedFreePower() + 100);
            return xFreePower.ScaleByPercentage(xPercentage, nullptr);
        }
        return GameCore::FixedPoint(0);
    }
    return GameCore::FixedPoint(0);
}

// Linux XP2 RVA 0x28bee50
void Power::ChangeFreePower(GameCore::FixedPoint xFreePower,
    GameCore::FreePowerSourceTypes eSource, GameCore::PlotCoord kLocation) {
    if (xFreePower != GameCore::FixedPoint(0)) {
        const int iSource = static_cast<int>(eSource);
        m_xFreePower += xFreePower;
        if (!(m_xFreePower >= GameCore::FixedPoint(0))) {
            m_xFreePower = 0;
        }

        GameCore::City::FreePowerSource * pkFound = eastl::find_if(
            m_vFreePowerSources.begin(), m_vFreePowerSources.end(),
            [iSource, kLocation](GameCore::City::FreePowerSource & kSource) {
                return static_cast<int>(kSource.m_eSource) == iSource
                    && kSource.m_kLocation == kLocation;
            });
        if (pkFound != nullptr && pkFound != m_vFreePowerSources.end()) {
            pkFound->m_xAmount += xFreePower;
            const bool bAddedSource = xFreePower > GameCore::FixedPoint(0);
            const int iUniqueSourceCount = pkFound->m_iNumUniqueSources;
            pkFound->m_iNumUniqueSources = iUniqueSourceCount + 2 * bAddedSource - 1;
            if (!(pkFound->m_xAmount >= GameCore::FixedPoint(0))) {
                pkFound->m_xAmount = 0;
            }
            if (pkFound->m_iNumUniqueSources < 0) {
                pkFound->m_iNumUniqueSources = 0;
            }
        } else {
            GameCore::City::FreePowerSource kNewSource(
                xFreePower, eSource, 1, kLocation);
            if (!(kNewSource.m_xAmount >= GameCore::FixedPoint(0))) {
                kNewSource.m_xAmount = 0;
            }
            if (kNewSource.m_iNumUniqueSources < 0) {
                kNewSource.m_iNumUniqueSources = 0;
            }
            m_vFreePowerSources.push_back(kNewSource);
        }

        RecalculatePower();
    }
    return;
}

// Linux XP2 RVA 0x21d6920
GameCore::FixedPoint Power::GetTemporaryPower() const {
    return m_xTemporaryPower;
}

// Linux XP2 RVA 0x28bf0a0
void Power::ChangeTemporaryPower(GameCore::FixedPoint xTemporaryPower,
    GameCore::ResourceTypes eSource, GameCore::FixedPoint xSourceConsumed,
    GameCore::Player::CityID kFromCity, GameCore::PlotCoord kFromLocation) {
    if (!kFromCity.IsValid() || !kFromLocation.IsValid()) {
        return;
    }

    if (!(xTemporaryPower != GameCore::FixedPoint(0))) {
        return;
    }

    m_xTemporaryPower += xTemporaryPower;
    if (!(m_xTemporaryPower >= GameCore::FixedPoint(0))) {
        m_xTemporaryPower = 0;
    }

    GameCore::City::TemporaryPowerSource * pkFound = eastl::find_if(
        m_vTemporaryPowerSources.begin(), m_vTemporaryPowerSources.end(),
        [eSource, kFromCity](GameCore::City::TemporaryPowerSource & kSource) {
            return kSource.m_eSource == eSource && kSource.m_kFromCity == kFromCity;
        });
    if (pkFound != nullptr && pkFound != m_vTemporaryPowerSources.end()) {
        pkFound->m_xAmount += xTemporaryPower;
        if (!(pkFound->m_xAmount >= GameCore::FixedPoint(0))) {
            pkFound->m_xAmount = 0;
        }
    } else {
        GameCore::City::TemporaryPowerSource kNewSource(xTemporaryPower, eSource, kFromCity);
        if (!(kNewSource.m_xAmount >= GameCore::FixedPoint(0))) {
            kNewSource.m_xAmount = 0;
        }
        m_vTemporaryPowerSources.push_back(kNewSource);
    }

    GameCore::City::Instance * pkFromCity = GameCore::City::CManager::EditCity(kFromCity);
    if (pkFromCity != nullptr) {
        pkFromCity->EditPower().ChangeGeneratedPower(xTemporaryPower, eSource,
            xSourceConsumed, GetCity().GetComponentID(), kFromLocation);
    }

    RecalculatePower();
    GameCore::Game::Instance * pkGame = GameCore::Context::Globals::EditGame();
    if (pkGame != nullptr) {
        pkGame->GetSignals().OnCityPowerGeneratedFromResource.Dispatch(m_pCity.get(), eSource);
    }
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

// Linux XP2 RVA 0x28bf570
void Power::ResetTemporaryPower() {
    m_xTemporaryPower = 0;
    auto temporaryIt = m_vTemporaryPowerSources.begin();
    const auto temporaryEnd = m_vTemporaryPowerSources.end();
    for (; temporaryIt != temporaryEnd; ++temporaryIt) {
        temporaryIt->m_xAmount = 0;
    }
    auto generatedIt = m_vGeneratedPowerSources.begin();
    const auto generatedEnd = m_vGeneratedPowerSources.end();
    for (; generatedIt != generatedEnd; ++generatedIt) {
        generatedIt->m_xAmount = 0;
        generatedIt->m_xSourceConsumed = 0;
    }
}

// Linux XP2 RVA 0x28bf620
void Power::ChangeRequiredPowerFromModifiers(GameCore::FixedPoint xRequiredPower) {
    if (!(xRequiredPower != GameCore::FixedPoint(0))) {
        return;
    }

    m_xRequiredPowerFromModifiers += xRequiredPower;
    if (!(m_xRequiredPowerFromModifiers >= GameCore::FixedPoint(0))) {
        m_xRequiredPowerFromModifiers = 0;
    }
    RecalculatePower();
}

// Linux XP2 RVA 0x28bf6a0
bool Power::IsFullyPoweredByActiveProject() const {
    const GameCore::ProjectTypes eActiveProject = GetCity().GetBuildQueue().GetCurrentProductionProject();
    if (eActiveProject == static_cast<GameCore::ProjectTypes>(-1)) {
        return false;
    }

    const GameCore::Definition::Project * pkProjectInfo =
        GameCore::Definitions::GetProjectDefinitions().Find(
            static_cast<unsigned int>(eActiveProject));
    if (pkProjectInfo == nullptr) {
        return false;
    }

    const GameCore::Definition::Project_XP2 * pkProjectXP2Info =
        GameCore::Definitions::GetProject_XP2Definitions().Find(pkProjectInfo->GetProjectTypeHash());
    if (pkProjectXP2Info == nullptr) {
        return false;
    }

    if (pkProjectXP2Info->IsFullyPoweredWhileActive().IsValid()) {
        if (pkProjectXP2Info->IsFullyPoweredWhileActive().Get()) return true;
    }
    return false;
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

// Linux XP2 RVA 0x28be6f0
void Power::RecalculatePower() {
    ResetRequiredPower();
    const bool bWasMissingPower = GetMissingPower() > GameCore::FixedPoint(0);

    const GameCore::Player::Instance & kPlayer =
        GameCore::Context::Globals::GetPlayer(GetCity().GetOwner());
    if (kPlayer.IsMajor()) {
        const auto & kBuildingDefinitions = GameCore::Definitions::GetBuilding_XP2Definitions();
        for (const auto * pkBuildingXP2Info : kBuildingDefinitions) {
            GameCore::FixedPoint xBuildingRequiredPower(pkBuildingXP2Info->GetRequiredPower());
            if (xBuildingRequiredPower > GameCore::FixedPoint(0)) {
                const unsigned int buildingHash = pkBuildingXP2Info->GetBuildingTypeHash();
                const GameCore::Definition::Building * pkBuildingInfo =
                    GameCore::Definitions::GetBuildingDefinitions().Find(buildingHash);
                if (pkBuildingInfo != nullptr) {
                    const GameCore::BuildingTypes eBuilding = static_cast<GameCore::BuildingTypes>(
                        pkBuildingInfo->GetCollectionIndex());
                    if (GetCity().GetBuildings().HasBuilding(eBuilding)
                        && !GetCity().GetBuildings().IsPillaged(eBuilding)) {
                        ChangeRequiredPower(xBuildingRequiredPower, eBuilding,
                            static_cast<GameCore::ProjectTypes>(-1));
                    }
                }
            }
        }

        const GameCore::ProjectTypes eActiveProject =
            GetCity().GetBuildQueue().GetCurrentProductionProject();
        if (eActiveProject != static_cast<GameCore::ProjectTypes>(-1)) {
            const GameCore::Definition::Project * pkProjectInfo =
                GameCore::Definitions::GetProjectDefinitions().Find(
                    static_cast<unsigned int>(eActiveProject));
            if (pkProjectInfo != nullptr) {
                const GameCore::Definition::Project_XP2 * pkProjectXP2Info =
                    GameCore::Definitions::GetProject_XP2Definitions().Find(
                        pkProjectInfo->GetProjectTypeHash());
                if (pkProjectXP2Info != nullptr) {
                    if (pkProjectXP2Info->GetRequiredPowerWhileActive() != 0) {
                        ChangeRequiredPower(GameCore::FixedPoint(
                            pkProjectXP2Info->GetRequiredPowerWhileActive()),
                            static_cast<GameCore::BuildingTypes>(-1), eActiveProject);
                    }
                }
            }
        }

        if (m_xRequiredPowerFromModifiers != GameCore::FixedPoint(0)) {
            ChangeRequiredPower(m_xRequiredPowerFromModifiers,
                static_cast<GameCore::BuildingTypes>(-1),
                static_cast<GameCore::ProjectTypes>(-1));
        }
    }

    GameCore::Game::Instance * pkGame = GameCore::Context::Globals::EditGame();
    if (pkGame != nullptr) {
        GameCore::Game::Signals & kSignals = pkGame->GetSignals();
        bool bHasPower = false;
        const bool bFirstTime = !m_bEverGeneratedPower;
        if (bFirstTime) {
            bHasPower = GetFreePower() + GetTemporaryPower() > GameCore::FixedPoint(0);
        }
        kSignals.OnCityPowerChanged.Dispatch(m_pCity.get(), bHasPower);
        if (!m_bEverGeneratedPower && bHasPower) {
            m_bEverGeneratedPower = true;
        }
    }

    const bool bMissingPower = GetMissingPower() > GameCore::FixedPoint(0);
    if (bWasMissingPower != bMissingPower) {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xd210fbfb), m_pCity->GetComponentID());
    }
}

// Linux XP2 RVA 0x28bea80
void Power::CheckNotifications() {
    if (IsFullyPowered()) {
        return;
    }

    GameCore::Game::Instance * pkGame = GameCore::Context::Globals::GetGame();
    if (pkGame == nullptr) {
        return;
    }

    const int iCurrentTurn = pkGame->GetCurrentGameTurn();
    if (iCurrentTurn < m_iTurnLastNotifiedNeedPower + 10) {
        return;
    }
    m_iTurnLastNotifiedNeedPower = iCurrentTurn;

    Localization::String szMessage = Localization::Lookup(
        "LOC_NOTIFICATION_CITY_UNPOWERED_MESSAGE");
    Localization::String szSummary = Localization::Lookup(
        "LOC_NOTIFICATION_CITY_UNPOWERED_SUMMARY");
    szSummary << GetCity().GetName();
    szSummary << GetRequiredPower().AsInt();
    szSummary << (GetFreePower() + GetTemporaryPower()).AsInt();

    GameCore::Reporting::Notification::Send(GetCity().GetOwner(),
        GameCore::Reporting::Notification::Type(0xeb589825),
        GetCity().GetComponentID(), szMessage, szSummary);
}

// Linux XP2 RVA 0x28bf890
void Power::ChangeRequiredPower(GameCore::FixedPoint xRequiredPower,
    GameCore::BuildingTypes eBuilding, GameCore::ProjectTypes eProject) {
    if (eBuilding != static_cast<GameCore::BuildingTypes>(-1)
        && eProject != static_cast<GameCore::ProjectTypes>(-1)) {
        return;
    }

    if (!(xRequiredPower != GameCore::FixedPoint(0))) {
        return;
    }

    m_xRequiredPowerTotal += xRequiredPower;
    if (!(m_xRequiredPowerTotal >= GameCore::FixedPoint(0))) {
        m_xRequiredPowerTotal = 0;
    }

    GameCore::City::RequiredPowerSource * pkFound = eastl::find_if(
        m_vRequiredPowerSources.begin(), m_vRequiredPowerSources.end(),
        [eBuilding, eProject](GameCore::City::RequiredPowerSource & kSource) {
            return kSource.m_eBuildingSource == eBuilding
                && kSource.m_eProjectSource == eProject;
        });
    if (pkFound != nullptr && pkFound != m_vRequiredPowerSources.end()) {
        pkFound->m_xAmount += xRequiredPower;
        if (!(pkFound->m_xAmount >= GameCore::FixedPoint(0))) {
            pkFound->m_xAmount = 0;
        }
    } else {
        GameCore::City::RequiredPowerSource kNewRequirement(
            xRequiredPower, eBuilding, eProject);
        if (!(kNewRequirement.m_xAmount >= GameCore::FixedPoint(0))) {
            kNewRequirement.m_xAmount = 0;
        }
        m_vRequiredPowerSources.push_back(kNewRequirement);
    }
}

// Linux XP2 RVA 0x28bf380
void Power::ChangeGeneratedPower(GameCore::FixedPoint xGeneratedPower,
    GameCore::ResourceTypes eSource, GameCore::FixedPoint xSourceConsumed,
    GameCore::Player::CityID kToCity, GameCore::PlotCoord kFromLocation) {
    if (!kToCity.IsValid()) {
        return;
    }

    if (!(xGeneratedPower != GameCore::FixedPoint(0))) {
        return;
    }

    GameCore::City::GeneratedPowerSource * pkFound = eastl::find_if(
        m_vGeneratedPowerSources.begin(), m_vGeneratedPowerSources.end(),
        [eSource, kToCity, kFromLocation](GameCore::City::GeneratedPowerSource & kSource) {
            return kSource.m_eSource == eSource && kSource.m_kToCity == kToCity
                && kSource.m_kLocation == kFromLocation;
        });
    if (pkFound != nullptr && pkFound != m_vGeneratedPowerSources.end()) {
        pkFound->m_xAmount += xGeneratedPower;
        pkFound->m_xSourceConsumed += xSourceConsumed;
        if (!(pkFound->m_xAmount >= GameCore::FixedPoint(0))) {
            pkFound->m_xAmount = 0;
        }
        if (!(pkFound->m_xSourceConsumed >= GameCore::FixedPoint(0))) {
            pkFound->m_xSourceConsumed = 0;
        }
    } else {
        GameCore::City::GeneratedPowerSource kNewSource(xGeneratedPower, eSource,
            xSourceConsumed, kToCity, kFromLocation);
        if (!(kNewSource.m_xAmount >= GameCore::FixedPoint(0))) {
            kNewSource.m_xAmount = 0;
        }
        m_vGeneratedPowerSources.push_back(kNewSource);
    }
}

// Linux XP2 RVA 0x28bf750
AutoVariableString Power::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_xFreePower = %d, m_xTemporaryPower = %d, m_xRequiredPowerTotal = %d, m_xRequiredPowerFromModifiers = %d, m_bEverGeneratedPower = %d, m_iTurnLastNotifiedNeedPower = %d, ",
        m_xFreePower.AsFloat(), m_xTemporaryPower.AsFloat(), m_xRequiredPowerTotal.AsFloat(),
        m_xRequiredPowerFromModifiers.AsFloat(), m_bEverGeneratedPower,
        m_iTurnLastNotifiedNeedPower);
    text.append("m_vFreePowerSources = ");
    text << m_vFreePowerSources;
    text.append("m_vTemporaryPowerSources = ");
    text << m_vTemporaryPowerSources;
    text.append("m_vRequiredPowerSources = ");
    text << m_vRequiredPowerSources;
    text.append("m_vGeneratedPowerSources = ");
    text << m_vGeneratedPowerSources;
    return text;
}

} // namespace GameCore::City

// Linux XP2 RVA 0x28bfaa0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::Power & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
