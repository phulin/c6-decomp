#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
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
#include "CivTech/Libs/Types/Types_Pair.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_MODE.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Tourism.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.h"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Palette.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_List.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Improvement.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Repository.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Initializer.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Rules/Improvements/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Placement/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include <cmath>
#include <cstdint>
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"

namespace GameCore { extern YieldTypes YIELD_FOOD; }

namespace Serialization {

static const int CurrentVersion = 17;

// Linux XP2 RVA 0x287f7d0
OStream& operator<<(OStream& stream, const GameCore::City::TourismModifier& value) {
    stream << CurrentVersion;
    stream << value.m_eImprovement;
    stream << value.m_eGreatWorkObject;
    stream << value.m_bAffectsWonder;
    stream << value.m_bAffectsReligiousTourism;
    stream << value.m_iScalingFactor;
    stream << value.m_iTourismModifierID;
    return stream;
}

// Linux XP2 RVA 0x287f8f0
OStream& operator<<(OStream& stream, const GameCore::City::GreatWorkYieldModifier& value) {
    stream << CurrentVersion;
    stream << value.m_eGreatWorkObject;
    stream << value.m_eYield;
    stream << value.m_iYieldChange;
    stream << value.m_iScalingFactor;
    return stream;
}

// Linux XP2 RVA 0x287f950
IStream& operator>>(IStream& stream, GameCore::City::GreatWorkYieldModifier& value) {
    int version;
    stream >> version;
    stream >> value.m_eGreatWorkObject;
    if (version >= 8)
        stream >> value.m_eYield;
    else
        value.m_eYield = GameCore::YIELD_FOOD;
    ReadVersioned(stream, value.m_iYieldChange, version, 7, 0);
    stream >> value.m_iScalingFactor;
    return stream;
}

// Linux XP2 RVA 0x287fad0
IStream& operator>>(IStream& stream, GameCore::City::Culture& value) {
    int version;
    stream >> version;
    stream >> value.m_xCulture;
    stream >> value.m_iPlotsAcquired;
    stream >> value.m_iBorderExpansionModifier;
    if (version <= 2) {
        int legacyValue;
        ReadVersioned(stream, legacyValue, version, 2, 0);
        bool legacyFlag;
        ReadVersioned(stream, legacyFlag, version, 2, 0);
    }
    ReadVersioned(stream, value.m_eMinEraEnhancedTourism, version, 2,
                  static_cast<GameCore::EraTypes>(-1));
    ReadVersioned(stream, value.m_iEnhancedTourismModifier, version, 2, 0);
    ReadVersioned(stream, value.m_iImprovementTourismModifier, version, 15, 0);
    ReadVersioned(stream, value.m_iNationalParkTourismModifier, version, 15, 0);
    ReadVersioned(stream, value.m_iTourismFromGreenEnergyModifier, version, 17, 0);
    ReadVersioned(stream, value.m_aTourismModifiers, version, 3, value.m_aTourismModifiers);
    ReadVersioned(stream, value.m_aGreatWorkYieldModifiers, version, 5,
                  value.m_aGreatWorkYieldModifiers);
    ReadVersioned(stream, value.m_iExpendedGreatPersonTiles, version, 6, 0);
    ReadVersioned(stream, value.m_iPlotsAcquiredFromCulture, version, 9, 0);
    ReadVersioned(stream, value.m_iNextBuyablePlot, version, 10, -1);
    ReadVersioned(stream, value.m_iTourismPerFeature, version, 13, 0);
    ReadVersioned(stream, value.m_iLoyaltyFromGreatWorksCitizenModifier, version, 14, 0);
    ReadVersioned(stream, value.m_bNoCultureBorderExpansion, version, 16, 0);
    return stream;
}

// Linux XP2 RVA 0x287f9e0
OStream& operator<<(OStream& stream, const GameCore::City::Culture& value) {
    stream << CurrentVersion;
    stream << value.m_xCulture;
    stream << value.m_iPlotsAcquired;
    stream << value.m_iBorderExpansionModifier;
    stream << value.m_eMinEraEnhancedTourism;
    stream << value.m_iEnhancedTourismModifier;
    stream << value.m_iImprovementTourismModifier;
    stream << value.m_iNationalParkTourismModifier;
    stream << value.m_iTourismFromGreenEnergyModifier;
    stream << value.m_aTourismModifiers;
    stream << value.m_aGreatWorkYieldModifiers;
    stream << value.m_iExpendedGreatPersonTiles;
    stream << value.m_iPlotsAcquiredFromCulture;
    stream << value.m_iNextBuyablePlot;
    stream << value.m_iTourismPerFeature;
    stream << value.m_iLoyaltyFromGreatWorksCitizenModifier;
    stream << value.m_bNoCultureBorderExpansion;
    return stream;
}

// Linux XP2 RVA 0x287f840
IStream& operator>>(IStream& stream, GameCore::City::TourismModifier& value) {
    int version;
    stream >> version;
    stream >> value.m_eImprovement;
    stream >> value.m_eGreatWorkObject;
    stream >> value.m_bAffectsWonder;
    ReadVersioned(stream, value.m_bAffectsReligiousTourism, version, 11, false);
    stream >> value.m_iScalingFactor;
    ReadVersioned(stream, value.m_iTourismModifierID, version, 12, 0);
    return stream;
}

} // namespace Serialization

namespace GameCore { extern YieldTypes YIELD_CULTURE; extern int NUM_YIELD_TYPES; }

namespace GameCore::City {

// Linux XP2 RVA 0x287fe70
void Culture::Initialize(GameCore::City::Instance * pCity) {
    m_pCity = pCity;
}

} // namespace GameCore::City

// Linux XP2 RVA 0x2882d70
__declspec(noinline)
int GameCore::City::Culture::GetNationalParkTourismModifier() const {
    // XP2 emits repeated getter calls from its callers.
    ;
    return m_iNationalParkTourismModifier;
}

// Linux XP2 RVA 0x2883150
__declspec(noinline)
int GameCore::City::Culture::GetExpendedGreatPersonTiles() const {
    // XP2 emits repeated getter calls from its callers.
    ;
    return m_iExpendedGreatPersonTiles;
}

namespace GameCore::City {

// Linux XP2 RVA 0x287fd90
Culture::Culture() {
    m_xCulture = 0;
    m_iPlotsAcquired = 0;
    m_iPlotsAcquiredFromCulture = 0;
    m_iBorderExpansionModifier = 0;
    m_eMinEraEnhancedTourism = EraTypes(-1);
    m_iEnhancedTourismModifier = 0;
    m_iImprovementTourismModifier = 0;
    m_iNationalParkTourismModifier = 0;
    m_iTourismFromGreenEnergyModifier = 0;
    m_aTourismModifiers.clear();
    m_aGreatWorkYieldModifiers.clear();
    m_iExpendedGreatPersonTiles = 0;
    m_iNextBuyablePlot = -1;
    m_iTourismPerFeature = 0;
    m_bNoCultureBorderExpansion = false;
    m_iLoyaltyFromGreatWorksCitizenModifier = 0;
}

// Linux XP2 RVA 0x2881610
void Culture::ChangeTourism(ImprovementTypes improvement, GreatWorkObjectTypes object,
                            bool wonders, bool religious, int scalingFactor, int modifierID) {
    if (scalingFactor > 0) {
        const TourismModifier modifier{improvement, object, wonders, religious, scalingFactor, modifierID};
        m_aTourismModifiers.push_back(modifier);
    } else if (scalingFactor < 0) {
        auto previous = m_aTourismModifiers;
        m_aTourismModifiers.clear();
        for (const auto& entry : previous) {
            if (entry.m_eImprovement != improvement || entry.m_eGreatWorkObject != object ||
                entry.m_bAffectsWonder != wonders || entry.m_bAffectsReligiousTourism != religious ||
                entry.m_iTourismModifierID != modifierID)
                m_aTourismModifiers.push_back(entry);
        }
    }
}

// Linux XP2 RVA 0x28817d0
int Culture::GetWonderTourismModifier() const {
    int total = 100;
    for (const auto& entry : m_aTourismModifiers)
        if (entry.m_bAffectsWonder) total += entry.m_iScalingFactor - 100;
    return total;
}

// Linux XP2 RVA 0x287ff20
void Culture::DoFoundCity() {
    int iNumPlots;
    if (GetNumStartingPlots() < 0) iNumPlots = 0;
    else iNumPlots = GetNumStartingPlots();
    AcquirePlots(iNumPlots, true);

    const auto& playerInfluence = Player::Manager::GetInstance().GetPlayer(m_pCity->GetOwner()).GetInfluence();
    const auto& aliveMajorIDs = Player::Manager::GetInstance().GetAliveMajorIDs();
    for (const PlayerTypes aliveMajor : aliveMajorIDs) {
        if (playerInfluence.GetTokensReceived(aliveMajor) > 0)
            OnPlayerGaveInfluenceToken(aliveMajor, playerInfluence.GetTokensReceived(aliveMajor));
    }
}
// Linux XP2 RVA 0x287fff0
int Culture::GetNumStartingPlots() const {
    int iNumPlots = 0;
    if (m_pCity != nullptr && GetCity().GetOwner() != PlayerTypes(-1)) {
        const Player::Instance& kPlayer = GetPlayer();
        const auto eCivLevel = kPlayer.GetLevel();
        const auto* pCivLevelInfo = Definitions::GetCivilizationLevelDefinitions().Find(
            static_cast<std::uint32_t>(eCivLevel));
        const int iBaseTiles = pCivLevelInfo != nullptr ? pCivLevelInfo->GetStartingTilesForCity() : 0;
        const int iExtraTiles = kPlayer.GetNumberOfModifiedCityTiles();
        iNumPlots = iExtraTiles + iBaseTiles;
        if (kPlayer.IsMajor()) {
            const auto* pconfig = Context::Globals::GetConfiguration();
            const int iExtraTilesForPlayer = Player::Initializer::GetNumTiles(*pconfig);
            iNumPlots += iExtraTilesForPlayer;
        }
    }
    return iNumPlots;
}
// Linux XP2 RVA 0x28800d0
void Culture::AcquirePlots(int iNumPlots, bool bAdjacentRingFirst) {
    auto* pkMap = Context::Globals::EditMap();
    int iPlotsLeftToAcquire = iNumPlots;
    const PlayerTypes eCityOwner = m_pCity->GetOwner();
    if (bAdjacentRingFirst) {
        auto acquireInnerRing = [&iPlotsLeftToAcquire, eCityOwner, this](const Map::Plot::Instance* pkPlot) {
            if (pkPlot->GetOwner() == PlayerTypes(-1) ||
                (pkPlot->GetOwner() == eCityOwner &&
                 pkPlot->GetCityAttributes().GetDistrictType() == DistrictTypes(-1))) {
                AnnexPlot(pkPlot->GetLocation());
                --iPlotsLeftToAcquire;
            }
        };
        const auto* pkCenter = GetCity().GetPlot();
        pkMap->IterateRing(pkCenter, 1, acquireInnerRing);
    }
    for (int iI = 0; iI < iPlotsLeftToAcquire; ++iI) {
        const auto* pkPlot = GetNextBuyablePlot();
        if (pkPlot != nullptr) AnnexPlot(pkPlot->GetLocation());
    }
}
// Linux XP2 RVA 0x28801d0
void Culture::OnPlayerGaveInfluenceToken(PlayerTypes, int iTokensReceived) {
    if (iTokensReceived <= 0) return;
    if (m_pCity != nullptr) {
        Player::Instance& kPlayer = Context::Globals::GetPlayer(m_pCity->GetOwner());
        const auto* pCivLevelInfo = Definitions::GetCivilizationLevelDefinitions().Find(
            static_cast<std::uint32_t>(kPlayer.GetLevel()));
        if (pCivLevelInfo != nullptr && pCivLevelInfo->IsCanAnnexTilesWithReceivedInfluence()) {
            int iHighestInfluenceTokens = kPlayer.GetInfluence().GetMostTokensReceived();
            int iPlotsAcquiredSoFar = m_iPlotsAcquired - GetNumStartingPlots();
            // Keep the XP2 intermediate subtraction from being reassociated.
            ;
            iHighestInfluenceTokens -= iPlotsAcquiredSoFar;
            if (iHighestInfluenceTokens > 0) AcquirePlots(iHighestInfluenceTokens, false);
        }
    }
}
// Linux XP2 RVA 0x2880290
void Culture::DoBorderExpansion() {
    if (!Context::Globals::GetContext()->GetCapabilities()->HasCapability(0xc7331068u) ||
        GetNoCultureBorderExpansion()) return;
    if (m_pCity != nullptr) {
        const auto eCivLevel = GetPlayer().GetLevel();
        const auto* pCivLevelInfo = Definitions::GetCivilizationLevelDefinitions().Find(
            static_cast<std::uint32_t>(eCivLevel));
        if (pCivLevelInfo != nullptr) {
            if (pCivLevelInfo->IsCanAnnexTilesWithCulture()) {
                FixedPoint xDiff = GetCultureYield();
                const int iModifier = GetBorderExpansionModifier();
                if (iModifier != 0) {
                    xDiff = (xDiff * FixedPoint(100 + iModifier)) / FixedPoint(100);
                }
                m_xCulture += xDiff;
                if (m_xCulture >= FixedPoint(GetCultureCostNextPlot())) {
                    m_xCulture -= FixedPoint(GetCultureCostNextPlot());
                    const Map::Plot::Instance* nextPlot = nullptr;
                    if (m_iNextBuyablePlot != -1) {
                        nextPlot = Context::Globals::GetMap()->GetPlot(m_iNextBuyablePlot);
                        if (nextPlot != nullptr && nextPlot->GetOwner() != PlayerTypes(-1)) nextPlot = nullptr;
                    }
                    if (nextPlot == nullptr) nextPlot = GetNextBuyablePlot();
                    if (nextPlot != nullptr) {
                        AnnexPlot(nextPlot->GetLocation());
                        ++m_iPlotsAcquiredFromCulture;
                    }
                }
            }
            m_iNextBuyablePlot = -1;
            if (const auto* nextPlot = GetNextBuyablePlot()) m_iNextBuyablePlot = nextPlot->GetIndex();
        }
    }
}
// Linux XP2 RVA 0x2880490
FixedPoint Culture::GetCultureYield() const {
    return GetCity().GetYield(GameCore::YIELD_CULTURE);
}
// Linux XP2 RVA 0x28804c0
int Culture::GetCultureCostNextPlot() const {
    int iCost = Context::Globals::GetParameters()->CULTURE_COST_FIRST_PLOT();
    const float fExponent = Context::Globals::GetParameters()->CULTURE_COST_LATER_PLOT_EXPONENT();
    const int iAdditionalCost = static_cast<int>(std::pow(
        static_cast<double>(m_iPlotsAcquiredFromCulture *
            Context::Globals::GetParameters()->CULTURE_COST_LATER_PLOT_MULTIPLIER()),
        static_cast<double>(fExponent)));
    iCost += iAdditionalCost;
    return Rules::Economic::Get().AdjustForGameSpeed(iCost);
}

// Linux XP2 RVA 0x2880950
int Culture::GetTurnsLeft() const {
    Game::Instance* pGame = Context::Globals::GetGame();
    const int iCost = GetCultureCostNextPlot();
    const FixedPoint xCulturePerTurn = GetCultureYield();
    return Utilities::ComputeTurnsLeft(iCost, m_xCulture, xCulturePerTurn);
}

// Linux XP2 RVA 0x28809c0
int Culture::GetTourism() const {
    return GetReligiousTourism() + GetNonreligiousTourism();
}

// Linux XP2 RVA 0x28809e0
int Culture::GetReligiousTourism() const {
    int iReturnValue = 0;
    const Player::Religion& kReligion = GetPlayer().GetReligion();
    if (kReligion.GetHolyCity() != nullptr && kReligion.GetHolyCity()->GetID() == GetCity().GetID()) {
        const int iTourism = Context::Globals::GetParameters()->TOURISM_FROM_HOLY_CITY();
        const int iModifier = GetReligiousTourismModifier();
        iReturnValue = iTourism * iModifier / 100;
    }
    iReturnValue += GetCity().GetBuildings().GetTourismFromGreatWorks(true);
    return iReturnValue * (100 + GetPlayer().GetCulture().GetTourismModifier()) / 100;
}

// Linux XP2 RVA 0x2880ac0
int Culture::GetNonreligiousTourism() const {
    int iReturnValue = GetCity().GetBuildings().GetTourismFromGreatWorks(false);
    iReturnValue += GetCity().GetBuildings().GetTourismFromWonders();
    iReturnValue += GetTourismFromImprovements();
    iReturnValue += GetTourismFromFeatures();
    iReturnValue += GetTourismFromDistricts();
    iReturnValue += GetTourismFromGreenEnergy();
    const int iNationalParkValue = Game::NationalParks::Get().GetParkTourismForCity(&GetCity());
    if (GetNationalParkTourismModifier() > 0) {
        iReturnValue += iNationalParkValue * (100 + GetNationalParkTourismModifier()) / 100;
    } else {
        iReturnValue += iNationalParkValue;
    }
    return iReturnValue * (100 + GetPlayer().GetCulture().GetTourismModifier()) / 100;
}
// Linux XP2 RVA 0x2880bd0
int Culture::GetReligiousTourismModifier() const {
    int iCurrentScalingFactor = 100;
    for (const TourismModifier& kModifier : m_aTourismModifiers) {
        if (kModifier.m_bAffectsReligiousTourism)
            iCurrentScalingFactor += kModifier.m_iScalingFactor - 100;
    }
    return iCurrentScalingFactor;
}

// Linux XP2 RVA 0x2880c30
int Culture::GetTourismFromImprovements() const {
    int iReturnValue = 0;
    const auto& kImprovementInfo = Definitions::GetImprovementDefinitions();
    const auto& kTourismInfo = Definitions::GetImprovement_TourismDefinitions();
    const auto& city = GetCity();
    const Player::Instance& kPlayer = Context::Globals::GetPlayer(city.GetOwner());
    const int iNumPlotsAroundCity = CityHexspace::GetNumPlots();
    for (int iI = 0; iI < iNumPlotsAroundCity; ++iI) {
        const Map::Plot::Instance* pPlot = CityHexspace::GetPlotFromCityIndex(&city, iI);
        if (pPlot == nullptr) continue;
        const auto kOwningCityID = pPlot->GetCityAttributes().GetOwningCity();
        if (kOwningCityID.GetOwner() != m_pCity->GetOwner()) continue;
        const auto kWorkingCityID = pPlot->GetCityAttributes().GetOwningCity();
        if (kWorkingCityID.GetID() != city.GetID()) continue;
        const ImprovementTypes eImprovement = pPlot->GetImprovementType();
        if (eImprovement == ImprovementTypes(-1)) continue;
        const auto* pImprovement = kImprovementInfo.At(static_cast<std::uint32_t>(eImprovement));
        const auto* pTourismInfo = kTourismInfo.Find(pImprovement->GetTypeHash());
        if (pTourismInfo == nullptr) continue;
        if (pTourismInfo->GetPrereqCivicReference() != nullptr &&
            !kPlayer.GetCulture().HasCivic(static_cast<CivicTypes>(
                pTourismInfo->GetPrereqCivicReference()->GetCollectionIndex())))
            continue;
        if (pTourismInfo->GetPrereqTechReference() != nullptr &&
            !kPlayer.GetTechs().HasTech(static_cast<TechTypes>(
                pTourismInfo->GetPrereqTechReference()->GetCollectionIndex())))
            continue;
        const auto eTourismType = static_cast<TourismSourceTypes>(
            Definition::Utility::NameToTourismSourceType(pTourismInfo->GetTourismSourceHash()));
        iReturnValue += GetTourismFromImprovementOnPlot(eTourismType, pPlot,
                                                       GetImprovementTourismModifier(eImprovement));
    }
    return iReturnValue;
}
// Linux XP2 RVA 0x2880e50
int Culture::GetTourismFromFeatures() const {
    int iReturnValue = 0;
    const auto& city = GetCity();
    const Player::Instance& kPlayer = Context::Globals::GetPlayer(city.GetOwner());
    const int iNumPlotsAroundCity = CityHexspace::GetNumPlots();
    for (int iI = 0; iI < iNumPlotsAroundCity; ++iI) {
        const Map::Plot::Instance* pPlot = CityHexspace::GetPlotFromCityIndex(&city, iI);
        if (pPlot == nullptr) continue;
        const auto kOwningCityID = pPlot->GetCityAttributes().GetOwningCity();
        if (kOwningCityID.GetOwner() != m_pCity->GetOwner()) continue;
        const auto kWorkingCityID = pPlot->GetCityAttributes().GetOwningCity();
        if (kWorkingCityID.GetID() != city.GetID()) continue;
        if (pPlot->GetFeatureType() == FeatureTypes(-1)) continue;
        iReturnValue += GetTourismFromFeatureOnPlot(pPlot);
    }
    return iReturnValue;
}
// Linux XP2 RVA 0x2880f80
int Culture::GetTourismFromDistricts() const {
    int iReturnValue = 0;
    const auto& districts = GetCity().GetDistricts();
    for (const unsigned int districtID : districts) {
        District::Instance* pkDistrict = GetCity().GetDistricts().Find(districtID);
        if (pkDistrict != nullptr) {
            iReturnValue += pkDistrict->GetTourismChange();
            if (0 < GameCore::NUM_YIELD_TYPES) {
                for (int iYieldLoop = 0; iYieldLoop < GameCore::NUM_YIELD_TYPES; ++iYieldLoop)
                    iReturnValue += pkDistrict->CalculateTourismAdjacencyYieldModifier(static_cast<YieldTypes>(iYieldLoop));
            }
        }
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x28810d0
void Culture::RecordTourism() {
    RecordTourismFromDistricts();
    RecordTourismFromImprovements();
    RecordTourismFromFeatures();
    m_pCity->EditBuildings().RecordTourismFromGreatWorks();
    m_pCity->EditBuildings().RecordTourismFromWonders();
}
// Linux XP2 RVA 0x2881120
void Culture::RecordTourismFromDistricts() {
    Player::Culture& kPlayerCulture = EditPlayer().EditCulture();
    const auto& districts = GetCity().GetDistricts();
    for (const unsigned int districtID : districts) {
        District::Instance* pkDistrict = GetCity().GetDistricts().Find(districtID);
        if (pkDistrict == nullptr) continue;
        if (pkDistrict->GetTourismChange() > 0)
            kPlayerCulture.AddTourismAtPlot(pkDistrict->GetPlot()->GetIndex(), pkDistrict->GetTourismChange());
        const auto* pDistrictDef = Definitions::GetDistrictDefinitions().At(
            static_cast<std::uint32_t>(pkDistrict->GetType()));
        if (pDistrictDef->IsAllowsHolyCity()) {
            const auto& kReligion = GetPlayer().GetReligion();
            if (kReligion.GetHolyCity() != nullptr && kReligion.GetHolyCity()->GetID() == GetCity().GetID()) {
                const int iTourism = Context::Globals::GetParameters()->TOURISM_FROM_HOLY_CITY() *
                                     GetReligiousTourismModifier() / 100;
                kPlayerCulture.AddTourismAtPlot(pkDistrict->GetPlot()->GetIndex(), iTourism);
            }
        }
    }
}
// Linux XP2 RVA 0x28812b0
void Culture::RecordTourismFromImprovements() {
    Player::Culture& kPlayerCulture = EditPlayer().EditCulture();
    const auto& kImprovementInfo = Definitions::GetImprovementDefinitions();
    const auto& kTourismInfo = Definitions::GetImprovement_TourismDefinitions();
    const auto& city = GetCity();
    const auto& kPlayer = GetPlayer();
    const int iNumPlotsAroundCity = CityHexspace::GetNumPlots();
    for (int iI = 0; iI < iNumPlotsAroundCity; ++iI) {
        const Map::Plot::Instance* pPlot = CityHexspace::GetPlotFromCityIndex(&city, iI);
        if (pPlot == nullptr) continue;
        if (pPlot->GetCityAttributes().GetOwningCity().GetOwner() != m_pCity->GetOwner() ||
            pPlot->GetCityAttributes().GetOwningCity().GetID() != city.GetID()) continue;
        const auto eImprovement = pPlot->GetImprovementType();
        if (eImprovement == ImprovementTypes(-1)) continue;
        const auto kRef = kTourismInfo.Find(
            kImprovementInfo.At(static_cast<std::uint32_t>(eImprovement))->GetTypeHash());
        if (kRef == nullptr) continue;
        if (kRef->GetPrereqCivicReference() != nullptr &&
            !kPlayer.GetCulture().HasCivic(static_cast<CivicTypes>(
                kRef->GetPrereqCivicReference()->GetCollectionIndex()))) continue;
        if (kRef->GetPrereqTechReference() != nullptr &&
            !kPlayer.GetTechs().HasTech(static_cast<TechTypes>(
                kRef->GetPrereqTechReference()->GetCollectionIndex()))) continue;
        const auto eTourismType = static_cast<GameCore::TourismSourceTypes>(
            Definition::Utility::NameToTourismSourceType(kRef->GetTourismSourceHash()));
        kPlayerCulture.AddTourismAtPlot(pPlot->GetIndex(),
            GetTourismFromImprovementOnPlot(eTourismType, pPlot, GetImprovementTourismModifier(eImprovement)));
    }
}

// Linux XP2 RVA 0x28814d0
void Culture::RecordTourismFromFeatures() {
    Player::Culture& kPlayerCulture = EditPlayer().EditCulture();
    const auto& city = GetCity();
    if (city.GetCulture().GetTourismPerFeature() <= 0) return;
    for (int iI = 0; iI < CityHexspace::GetNumPlots(); ++iI) {
        const Map::Plot::Instance* pPlot = CityHexspace::GetPlotFromCityIndex(&city, iI);
        if (pPlot == nullptr) continue;
        if (pPlot->GetCityAttributes().GetOwningCity().GetOwner() != m_pCity->GetOwner() ||
            pPlot->GetCityAttributes().GetOwningCity().GetID() != city.GetID()) continue;
        if (FeatureTypes(-1) == pPlot->GetFeatureType()) continue;
        const int iPlotIndex = pPlot->GetIndex();
        const int iTourism = GetTourismFromFeatureOnPlot(pPlot);
        kPlayerCulture.AddTourismAtPlot(iPlotIndex, iTourism);
    }
}
// Linux XP2 RVA 0x2881730
int Culture::GetImprovementTourismModifier(ImprovementTypes eImprovement) const {
    int iCurrentScalingFactor = 100;
    for (const TourismModifier& kModifier : m_aTourismModifiers) {
        if (kModifier.m_eImprovement == eImprovement)
            iCurrentScalingFactor += kModifier.m_iScalingFactor - 100;
    }
    return iCurrentScalingFactor;
}

// Linux XP2 RVA 0x2881780
int Culture::GetGreatWorkTourismModifier(GreatWorkObjectTypes eObject) const {
    int iCurrentScalingFactor = 100;
    for (const TourismModifier& kModifier : m_aTourismModifiers) {
        if (kModifier.m_eGreatWorkObject == eObject)
            iCurrentScalingFactor += kModifier.m_iScalingFactor - 100;
    }
    return iCurrentScalingFactor;
}

// Linux XP2 RVA 0x2881830
void Culture::ChangeGreatWorkYieldModifier(GreatWorkObjectTypes eObjectType, YieldTypes eYield,
                                           int iYieldChange, int iScalingFactor) {
    if (iYieldChange > 0 || iScalingFactor > 0) {
        GreatWorkYieldModifier modifier{eObjectType, eYield, iYieldChange, iScalingFactor};
        m_aGreatWorkYieldModifiers.push_back(modifier);
    } else if (iYieldChange < 0 || iScalingFactor < 0) {
        GreatWorkYieldModifierList aTemp = m_aGreatWorkYieldModifiers;
        m_aGreatWorkYieldModifiers.clear();
        for (GreatWorkYieldModifier& kModifier : aTemp) {
            if (kModifier.m_eGreatWorkObject != eObjectType || kModifier.m_eYield != eYield ||
                kModifier.m_iScalingFactor != -iScalingFactor || kModifier.m_iYieldChange != -iYieldChange)
                m_aGreatWorkYieldModifiers.push_back(kModifier);
        }
    }
}

// Linux XP2 RVA 0x2881940
int Culture::GetGreatWorkYieldModifier(GreatWorkObjectTypes eObject, YieldTypes eYield) const {
    int iCurrentScalingFactor = 100;
    for (const GreatWorkYieldModifier& kModifier : m_aGreatWorkYieldModifiers) {
        if (kModifier.m_eGreatWorkObject == eObject && kModifier.m_eYield == eYield && kModifier.m_iScalingFactor > 0)
            iCurrentScalingFactor = iCurrentScalingFactor * kModifier.m_iScalingFactor / 100;
    }
    return iCurrentScalingFactor;
}

// Linux XP2 RVA 0x28819c0
int Culture::GetGreatWorkYieldChange(GreatWorkObjectTypes eObject, YieldTypes eYield) const {
    for (const GreatWorkYieldModifier& kModifier : m_aGreatWorkYieldModifiers) {
        if (kModifier.m_eGreatWorkObject == eObject && kModifier.m_eYield == eYield && kModifier.m_iYieldChange > 0)
            return kModifier.m_iYieldChange;
    }
    return 0;
}

// Linux XP2 RVA 0x28824a0
int Culture::GetTourismFromImprovementOnPlot(TourismSourceTypes eTourism, const Map::Plot::Instance* pPlot,
                                             int tourismBoost) {
    int iReturnValue = 0;
    if (eTourism == TourismSourceTypes(6)) {
        iReturnValue = pPlot->GetAppeal();
    } else {
        const PlayerTypes ePlayer = pPlot->GetOwner();
        const int iTourism = pPlot->GetYield(static_cast<YieldTypes>(eTourism), ePlayer, false) -
                             pPlot->GetYield(static_cast<YieldTypes>(eTourism), ePlayer, true);
        iReturnValue = iTourism;
    }
    if (tourismBoost != 100) iReturnValue = iReturnValue * tourismBoost / 100;
    const auto kID = pPlot->GetCityAttributes().GetOwningCity();
    const City::Instance* city = CManager::GetCity(kID);
    if (city != nullptr) {
    auto&& r_ = city->GetCulture();
        const int iModifier = r_.GetImprovementTourismModifier();
        if (iModifier > 0)
            iReturnValue = iReturnValue * (100 + r_.GetImprovementTourismModifier()) / 100;
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x28823a0
void Culture::OnGreatPersonExpended(Unit::Instance* pkUnit, GreatPersonIndividualTypes) {
    const auto* pPlot = pkUnit->GetPlot();
    const auto kID = pPlot->GetCityAttributes().GetOwningCity();
    if (kID.GetID() != m_pCity->GetID()) return;
    if (kID.GetOwner() != pkUnit->GetOwner()) return;
    if (GetExpendedGreatPersonTiles() > 0) AcquirePlots(GetExpendedGreatPersonTiles(), false);
}

// Linux XP2 RVA 0x2880530
const Map::Plot::Instance* Culture::GetNextBuyablePlot() const {
    Game::Instance* pGame = Context::Globals::GetGame();
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> aiPlotList;
    GetBuyablePlotList(aiPlotList);
    int iListLength = aiPlotList.size();
    const Map::Plot::Instance* pPickedPlot = nullptr;
    if (iListLength > 0) {
        const int iPickedIndex = pGame->GetRandNum(static_cast<unsigned short>(iListLength), "GetNextBuyablePlot picker");
        pPickedPlot = Context::Globals::GetMap()->GetPlot(aiPlotList[iPickedIndex]);
    }
    return pPickedPlot;
}

// Linux XP2 RVA 0x2881a50
bool Culture::CanSwapPlotFromCity(PlotCoord kLocation) const {
    const auto* pkMap = Context::Globals::GetMap();
    if (pkMap != nullptr) {
        const auto* pkPlot = pkMap->GetPlot(kLocation);
        if (pkPlot == nullptr) return false;
        const Player::CityID kFromCityID = pkPlot->GetCityAttributes().GetOwningCity();
        const City::Instance* pkFromCity = CManager::GetCity(kFromCityID);
        if (pkFromCity == nullptr) return false;
        if (pkFromCity->GetComponentID() == GetCity().GetComponentID()) return false;
        if (pkFromCity->GetOwner() != GetCity().GetOwner()) return false;
        if (pkFromCity->GetJustConqueredFrom() != PlayerTypes(-1) || pkFromCity->IsOccupied(true)) return false;
        if (CManager::GetDistrictAt(kLocation) != nullptr) return false;

        const auto eImprovement = pkPlot->GetImprovementType();
        if (eImprovement != ImprovementTypes(-1) && Definitions::GetImprovementDefinitions().At(static_cast<std::uint32_t>(eImprovement))->IsOnePerCity())
            return false;
        const int iRange = pkMap->GetPlotDistance(kLocation, GetCity().GetLocation());
        if (iRange > 3) return false;

        const Player::CityID kThisCityID = GetCity().GetComponentID();
        bool bFoundAdjacentOwned = false;
        bool bFoundAdjacentOtherCityCenter = false;
        pkMap->IterateRing(pkPlot, 1,
            [kThisCityID, &bFoundAdjacentOwned, &bFoundAdjacentOtherCityCenter](
                    const Map::Plot::Instance* pAdjacentPlot) {
                if (pAdjacentPlot == nullptr) return;
                const auto kAdjacentCityID = pAdjacentPlot->GetCityAttributes().GetOwningCity();
                if (kAdjacentCityID == kThisCityID) bFoundAdjacentOwned = true;
                else if (pAdjacentPlot->GetCityAttributes().GetOwningCity() != kThisCityID &&
                         pAdjacentPlot->IsCity())
                    bFoundAdjacentOtherCityCenter = true;
            });
        if (!bFoundAdjacentOwned) return false;
        if (bFoundAdjacentOtherCityCenter) return false;

        if (GameCore::Game::Economic::Manager::Get().IsAllowedToUse(GetCity().GetOwner())) {
            const auto eFinalImprovement = pkPlot->GetImprovementType();
            if (eFinalImprovement != GameCore::ImprovementTypes(-1)) {
                const auto* finalImprovement = GameCore::Definitions::GetImprovementDefinitions().At(
                    static_cast<std::uint32_t>(eFinalImprovement));
                if (finalImprovement) {
                    const auto& modes = GameCore::Definitions::GetImprovement_MODEDefinitions();
                    const auto mode = modes.Find(finalImprovement->GetTypeHash());
                    if (mode && (mode->IsIndustry() || mode->IsCorporation())) return false;
                }
            }
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2881d60
void Culture::SwapPlotFromCity(PlotCoord kLocation) {
    if (CanSwapPlotFromCity(kLocation)) AnnexPlot(kLocation);
}

// Linux XP2 RVA 0x28805e0
void Culture::AnnexPlot(PlotCoord kLocation) {
    auto* pkMap = Context::Globals::EditMap();
    auto* pkAnnexPlot = pkMap->EditPlot(kLocation);
    if (!pkAnnexPlot) return;
    const Player::CityID kOldCityID = pkAnnexPlot->GetCityAttributes().GetOwningCity();
    pkMap->GetCityPlots().SetPurchasedByCity(kLocation, GetCity().GetOwner(), GetCity().GetID());
    pkMap->GetCityPlots().SetWorkingCity(kLocation, GetCity().GetOwner(), GetCity().GetID());

    const ImprovementTypes eImprovement = pkAnnexPlot->GetImprovementType();
    const PlayerTypes ePlayer = GetCity().GetOwner();
    if (eImprovement != ImprovementTypes(-1) && pkAnnexPlot->GetImprovementOwner() != ePlayer) {
        auto& kBuilder = pkMap->GetImprovementBuilder();
        kBuilder.SetImprovementType(pkAnnexPlot->GetX(), pkAnnexPlot->GetY(), ImprovementTypes(-1),
                                    PlayerTypes(-1), DirectionTypes(-1), false);
        const auto pImprovementDef = Definitions::GetImprovementDefinitions().Find(static_cast<std::uint32_t>(eImprovement));
        if (pImprovementDef != nullptr && pImprovementDef->IsCapturable())
            kBuilder.SetImprovementType(pkAnnexPlot->GetX(), pkAnnexPlot->GetY(), eImprovement,
                                        ePlayer, DirectionTypes(-1), false);
    }

    if (pkAnnexPlot->GetUnitCount() > 0) {
        Rules::Placement::ExpelOptions kExpelOptions;
        kExpelOptions.eMapLayer = Map::UnitLayers::PRIMARY_UNIT_LAYER_ID;
        // Linux XP2 RVA 0x2882a00
        kExpelOptions.ExpelFailedHandler = [](Unit::Instance* unit, PlotCoord location, Rules::Placement::ExpelOptions*) {
            if (unit && unit->GetDomain() == DomainTypes::DOMAIN_AIR) {
                auto message = Localization::Lookup("LOC_NOTIFICATION_AIRCRAFT_BASE_OVERRUN_MESSAGE");
                auto summary = Localization::Lookup("LOC_NOTIFICATION_AIRCRAFT_BASE_OVERRUN_SUMMARY");
                summary << unit->GetName();
                Reporting::Notification::Send(unit->GetOwner(), 0xf9daff70,
                                              location, message, summary);
                return Rules::Placement::ExpelOptions::KILL_ON_FAILURE;
            }
            return Rules::Placement::ExpelOptions::KEEP_ON_FAILURE;
        };
        Rules::Placement::Get().ExpelFromPlot(kLocation, &kExpelOptions);
    }
    Rules::Improvements::Get().UnitActivateImprovement(nullptr, pkAnnexPlot);
    m_iNextBuyablePlot = -1;
    ++m_iPlotsAcquired;
    EditCity().EditCitizens().ReallocateCitizens();

    Reporting::Event::Send(0xfb5f1edbu, GetCity().GetComponentID(), kLocation);
    auto* pGame = Context::Globals::GetGame();
    pGame->GetSignals().OnPlotAnnexed.Dispatch(
        ePlayer, &EditCity(), pkAnnexPlot, kOldCityID);
    if (!kOldCityID.IsValid()) return;
    City::Instance* pkOldCity = CManager::EditCity(kOldCityID);
    if (pkOldCity == nullptr) return;
    --pkOldCity->EditCulture().m_iPlotsAcquired;
    pkOldCity->EditCitizens().ReallocateCitizens();
    Reporting::Event::Send(0xfb5f1edbu, kOldCityID, kLocation);
}

// Linux XP2 RVA 0x2881e20
void Culture::GetBuyablePlotList(::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>& aiPlotList) const {
    const auto* pkMap = Context::Globals::GetMap();
    const auto* pThisPlot = pkMap->GetPlot(GetCity().GetLocation());
    const int iMaxRange = Context::Globals::GetParameters()->PLOT_INFLUENCE_MAX_ACQUIRE_DISTANCE();
    aiPlotList.reserve(16);
    const int iPLOT_INFLUENCE_DISTANCE_MULTIPLIER = Context::Globals::GetParameters()->PLOT_INFLUENCE_DISTANCE_MULTIPLIER();
    const int iPLOT_INFLUENCE_RING_COST = Context::Globals::GetParameters()->PLOT_INFLUENCE_RING_COST();
    const int iPLOT_INFLUENCE_WATER_COST = Context::Globals::GetParameters()->PLOT_INFLUENCE_WATER_COST();
    const int iPLOT_INFLUENCE_IMPROVEMENT_COST = Context::Globals::GetParameters()->PLOT_INFLUENCE_IMPROVEMENT_COST();
    const int iPLOT_INFLUENCE_RESOURCE_COST = Context::Globals::GetParameters()->PLOT_INFLUENCE_RESOURCE_COST();
    const int iPLOT_INFLUENCE_NW_COST = Context::Globals::GetParameters()->PLOT_INFLUENCE_NW_COST();
    const int iPLOT_INFLUENCE_YIELD_POINT_COST = Context::Globals::GetParameters()->PLOT_INFLUENCE_YIELD_POINT_COST();
    const auto& kBuilder = pkMap->GetImprovementBuilder();
    const ImprovementTypes eCamp = kBuilder.GetBarbarianCampImprovement();
    const PlayerTypes ePlayer = GetCity().GetOwner();
    const Map::Plot::Instance* pLoopPlot = nullptr;
    int iLowestCost = 0x7fffffff;

    for (int iDX = -iMaxRange; iDX <= iMaxRange; ++iDX) {
        for (int iDY = -iMaxRange; iDY <= iMaxRange; ++iDY) {
            pLoopPlot = pkMap->GetPlotFromDeltaWithRangeCheck(pThisPlot->GetLocation(), iDX, iDY, iMaxRange);
            if (pLoopPlot == nullptr || pLoopPlot->GetOwner() != PlayerTypes(-1)) continue;
            bool bFoundAdjacentOwnedByCity = false;
            for (int iDirectionLoop = 0; iDirectionLoop < 6; ++iDirectionLoop) {
                const auto* pAdjacentPlot = pkMap->GetAdjacentPlot(
                    pLoopPlot->GetLocation(), static_cast<DirectionTypes>(iDirectionLoop));
                if (pAdjacentPlot && pAdjacentPlot->GetOwner() == GetCity().GetOwner() &&
                    pkMap->GetCityPlots().GetPurchasedByCityID(pAdjacentPlot->GetLocation()).GetID() == GetCity().GetID()) {
                    bFoundAdjacentOwnedByCity = true;
                    break;
                }
            }
            if (!bFoundAdjacentOwnedByCity) continue;
            const int iDistanceFromCity = pkMap->GetPlotDistance(pLoopPlot->GetLocation(), pThisPlot->GetLocation());
            int iInfluenceCost = static_cast<int>(
                2LL * iDistanceFromCity * iPLOT_INFLUENCE_DISTANCE_MULTIPLIER);
            if (iInfluenceCost <= 0) continue;
            const ResourceTypes eResource = GetPlayer().GetResources().GetVisibleResource(pLoopPlot->GetResourceType());
            if (eResource != ResourceTypes(-1)) {
                iInfluenceCost += iDistanceFromCity > 3 ? 0 : iPLOT_INFLUENCE_RESOURCE_COST;
            } else {
                if (pLoopPlot->IsWater()) iInfluenceCost += iPLOT_INFLUENCE_WATER_COST;
                if (pkMap->GetPlotDistance(pLoopPlot->GetLocation(), pThisPlot->GetLocation()) > 3) iInfluenceCost += iPLOT_INFLUENCE_RING_COST;
            }
            const ImprovementTypes thisImprovement = pLoopPlot->GetImprovementType();
            if (thisImprovement != ImprovementTypes(-1)) {
                if (thisImprovement == eCamp) iInfluenceCost += iPLOT_INFLUENCE_RING_COST;
                else iInfluenceCost += iPLOT_INFLUENCE_IMPROVEMENT_COST;
            }
            if (pLoopPlot->IsNaturalWonder()) iInfluenceCost += iPLOT_INFLUENCE_NW_COST;
            for (int iYieldLoop = 0; iYieldLoop < GameCore::NUM_YIELD_TYPES; ++iYieldLoop)
                iInfluenceCost += pLoopPlot->GetYield(static_cast<YieldTypes>(iYieldLoop), ePlayer, false) *
                                  iPLOT_INFLUENCE_YIELD_POINT_COST;

            bool bUnownedNaturalWonderAdjacentCount = false;
            for (int iDirectionLoop = 0; iDirectionLoop < 6; ++iDirectionLoop) {
                const auto* pAdjacentPlot = pkMap->GetAdjacentPlot(pLoopPlot->GetLocation(), static_cast<DirectionTypes>(iDirectionLoop));
                if (pAdjacentPlot == nullptr || pAdjacentPlot->GetOwner() != PlayerTypes(-1)) continue;
                const int iPlotDistance = pkMap->GetPlotDistance(pAdjacentPlot->GetLocation(), pThisPlot->GetLocation());
                const ResourceTypes eAdjacentResource = GetPlayer().GetResources().GetVisibleResource(pAdjacentPlot->GetResourceType());
                if (eAdjacentResource != ResourceTypes(-1)) iInfluenceCost -= 1;
                if (pAdjacentPlot->IsNaturalWonder()) {
                    iInfluenceCost -= 1;
                    if (iPlotDistance < 4) bUnownedNaturalWonderAdjacentCount = true;
                }
            }
            if (bUnownedNaturalWonderAdjacentCount) iInfluenceCost -= 1;
            if (iInfluenceCost < iLowestCost) {
                aiPlotList.clear();
                iLowestCost = iInfluenceCost;
            }
            if (iInfluenceCost == iLowestCost) {
                aiPlotList.push_back(pkMap->GetPlotIndex(pLoopPlot->GetLocation()));
            }
        }
    }
}

} // namespace GameCore::City

// Linux XP2 RVA 0x28825d0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::Culture & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::City {
Culture::~Culture() = default;
}

namespace GameCore::City {

// Linux XP2 RVA 0x287fea0
const GameCore::Player::Instance & Culture::GetPlayer() const {
    return Player::Manager::Get().GetPlayer(GetCity().GetOwner());
}

// Linux XP2 RVA 0x287fee0
GameCore::Player::Instance & Culture::EditPlayer() {
    return Player::Manager::Edit().EditPlayer(GetCity().GetOwner());
}

// Linux XP2 RVA 0x2881060
int Culture::GetTourismFromGreenEnergy() const {
    int iReturn = 0;
    if (GetTourismFromGreenEnergyModifier() > 0) {
        const int iPower = GetCity().GetPower().GetFreePower().AsInt();
        if (iPower > 0) iReturn = GetTourismFromGreenEnergyModifier() * iPower / 100;
    }
    return iReturn;
}

// Linux XP2 RVA 0x2882430
AutoVariableString Culture::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("m_xCulture=%i, m_iPlotsAcquired=%i, m_iPlotsAcquiredFromCulture=%i, m_iBorderExpansionModifier=%i, m_iNextPlot=%i",
        m_xCulture.AsInt(), m_iPlotsAcquired, m_iPlotsAcquiredFromCulture,
        m_iBorderExpansionModifier, m_iNextBuyablePlot);
    return text;
}

// Linux XP2 RVA 0x28825a0
int Culture::GetTourismFromFeatureOnPlot(const Map::Plot::Instance* pPlot) const {
    int iReturnValue = 0;
    int iTourismPerFeature = GetTourismPerFeature();
    if (iTourismPerFeature > 0 && pPlot->GetFeatureType() != FeatureTypes(-1)) iReturnValue = iTourismPerFeature;
    return iReturnValue;
}

} // namespace GameCore::City
