#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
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
#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesArray.h"

namespace Serialization {

static const int CurrentVersion = 10;

// Linux XP2 RVA 0x28bdf70
OStream& operator<<(OStream& stream, const GameCore::City::FreePowerSource& value) {
    stream << CurrentVersion;
    stream << value.m_xAmount;
    stream << value.m_eSource;
    stream << value.m_iNumUniqueSources;
    stream << value.m_kLocation;
    return stream;
}

// Linux XP2 RVA 0x28be070
OStream& operator<<(OStream& stream, const GameCore::City::TemporaryPowerSource& value) {
    stream << CurrentVersion;
    stream << value.m_xAmount;
    stream << value.m_eSource;
    stream << value.m_kFromCity;
    return stream;
}

// Linux XP2 RVA 0x28be120
OStream& operator<<(OStream& stream, const GameCore::City::RequiredPowerSource& value) {
    stream << CurrentVersion;
    stream << value.m_xAmount;
    stream << value.m_eBuildingSource;
    stream << value.m_eProjectSource;
    return stream;
}

// Linux XP2 RVA 0x28be170
IStream& operator>>(IStream& stream, GameCore::City::RequiredPowerSource& value) {
    int version;
    stream >> version;
    stream >> value.m_xAmount;
    stream >> value.m_eBuildingSource;
    stream >> value.m_eProjectSource;
    return stream;
}

// Linux XP2 RVA 0x28be1c0
OStream& operator<<(OStream& stream, const GameCore::City::GeneratedPowerSource& value) {
    stream << CurrentVersion;
    stream << value.m_xAmount;
    stream << value.m_eSource;
    stream << value.m_xSourceConsumed;
    stream << value.m_kToCity;
    stream << value.m_kLocation;
    return stream;
}

// Linux XP2 RVA 0x28bdfd0
IStream& operator>>(IStream& stream, GameCore::City::FreePowerSource& value) {
    int version;
    stream >> version;
    stream >> value.m_xAmount;
    stream >> value.m_eSource;
    ReadVersioned(stream, value.m_iNumUniqueSources, version, 7, 0);
    ReadVersioned(stream, value.m_kLocation, version, 9, GameCore::PlotCoord());
    return stream;
}

// Linux XP2 RVA 0x28be220
IStream& operator>>(IStream& stream, GameCore::City::GeneratedPowerSource& value) {
    int version;
    stream >> version;
    stream >> value.m_xAmount;
    stream >> value.m_eSource;
    ReadVersioned(stream, value.m_xSourceConsumed, version, 9, 0);
    stream >> value.m_kToCity;
    ReadVersioned(stream, value.m_kLocation, version, 9, GameCore::PlotCoord());
    return stream;
}

// Linux XP2 RVA 0x28be2d0
OStream& operator<<(OStream& stream, const GameCore::City::Power& value) {
    stream << CurrentVersion;
    stream << value.m_xFreePower;
    stream << value.m_xTemporaryPower;
    stream << value.m_xRequiredPowerTotal;
    stream << value.m_xRequiredPowerFromModifiers;
    stream << value.m_bEverGeneratedPower;
    stream << value.m_iTurnLastNotifiedNeedPower;
    stream << value.m_vFreePowerSources;
    stream << value.m_vTemporaryPowerSources;
    stream << value.m_vRequiredPowerSources;
    stream << value.m_vGeneratedPowerSources;
    stream << value.m_iModifiedFreePower;
    return stream;
}

// Linux XP2 RVA 0x28be390
IStream& operator>>(IStream& stream, GameCore::City::Power& value) {
    value.InitializeLists();

    int version;
    stream >> version;
    stream >> value.m_xFreePower;
    stream >> value.m_xTemporaryPower;
    ReadVersioned(stream, value.m_xRequiredPowerTotal, version, 2, 0);
    ReadVersioned(stream, value.m_xRequiredPowerFromModifiers, version, 3, 0);
    ReadVersioned(stream, value.m_bEverGeneratedPower, version, 4, 0);
    ReadVersioned(stream, value.m_iTurnLastNotifiedNeedPower, version, 5, 0);
    ReadVersioned(stream, value.m_vFreePowerSources, version, 6, value.m_vFreePowerSources);
    ReadVersioned(stream, value.m_vTemporaryPowerSources, version, 6, value.m_vTemporaryPowerSources);
    ReadVersioned(stream, value.m_vRequiredPowerSources, version, 6, value.m_vRequiredPowerSources);
    ReadVersioned(stream, value.m_vGeneratedPowerSources, version, 8, value.m_vGeneratedPowerSources);
    ReadVersioned(stream, value.m_iModifiedFreePower, version, 10, 0);
    return stream;
}

} // namespace Serialization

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

// Linux XP2 RVA 0x28be6e0
void Power::DoTurnActivate() {
    RecalculatePower();
}

// Linux XP2 RVA 0x28bec20
bool Power::IsFullyPowered() const {
    if (GetMissingPower() > GameCore::FixedPoint(0)) return IsFullyPoweredByActiveProject();
    return true;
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

// Linux XP2 RVA 0x28bec70
GameCore::FixedPoint Power::GetRequiredPower() const {
    return m_xRequiredPowerTotal;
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
            0xd210fbfb, m_pCity->GetComponentID());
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
        0xeb589825,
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

namespace GameCore::City {
Power::~Power() = default;
}

// Linux XP2 RVA 0x28bfaf0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::FreePowerSource & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x28bfb40
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::TemporaryPowerSource & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x28bfb90
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::RequiredPowerSource & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x28bfbe0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::GeneratedPowerSource & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Streams of whole containers. The element operators live beside their types.
namespace Serialization {
OStream& operator<<(OStream&, const GameCore::AI::Operation::TeamDefinition&);
IStream& operator>>(IStream&, GameCore::AI::Operation::TeamDefinition&);
OStream& operator<<(OStream&, const GameCore::AI::Trade::CityTradeConnection&);
IStream& operator>>(IStream&, GameCore::AI::Trade::CityTradeConnection&);
OStream& operator<<(OStream&, const GameCore::City::GreatWorkSlot&);
IStream& operator>>(IStream&, GameCore::City::GreatWorkSlot&);
OStream& operator<<(OStream&, const GameCore::City::YieldChangeFromFeatures&);
IStream& operator>>(IStream&, GameCore::City::YieldChangeFromFeatures&);
OStream& operator<<(OStream&, const GameCore::City::TourismModifier&);
IStream& operator>>(IStream&, GameCore::City::TourismModifier&);
OStream& operator<<(OStream&, const GameCore::City::GreatWorkYieldModifier&);
IStream& operator>>(IStream&, GameCore::City::GreatWorkYieldModifier&);
OStream& operator<<(OStream&, const GameCore::City::FreePowerSource&);
IStream& operator>>(IStream&, GameCore::City::FreePowerSource&);
OStream& operator<<(OStream&, const GameCore::City::TemporaryPowerSource&);
IStream& operator>>(IStream&, GameCore::City::TemporaryPowerSource&);
OStream& operator<<(OStream&, const GameCore::City::RequiredPowerSource&);
IStream& operator>>(IStream&, GameCore::City::RequiredPowerSource&);
OStream& operator<<(OStream&, const GameCore::City::GeneratedPowerSource&);
IStream& operator>>(IStream&, GameCore::City::GeneratedPowerSource&);
OStream& operator<<(OStream&, const GameCore::City::ReligionInCity&);
IStream& operator>>(IStream&, GameCore::City::ReligionInCity&);
} // namespace Serialization

// Linux XP2 RVA 0x2165970
template Serialization::OStream& Serialization::operator<< <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> > const&);
// Linux XP2 RVA 0x21b6c10
template Serialization::OStream& Serialization::operator<< <GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> > const&);
// Linux XP2 RVA 0x2165880
template Serialization::OStream& Serialization::operator<< <GameCore::AI::Operation::TeamDefinition, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::Operation::TeamDefinition, Types::LinearAlloc::Default<1u, 0u> > const&);
// Linux XP2 RVA 0x2868970
template Serialization::OStream& Serialization::operator<< <GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> > const&);
// Linux XP2 RVA 0x28c5190
template Serialization::OStream& Serialization::operator<< <GameCore::City::ReligionInCity, Types::LinearAlloc::DefaultInline<GameCore::City::ReligionInCity, 7u, 51u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::City::ReligionInCity, Types::LinearAlloc::DefaultInline<GameCore::City::ReligionInCity, 7u, 51u, 0u> > const&);
// Linux XP2 RVA 0x28bfd20
template Serialization::OStream& Serialization::operator<< <GameCore::City::FreePowerSource>(Serialization::OStream&, eastl::vector<GameCore::City::FreePowerSource, eastl::allocator> const&);
// Linux XP2 RVA 0x2882af0
template Serialization::OStream& Serialization::operator<< <GameCore::City::TourismModifier>(Serialization::OStream&, eastl::vector<GameCore::City::TourismModifier, eastl::allocator> const&);
// Linux XP2 RVA 0x28bfde0
template Serialization::OStream& Serialization::operator<< <GameCore::City::RequiredPowerSource>(Serialization::OStream&, eastl::vector<GameCore::City::RequiredPowerSource, eastl::allocator> const&);
// Linux XP2 RVA 0x28bfe40
template Serialization::OStream& Serialization::operator<< <GameCore::City::GeneratedPowerSource>(Serialization::OStream&, eastl::vector<GameCore::City::GeneratedPowerSource, eastl::allocator> const&);
// Linux XP2 RVA 0x28bfd80
template Serialization::OStream& Serialization::operator<< <GameCore::City::TemporaryPowerSource>(Serialization::OStream&, eastl::vector<GameCore::City::TemporaryPowerSource, eastl::allocator> const&);
// Linux XP2 RVA 0x2882b50
template Serialization::OStream& Serialization::operator<< <GameCore::City::GreatWorkYieldModifier>(Serialization::OStream&, eastl::vector<GameCore::City::GreatWorkYieldModifier, eastl::allocator> const&);
// Linux XP2 RVA 0x2868a00
template Serialization::OStream& Serialization::operator<< <GameCore::City::YieldChangeFromFeatures, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::City::YieldChangeFromFeatures, Types::LinearAlloc::Default<1u, 0u> > const&);
// Linux XP2 RVA 0x28c8910
template Serialization::OStream& Serialization::operator<< <bool, Types::LinearAlloc::DefaultInline<bool, 64u, 51u, 0u> >(Serialization::OStream&, Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 51u, 0u> > const&);
// Linux XP2 RVA 0x28a2450
template Serialization::OStream& Serialization::operator<< <int, 64ul>(Serialization::OStream&, Types::StaticArray<int, 64ul> const&);
// Linux XP2 RVA 0x2165a90
template Serialization::IStream& Serialization::operator>><Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x21b6c70
template Serialization::IStream& Serialization::operator>><GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x2165900
template Serialization::IStream& Serialization::operator>><GameCore::AI::Operation::TeamDefinition, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::Operation::TeamDefinition, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x2868bd0
template Serialization::IStream& Serialization::operator>><GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x28c51f0
template Serialization::IStream& Serialization::operator>><GameCore::City::ReligionInCity, Types::LinearAlloc::DefaultInline<GameCore::City::ReligionInCity, 7u, 51u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::City::ReligionInCity, Types::LinearAlloc::DefaultInline<GameCore::City::ReligionInCity, 7u, 51u, 0u> >&);
// Linux XP2 RVA 0x28c0960
template Serialization::IStream& Serialization::operator>><GameCore::City::FreePowerSource>(Serialization::IStream&, eastl::vector<GameCore::City::FreePowerSource, eastl::allocator>&);
// Linux XP2 RVA 0x28834d0
template Serialization::IStream& Serialization::operator>><GameCore::City::TourismModifier>(Serialization::IStream&, eastl::vector<GameCore::City::TourismModifier, eastl::allocator>&);
// Linux XP2 RVA 0x28c1300
template Serialization::IStream& Serialization::operator>><GameCore::City::RequiredPowerSource>(Serialization::IStream&, eastl::vector<GameCore::City::RequiredPowerSource, eastl::allocator>&);
// Linux XP2 RVA 0x28c1810
template Serialization::IStream& Serialization::operator>><GameCore::City::GeneratedPowerSource>(Serialization::IStream&, eastl::vector<GameCore::City::GeneratedPowerSource, eastl::allocator>&);
// Linux XP2 RVA 0x28c0de0
template Serialization::IStream& Serialization::operator>><GameCore::City::TemporaryPowerSource>(Serialization::IStream&, eastl::vector<GameCore::City::TemporaryPowerSource, eastl::allocator>&);
// Linux XP2 RVA 0x2883c90
template Serialization::IStream& Serialization::operator>><GameCore::City::GreatWorkYieldModifier>(Serialization::IStream&, eastl::vector<GameCore::City::GreatWorkYieldModifier, eastl::allocator>&);
// Linux XP2 RVA 0x286ae20
template Serialization::IStream& Serialization::operator>><GameCore::City::YieldChangeFromFeatures, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::City::YieldChangeFromFeatures, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x28c8970
template Serialization::IStream& Serialization::operator>><bool, Types::LinearAlloc::DefaultInline<bool, 64u, 51u, 0u> >(Serialization::IStream&, Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 51u, 0u> >&);
// Linux XP2 RVA 0x289d2c0
template Serialization::IStream& Serialization::operator>><int, 64ul>(Serialization::IStream&, Types::StaticArray<int, 64ul>&);

namespace Serialization {

// Linux XP2 RVA 0x28be0c0
IStream& operator>>(IStream& stream, GameCore::City::TemporaryPowerSource& value) {
    int version;
    stream >> version;
    stream >> value.m_xAmount;
    stream >> value.m_eSource;
    ReadVersioned(stream, value.m_kFromCity, version, 7, value.m_kFromCity);
    return stream;
}

} // namespace Serialization

namespace GameCore::City {

// Linux XP2 RVA 0x28be540
void Power::InitializeLists() {
    m_vFreePowerSources.clear();
    m_vFreePowerSources.reserve(5);
    m_vTemporaryPowerSources.clear();
    m_vRequiredPowerSources.clear();
    m_vGeneratedPowerSources.clear();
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

// Linux XP2 RVA 0x28bf870
void Power::ResetRequiredPower() {
    m_xRequiredPowerTotal = 0;
    m_vRequiredPowerSources.clear();
}

} // namespace GameCore::City
