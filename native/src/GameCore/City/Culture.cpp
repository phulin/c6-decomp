#include "GameCore/City/Culture.hpp"
#include "GameCore/ParentPtr.inl"

namespace GameCore::City {

// Linux XP2 RVA 0x2882fa0
GameCore::City::Instance & Culture::EditCity() {
    return *m_pCity;
}

// Linux XP2 RVA 0x2882cf0
const GameCore::City::Instance & Culture::GetCity() const {
    return *m_pCity;
}

} // namespace GameCore::City

#include "FixedPointT.inl"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/CityHexspace.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Definition/CivilizationLevel.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement_MODE.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Improvement_Tourism.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/District/Instance.inl"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/IInstance.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Initializer.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Improvements/Functions.hpp"
#include "GameCore/Rules/Improvements/Instance.hpp"
#include "GameCore/Rules/Placement/ExpelOptions.inl"
#include "GameCore/Rules/Placement/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "Localization/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "Types/Vector.inl"
#include <cmath>
#include <cstdint>
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Player/Processor.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace GameCore { extern YieldTypes YIELD_CULTURE; extern int NUM_YIELD_TYPES; }

// Linux XP2 RVA 0x242d6c0
void GameCore::City::Culture::SetNoCultureBorderExpansion(bool bValue) {
    this->m_bNoCultureBorderExpansion = bValue;
}

// Linux XP2 RVA 0x27155b0
int GameCore::City::Culture::GetNextPlot() const {
    return m_iNextBuyablePlot;
}

// Linux XP2 RVA 0x2882d30
bool GameCore::City::Culture::GetNoCultureBorderExpansion() const {
    return m_bNoCultureBorderExpansion;
}

namespace GameCore::City {

// Linux XP2 RVA 0x287fe50
Culture::~Culture() = default;

// Linux XP2 RVA 0x2a81450
GameCore::EraTypes Culture::GetMinEraEnhancedTourism() const {
    return m_eMinEraEnhancedTourism;
}

// Linux XP2 RVA 0x2a81460
int Culture::GetEnhancedTourismModifier() const {
    return m_iEnhancedTourismModifier;
}

// Linux XP2 RVA 0x24204f0
void Culture::SetMinEraEnhancedTourismModifier(GameCore::EraTypes eMinEra, int iModifier) {
    m_eMinEraEnhancedTourism = eMinEra;
    m_iEnhancedTourismModifier = iModifier;
}

// Linux XP2 RVA 0x242b370
void Culture::ChangeImprovementTourismModifier(int iDelta) {
    m_iImprovementTourismModifier += iDelta;
}

// Linux XP2 RVA 0x242b390
void Culture::ChangeNationalParkTourismModifier(int iDelta) {
    m_iNationalParkTourismModifier += iDelta;
}

// Linux XP2 RVA 0x242b4f0
void Culture::ChangeTourismPerFeature(int iDelta) {
    m_iTourismPerFeature += iDelta;
}

// Linux XP2 RVA 0x2715590
GameCore::FixedPoint Culture::GetCurrentCityCulture() const {
    return m_xCulture;
}

// Linux XP2 RVA 0x241faf0
void Culture::ChangeBorderExpansionModifier(int iDelta) {
    m_iBorderExpansionModifier += iDelta;
}

// Linux XP2 RVA 0x2882d50
int Culture::GetBorderExpansionModifier() {
    return m_iBorderExpansionModifier;
}

// Linux XP2 RVA 0x2879190
int Culture::GetLoyaltyFromGreatWorksCitizen() const {
    return m_iLoyaltyFromGreatWorksCitizenModifier;
}

// Linux XP2 RVA 0x242bf30
void Culture::ChangeLoyaltyFromGreatWorksCitizen(int iValue) {
    m_iLoyaltyFromGreatWorksCitizenModifier += iValue;
}

// Linux XP2 RVA 0x28830b0
int Culture::GetTourismFromGreenEnergyModifier() const {
    return m_iTourismFromGreenEnergyModifier;
}

// Linux XP2 RVA 0x242b350
void Culture::ChangeTourismFromGreenEnergyModifier(int iValue) {
    m_iTourismFromGreenEnergyModifier += iValue;
}

// Linux XP2 RVA 0x287fe70
void Culture::Initialize(GameCore::City::Instance * pCity) {
    m_pCity = pCity;
}

// Linux XP2 RVA 0x287fea0
const GameCore::Player::Instance & Culture::GetPlayer() const {
    return Player::Manager::Get().GetPlayer(GetCity().GetOwner());
}

// Linux XP2 RVA 0x287fee0
GameCore::Player::Instance & Culture::EditPlayer() {
    return Player::Manager::Edit().EditPlayer(GetCity().GetOwner());
}

} // namespace GameCore::City

// Linux XP2 RVA 0x28831f0
int GameCore::City::Culture::GetImprovementTourismModifier() const { return m_iImprovementTourismModifier; }

// Linux XP2 RVA 0x2882d70
__attribute__((noinline))
int GameCore::City::Culture::GetNationalParkTourismModifier() const {
    // XP2 emits repeated getter calls from its callers.
    __asm__ __volatile__("" ::: "memory");
    return m_iNationalParkTourismModifier;
}

// Linux XP2 RVA 0x2883200
int GameCore::City::Culture::GetTourismPerFeature() const { return m_iTourismPerFeature; }

// Linux XP2 RVA 0x2883150
__attribute__((noinline))
int GameCore::City::Culture::GetExpendedGreatPersonTiles() const {
    // XP2 emits repeated getter calls from its callers.
    __asm__ __volatile__("" ::: "memory");
    return m_iExpendedGreatPersonTiles;
}

// Linux XP2 RVA 0x241f8c0
void GameCore::City::Culture::ChangeExpendedGreatPersonTiles(int value) { this->m_iExpendedGreatPersonTiles += value; }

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
    m_bNoCultureBorderExpansion = false;
    m_iTourismPerFeature = 0;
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

} // namespace GameCore::City


namespace GameCore::City {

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
            __asm__ __volatile__("" : "+r"(iPlotsAcquiredSoFar));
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

} // namespace GameCore::City


namespace GameCore::City {

// Linux XP2 RVA 0x28809c0
int Culture::GetTourism() const {
    const int iReligiousTourism = GetReligiousTourism();
    return iReligiousTourism + GetNonreligiousTourism();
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
            if (GameCore::NUM_YIELD_TYPES > 0) {
                for (int iYieldLoop = 0; iYieldLoop < GameCore::NUM_YIELD_TYPES; ++iYieldLoop)
                    iReturnValue += pkDistrict->CalculateTourismAdjacencyYieldModifier(static_cast<YieldTypes>(iYieldLoop));
            }
        }
    }
    return iReturnValue;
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
        const auto kPlotCityID = pPlot->GetCityAttributes().GetOwningCity();
        if (kPlotCityID.GetOwner() != m_pCity->GetOwner()) continue;
        const auto kWorkingCityID = pPlot->GetCityAttributes().GetOwningCity();
        if (kWorkingCityID.GetID() != city.GetID()) continue;
        const auto eImprovement = pPlot->GetImprovementType();
        if (eImprovement == ImprovementTypes(-1)) continue;
        const auto* improvement = kImprovementInfo.At(static_cast<std::uint32_t>(eImprovement));
        const auto kRef = kTourismInfo.Find(improvement->GetTypeHash());
        if (kRef == nullptr) continue;
        if (kRef->GetPrereqCivicReference() != nullptr &&
            !kPlayer.GetCulture().HasCivic(static_cast<CivicTypes>(
                kRef->GetPrereqCivicReference()->GetCollectionIndex()))) continue;
        if (kRef->GetPrereqTechReference() != nullptr &&
            !kPlayer.GetTechs().HasTech(static_cast<TechTypes>(
                kRef->GetPrereqTechReference()->GetCollectionIndex()))) continue;
        const auto eTourismType = static_cast<GameCore::TourismSourceTypes>(
            Definition::Utility::NameToTourismSourceType(kRef->GetTourismSourceHash()));
        const int iPlotIndex = pPlot->GetIndex();
        const int iTourism = GetTourismFromImprovementOnPlot(eTourismType, pPlot,
                                                             GetImprovementTourismModifier(eImprovement));
        kPlayerCulture.AddTourismAtPlot(iPlotIndex, iTourism);
    }
}

// Linux XP2 RVA 0x28814d0
void Culture::RecordTourismFromFeatures() {
    Player::Culture& kPlayerCulture = EditPlayer().EditCulture();
    const auto& city = GetCity();
    if (city.GetCulture().GetTourismPerFeature() <= 0) return;
    const int iNumPlotsAroundCity = CityHexspace::GetNumPlots();
    for (int iI = 0; iI < iNumPlotsAroundCity; ++iI) {
        const Map::Plot::Instance* pPlot = CityHexspace::GetPlotFromCityIndex(&city, iI);
        if (pPlot == nullptr) continue;
        if (pPlot->GetCityAttributes().GetOwningCity().GetOwner() != m_pCity->GetOwner() ||
            pPlot->GetCityAttributes().GetOwningCity().GetID() != city.GetID()) continue;
        if (pPlot->GetFeatureType() == FeatureTypes(-1)) continue;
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
// Linux XP2 RVA 0x28825a0
int Culture::GetTourismFromFeatureOnPlot(const Map::Plot::Instance* pPlot) const {
    int iReturnValue = 0;
    int iTourismPerFeature = GetTourismPerFeature();
    if (iTourismPerFeature > 0 && pPlot->GetFeatureType() != FeatureTypes(-1)) iReturnValue = iTourismPerFeature;
    return iReturnValue;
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
        const int iModifier = city->GetCulture().GetImprovementTourismModifier();
        if (iModifier > 0)
            iReturnValue = iReturnValue * (100 + city->GetCulture().GetImprovementTourismModifier()) / 100;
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

} // namespace GameCore::City


namespace GameCore::City {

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
    if (pkMap == nullptr) return false;
    const auto* pkPlot = pkMap->GetPlot(kLocation);
    if (pkPlot == nullptr) return false;
    const Player::CityID kFromCityID = pkPlot->GetCityAttributes().GetOwningCity();
    const City::Instance* pkFromCity = CManager::GetCity(kFromCityID);
    if (pkFromCity == nullptr || pkFromCity->GetComponentID() == GetCity().GetComponentID()) return false;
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
    if (!bFoundAdjacentOwned || bFoundAdjacentOtherCityCenter) return false;

    if (!GameCore::Game::Economic::Manager::Get().IsAllowedToUse(GetCity().GetOwner())) return false;
    bool bCanSwap = true;
    const auto eFinalImprovement = pkPlot->GetImprovementType();
    if (eFinalImprovement == ImprovementTypes(-1)) {
        bCanSwap = false;
    } else {
        const auto* finalImprovement = Definitions::GetImprovementDefinitions().At(
            static_cast<std::uint32_t>(eFinalImprovement));
        if (finalImprovement == nullptr) {
            bCanSwap = false;
        } else {
            const auto mode = Definitions::GetImprovement_MODEDefinitions().Find(
                finalImprovement->GetTypeHash());
            if (mode == nullptr) {
                bCanSwap = false;
            } else if (mode->IsIndustry() || mode->IsCorporation()) {
                bCanSwap = false;
            }
        }
    }
    return bCanSwap;
}

// Linux XP2 RVA 0x2881d60
void Culture::SwapPlotFromCity(PlotCoord kLocation) {
    if (CanSwapPlotFromCity(kLocation)) AnnexPlot(kLocation);
}

// Linux XP2 RVA 0x2881db0
void Culture::AnnexPlot(int plotID) {
    auto* pkMap = Context::Globals::EditMap();
    const auto* pkAnnexPlot = pkMap->GetPlot(plotID);
    AnnexPlot(pkAnnexPlot->GetLocation());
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
                Reporting::Notification::Send(unit->GetOwner(), Reporting::Notification::Type(0xf9daff70),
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

    Reporting::Event::Send(Reporting::Event::Type(0xfb5f1edbu), GetCity().GetComponentID(), kLocation);
    auto* pGame = Context::Globals::GetGame();
    pGame->GetSignals().OnPlotAnnexed.Dispatch(
        ePlayer, &EditCity(), pkAnnexPlot, kOldCityID);
    if (!kOldCityID.IsValid()) return;
    City::Instance* pkOldCity = CManager::EditCity(kOldCityID);
    if (pkOldCity == nullptr) return;
    --pkOldCity->EditCulture().m_iPlotsAcquired;
    pkOldCity->EditCitizens().ReallocateCitizens();
    Reporting::Event::Send(Reporting::Event::Type(0xfb5f1edbu), kOldCityID, kLocation);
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
