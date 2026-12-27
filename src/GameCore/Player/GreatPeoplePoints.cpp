#include "FAutoVariableAccess.inl"
#include "c6elems.hpp"
#include "GameCore/AI/CityPlotReservationInfo.hpp"
#include "GameCore/Player/GovernmentSlot.hpp"
#include "GameCore/Player/GovernmentSlotReplacement.hpp"
#include "GameCore/Player/GovernmentTypeSlotModifier.hpp"
#include "GameCore/Unit/Sight/PlotEntry.hpp"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "GameCore/Player/YieldChangePerEarnedGreatPersonClassOnResourceTypeArray.hpp"
#include "GameCore/ParentPtr.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b13940
const GameCore::Player::Instance & GreatPeoplePoints::GetPlayer() const {
    return *m_pPlayer;
}

// Linux XP2 RVA 0x2b145d0
GameCore::Player::Instance & GreatPeoplePoints::EditPlayer() {
    return *m_pPlayer;
}

} // namespace GameCore::Player

#include "GameCore/Player/ComponentID.inl"
#include "FixedPointT.inl"
#include "Types/Vector.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"

#include "AutoVariable/Functions.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_GreatPersonPoint.hpp"
#include "GameCore/Definition/CivilizationLevel.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/District_CitizenGreatPersonPoint.hpp"
#include "GameCore/Definition/District_GreatPersonPoint.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Project_GreatPersonPoint.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/CultureAccess.inl"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Unit/GreatPerson.hpp"
#include "GameCore/Unit/IInstance.hpp"
#include "GameCore/Unit/Instance.hpp"

#include <algorithm>

namespace GameCore {
extern YieldTypes YIELD_FAITH;
extern YieldTypes YIELD_GOLD;
}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b11300
GreatPeoplePoints::GreatPeoplePoints()
    : m_syncArchive(*this, AutoVariableString("PlayerGreatPeoplePoints"), AutoVariable::GetSyncManager()),
      m_axPointsTotal(AutoVariableString("m_axPointsTotal"), m_syncArchive),
      m_axPointsEarnedThisTurn(AutoVariableString("m_axPointsEarnedThisTurn"), m_syncArchive),
      m_axBonusPointsPerTurn(AutoVariableString("m_axBonusPointsPerTurn"), m_syncArchive),
      m_aiBonusPointsPerTurnPercent(AutoVariableString("m_aiBonusPointsPerTurnPercent"), m_syncArchive),
      m_iFreeGreatPersonPoints(AutoVariableString("m_iFreeGreatPersonPoints"), m_syncArchive),
      m_iPointsRefundPercent(AutoVariableString("m_iPointsRefundPercent"), m_syncArchive),
      m_aiPatronageDiscountPercent(AutoVariableString("m_aiPatronageDiscountPercent"), m_syncArchive),
      m_axYieldModifierPerEarnedGreatPerson(AutoVariableString("m_axYieldModifierPerEarnedGreatPerson"), m_syncArchive),
      m_aYieldChangePerEarnedGreatPersonClass(AutoVariableString("m_aYieldChangePerEarnedGreatPersonClass"), m_syncArchive),
      m_bNoPatronageFaith(AutoVariableString("m_bNoPatronageFaith"), m_syncArchive),
      m_bNoPatronageGold(AutoVariableString("m_bNoPatronageGold"), m_syncArchive),
      m_aGreatPersonBoostList(AutoVariableString("m_aGreatPersonBoostList"), m_syncArchive),
      m_aGreatPersonClassNoPoints(AutoVariableString("m_aGreatPersonClassNoPoints"), m_syncArchive),
      m_pPlayer(nullptr) {
    m_syncArchive.SetDebugFullPayloadDeltaUnion(true);
}

// Linux XP2 RVA 0x2b11290
void GreatPeoplePoints::Initialize(GameCore::Player::Instance * pPlayer) {
    m_pPlayer = pPlayer;
    ComponentID componentID(GetPlayer().GetID(), 0, ComponentID::PLAYER_GPPOINTS);
    m_syncArchive.SetID(componentID.GetBits());
    Reset();
}

// Linux XP2 RVA 0x2b12350
void GreatPeoplePoints::ChangePointsTotal(GameCore::GreatPersonClassTypes eClass, GameCore::FixedPoint xChange) {
    const int index = static_cast<int>(eClass);
    if (index < 0 || index >= static_cast<int>(m_axPointsTotal.get().size())) return;
    if (!CanEarnPoints() && xChange > GameCore::FixedPoint(0)) return;
    SetPointsTotal(eClass, m_axPointsTotal.edit()[static_cast<uint>(index)] + xChange);
}

// Linux XP2 RVA 0x2b123f0
GameCore::FixedPoint GreatPeoplePoints::GetPointsTotal(GameCore::GreatPersonClassTypes eClass) const {
    const int index = static_cast<int>(eClass);
    if (index < 0 || index >= static_cast<int>(m_axPointsTotal.get().size())) return GameCore::FixedPoint(0);
    return m_axPointsTotal.get()[static_cast<uint>(index)] + GameCore::FixedPoint(m_iFreeGreatPersonPoints.get());
}

// Linux XP2 RVA 0x2b12460
void GreatPeoplePoints::SetPointsTotal(GameCore::GreatPersonClassTypes eClass, GameCore::FixedPoint xValue) {
    if (static_cast<int>(eClass) < 0 ||
        static_cast<int>(eClass) >= static_cast<int>(m_axPointsTotal.get().size())) return;
    if (!(xValue >= GameCore::FixedPoint(0))) xValue = 0;
    if (!CanEarnPoints() && xValue > m_axPointsTotal.get()[static_cast<uint>(eClass)]) return;
    FixedPoint xOldValue = m_axPointsTotal.get()[static_cast<uint>(eClass)];
    if (xValue != xOldValue) {
        m_axPointsTotal.edit()[static_cast<uint>(eClass)] = xValue;
        Context::Globals::GetGame()->GetSignals().OnGreatPersonPointsChanged.Dispatch(
            m_pPlayer.edit(), eClass, xValue, xValue - xOldValue);
        Reporting::Event::Send(Reporting::Event::Type(0x884c48ceu), static_cast<int>(GetPlayer().GetID()));
    }
}

// Linux XP2 RVA 0x2b125d0
GameCore::FixedPoint GreatPeoplePoints::GetBonusPointsPerTurn(GameCore::GreatPersonClassTypes eClass) const {
    const int index = static_cast<int>(eClass);
    if (index < 0 || index >= static_cast<int>(m_axBonusPointsPerTurn.get().size())) return GameCore::FixedPoint(0);
    return m_axBonusPointsPerTurn.get()[static_cast<uint>(index)];
}

// Linux XP2 RVA 0x2b12620
void GreatPeoplePoints::SetBonusPointsPerTurn(GameCore::GreatPersonClassTypes eClass, GameCore::FixedPoint xValue) {
    const int index = static_cast<int>(eClass);
    if (index < 0 || index >= static_cast<int>(m_axBonusPointsPerTurn.get().size())) return;
    if (xValue.AsInt() < 0) xValue = 0;
    m_axBonusPointsPerTurn.edit()[static_cast<uint>(index)] = xValue;
}

// Linux XP2 RVA 0x2b12680
void GreatPeoplePoints::ChangeBonusPointsPerTurn(GameCore::GreatPersonClassTypes eClass, GameCore::FixedPoint xChange) {
    const int index = static_cast<int>(eClass);
    if (index < 0 || index >= static_cast<int>(m_axBonusPointsPerTurn.get().size())) return;
    SetBonusPointsPerTurn(eClass, xChange + m_axBonusPointsPerTurn.edit()[static_cast<uint>(index)]);
}

// Linux XP2 RVA 0x2b126f0
int GreatPeoplePoints::GetBonusPointsPerTurnPercent(GameCore::GreatPersonClassTypes eClass) const {
    const int index = static_cast<int>(eClass);
    if (index < 0 || index >= static_cast<int>(m_axBonusPointsPerTurn.get().size())) return 0;
    return m_aiBonusPointsPerTurnPercent.get()[static_cast<uint>(index)] +
           Bonuses::Get(GetPlayer()).GetTotalBonus(GameCore::GovernmentBonusTypes::GOVERNMENTBONUS_GREAT_PEOPLE);
}

// Linux XP2 RVA 0x2b12750
void GreatPeoplePoints::ChangeBonusPointsPerTurnPercent(GameCore::GreatPersonClassTypes eClass, int iChange) {
    const int index = static_cast<int>(eClass);
    if (index < 0 || index >= static_cast<int>(m_axBonusPointsPerTurn.get().size())) return;
    m_aiBonusPointsPerTurnPercent.edit()[static_cast<uint>(index)] += iChange;
    if (m_aiBonusPointsPerTurnPercent.get()[static_cast<uint>(index)] < 0)
        m_aiBonusPointsPerTurnPercent.edit()[static_cast<uint>(index)] = 0;
}

// Linux XP2 RVA 0x2b128b0
int GreatPeoplePoints::GetPatronageDiscountPercent(GameCore::YieldTypes eYield) const {
    const int index = static_cast<int>(eYield);
    if (index < 0 || index >= static_cast<int>(m_aiPatronageDiscountPercent.get().size())) return 0;
    return m_aiPatronageDiscountPercent.get()[static_cast<uint>(index)];
}

// Linux XP2 RVA 0x2b128f0
void GreatPeoplePoints::ChangePatronageDiscountPercent(GameCore::YieldTypes eYield, int iChange) {
    const int index = static_cast<int>(eYield);
    if (index < 0 || index >= static_cast<int>(m_aiPatronageDiscountPercent.get().size())) return;
    m_aiPatronageDiscountPercent.edit()[static_cast<uint>(index)] += iChange;
    if (m_aiPatronageDiscountPercent.get()[static_cast<uint>(index)] > 100)
        m_aiPatronageDiscountPercent.edit()[static_cast<uint>(index)] = 100;
    if (m_aiPatronageDiscountPercent.get()[static_cast<uint>(index)] < 0)
        m_aiPatronageDiscountPercent.edit()[static_cast<uint>(index)] = 0;
}

// Linux XP2 RVA 0x2b12990
bool GreatPeoplePoints::IsNoPatronageWith(GameCore::YieldTypes eYield) const {
    if (eYield == GameCore::YIELD_GOLD) return m_bNoPatronageGold.get();
    if (eYield == GameCore::YIELD_FAITH) return m_bNoPatronageFaith.get();
    return false;
}

// Linux XP2 RVA 0x2b129c0
void GreatPeoplePoints::SetNoPatronageWith(GameCore::YieldTypes eYield, bool bNewValue) {
    if (eYield == GameCore::YIELD_GOLD) m_bNoPatronageGold = bNewValue;
    else if (eYield == GameCore::YIELD_FAITH) m_bNoPatronageFaith = bNewValue;
}

// Linux XP2 RVA 0x2b12a00
bool GreatPeoplePoints::IsGreatPersonClassNoPoints(GameCore::GreatPersonClassTypes eGPClass) const {
    for (const auto eClass : m_aGreatPersonClassNoPoints.get())
        if (eClass == eGPClass) return true;
    return false;
}

// Linux XP2 RVA 0x2b12a50
GameCore::FixedPoint GreatPeoplePoints::GetCachedPointsPerTurn(GameCore::GreatPersonClassTypes eClass) const {
    GameCore::FixedPoint xPoints(0);
    if (!CanEarnPoints()) return xPoints;
    for (const auto & city : GetPlayer().GetCities()) {
        if (city.HasCityBuildAI()) {
            const auto & buildAI = city.GetCityBuildAI();
            const auto & classInfo = Definitions::GetGreatPersonClassDefinitions().At(static_cast<uint>(eClass));
            const auto pseudoYield = classInfo->GetPseudoYieldReference()->GetCollectionIndex();
            xPoints += buildAI.GetCityPseudoYield(static_cast<GameCore::PseudoYieldTypes>(pseudoYield));
        }
        const auto eHappiness = city.GetGrowth().GetHappiness();
        xPoints += city.GetCityHappinessGreatPersonModifier(eHappiness, eClass);
    }
    xPoints += GameCore::FixedPoint(GetBonusPointsPerTurn(eClass).AsInt());
    const int iPercent = GetBonusPointsPerTurnPercent(eClass);
    if (iPercent > 0) {
        xPoints += xPoints * (GameCore::FixedPoint(iPercent) / GameCore::FixedPoint(100));
    }
    return xPoints;
}

// Linux XP2 RVA 0x2b12c20
GameCore::FixedPoint GreatPeoplePoints::GetFaithFromUnusedGreatPeoplePoints() const {
    GameCore::FixedPoint xUnusedPoints(0);
    for (const auto * pClassInfo : Definitions::GetGreatPersonClassDefinitions()) {
        if (!pClassInfo) continue;
        const auto eClass = static_cast<GameCore::GreatPersonClassTypes>(pClassInfo->GetCollectionIndex());
        if (!Game::GreatPeople::Get().CanEverEarnClass(GetPlayer().GetID(), eClass, false, nullptr))
            xUnusedPoints += GetPointsEarnedThisTurn(eClass);
    }
    GameCore::FixedPoint xFaith(0);
    if (xUnusedPoints > GameCore::FixedPoint(0)) {
        GameCore::FixedPoint xRate(Context::Globals::GetParameters()->FAITH_PER_UNUSED_GREAT_PERSON_POINT());
        xFaith = xRate * xUnusedPoints;
    }
    return xFaith;
}

// Linux XP2 RVA 0x2b12d50
GameCore::FixedPoint GreatPeoplePoints::GetYieldModifierFromEarnedGreatPeople(GameCore::YieldTypes eYield) const {
    GameCore::FixedPoint xModifier(0);
    GameCore::Game::Instance * const pkGame = Context::Globals::GetGame();
    if (pkGame) {
        const FixedPoint xModifierPerPerson = GetYieldModifierPerEarnedGreatPerson(eYield);
        if (xModifierPerPerson > GameCore::FixedPoint(0)) {
            const int iGreatPeopleEarned = Game::GreatPeople::Get().CountPeopleReceivedByPlayer(
                static_cast<GameCore::GreatPersonClassTypes>(-1), GetPlayer().GetID());
            xModifier += xModifierPerPerson * GameCore::FixedPoint(iGreatPeopleEarned);
        }
    }
    const int iMaxModifier = Context::Globals::GetParameters()->YIELD_MODIFIER_PER_EARNED_GREAT_PERSON_MAXIMUM();
    if (xModifier > GameCore::FixedPoint(iMaxModifier)) xModifier = iMaxModifier;
    return xModifier;
}

// Linux XP2 RVA 0x2b12e50
GameCore::FixedPoint GreatPeoplePoints::GetYieldModifierPerEarnedGreatPerson(GameCore::YieldTypes eYield) const {
    const uint index = static_cast<uint>(eYield);
    if (index >= m_axYieldModifierPerEarnedGreatPerson.get().size()) return GameCore::FixedPoint(0);
    return m_axYieldModifierPerEarnedGreatPerson.get()[index];
}

// Linux XP2 RVA 0x2b12ea0
void GreatPeoplePoints::SetYieldModifierPerEarnedGreatPerson(GameCore::YieldTypes eYield, GameCore::FixedPoint xValue) {
    const uint index = static_cast<uint>(eYield);
    if (index >= m_axYieldModifierPerEarnedGreatPerson.get().size()) return;
    m_axYieldModifierPerEarnedGreatPerson.edit()[index] = xValue;
}

// Linux XP2 RVA 0x24220a0
void GreatPeoplePoints::ChangeYieldModifierPerEarnedGreatPerson(GameCore::YieldTypes eYield, GameCore::FixedPoint xChange) {
    SetYieldModifierPerEarnedGreatPerson(eYield, GetYieldModifierPerEarnedGreatPerson(eYield) + xChange);
}

// Linux XP2 RVA 0x2b12ef0
void GreatPeoplePoints::ChangeChangeYieldChangePerEarnedGreatPersonClassOnResource(
    GameCore::YieldTypes eYield, GameCore::GreatPersonClassTypes eClass, GameCore::ResourceTypes eResource, int iChange) {
    if (iChange < 0) {
        YieldChangePerEarnedGreatPersonClassOnResourceTypeArray kYields;
        bool bRemoved = false;
        for (const auto & kYieldChangePerEarned : m_aYieldChangePerEarnedGreatPersonClass.get()) {
            // XP2 keeps only the prefix before the first matching adjustment.
            if (bRemoved) continue;
            if (kYieldChangePerEarned.m_eYield == eYield &&
                kYieldChangePerEarned.m_eGreatPersonClass == eClass &&
                kYieldChangePerEarned.m_eResource == eResource &&
                static_cast<unsigned>(kYieldChangePerEarned.m_iAmount) == 0u - static_cast<unsigned>(iChange)) {
                bRemoved = true;
            } else {
                kYields.push_back(kYieldChangePerEarned);
            }
        }
        m_aYieldChangePerEarnedGreatPersonClass.edit() = kYields;
    } else if (eYield != static_cast<GameCore::YieldTypes>(-1) &&
               eClass != static_cast<GameCore::GreatPersonClassTypes>(-1) &&
               eResource != static_cast<GameCore::ResourceTypes>(-1)) {
        YieldChangePerEarnedGreatPersonClassOnResourceType kModifier;
        kModifier.m_eYield = eYield;
        kModifier.m_eGreatPersonClass = eClass;
        kModifier.m_eResource = eResource;
        kModifier.m_iAmount = iChange;
        m_aYieldChangePerEarnedGreatPersonClass.edit().push_back(kModifier);
    }
}

// Linux XP2 RVA 0x2b13060
int GreatPeoplePoints::GetYieldChangePerEarnedGreatPersonClassOnResource(
    GameCore::YieldTypes eYield, GameCore::GreatPersonClassTypes eClass, GameCore::ResourceTypes eResource) const {
    int iReturnValue = 0;
    for (const auto & kYieldChangePerEarned : m_aYieldChangePerEarnedGreatPersonClass.get())
        if (kYieldChangePerEarned.m_eYield == eYield && kYieldChangePerEarned.m_eGreatPersonClass == eClass &&
            kYieldChangePerEarned.m_eResource == eResource)
            iReturnValue += kYieldChangePerEarned.m_iAmount;
    return iReturnValue;
}

// Linux XP2 RVA 0x2b130e0
int GreatPeoplePoints::CalculateYieldChangePerEarnedGreatPersonClassOnResource(
    GameCore::YieldTypes eYield, GameCore::ResourceTypes eResource) const {
    int iReturn = 0;
    if (Context::Globals::GetGame()) {
        const GameCore::Definition::GreatPersonClassCollection & greatPersonClasses = Definitions::GetGreatPersonClassDefinitions();
        for (const auto * it : greatPersonClasses) {
            const auto eGreatPersonClass = static_cast<GameCore::GreatPersonClassTypes>(it->GetCollectionIndex());
            const int iValuePerGreatPerson =
                GetYieldChangePerEarnedGreatPersonClassOnResource(eYield, eGreatPersonClass, eResource);
            if (iValuePerGreatPerson > 0) {
                iReturn += iValuePerGreatPerson * Game::GreatPeople::Get().CountPeopleReceivedByPlayer(
                    eGreatPersonClass, GetPlayer().GetID());
            }
        }
    }
    return iReturn;
}

// Linux XP2 RVA 0x2b11cb0
GameCore::FixedPoint GreatPeoplePoints::CalculatePointsPerTurn(GameCore::GreatPersonClassTypes eClass) {
    GameCore::FixedPoint xPoints(0);
    if (CanEarnPoints()) {
        if (IsGreatPersonClassNoPoints(eClass)) return GameCore::FixedPoint(0);
        const auto & districtPoints = Definitions::GetDistrict_GreatPersonPointDefinitions();
        const auto & districtPointsPerCitizen = Definitions::GetDistrict_CitizenGreatPersonPointDefinitions();
        for (GameCore::City::Instance & city : EditPlayer().EditCities()) {
            GameCore::FixedPoint xCityPoints(0);
            for (const unsigned int & districtID : city.GetDistricts().GetList()) {
                const GameCore::District::Instance * pkDistrict = city.GetDistricts().GetDistrictByID(districtID);
                if (!pkDistrict->IsComplete()) continue;
                if (pkDistrict->IsPillaged()) continue;
                for (auto * const & it : districtPoints) {
                    const GameCore::Definition::District * const pDistrictReference = it->GetDistrictReference();
                    if (!pDistrictReference) continue;
                    if (static_cast<uint>(pkDistrict->GetType()) != pDistrictReference->GetCollectionIndex()) continue;
                    const GameCore::Definition::GreatPersonClass * const pClassReference = it->GetGreatPersonClassReference();
                    if (!pClassReference) continue;
                    if (pClassReference->GetCollectionIndex() != static_cast<uint>(eClass)) continue;
                    xCityPoints += GameCore::FixedPoint(pkDistrict->GetGreatPersonPointAdjuster());
                    xCityPoints += GameCore::FixedPoint(
                        it->GetPointsPerTurn() * (pkDistrict->GetGreatPersonPointMultiplier() + 100) / 100);
                }
                xCityPoints += pkDistrict->GetGreatPersonPointChange(eClass);
                for (auto * const & it : districtPointsPerCitizen) {
                    const GameCore::Definition::District * const pDistrictReference = it->GetDistrictReference();
                    if (!pDistrictReference) continue;
                    if (static_cast<uint>(pkDistrict->GetType()) != pDistrictReference->GetCollectionIndex()) continue;
                    const GameCore::Definition::GreatPersonClass * const pClassReference = it->GetGreatPersonClassReference();
                    if (!pClassReference) continue;
                    if (pClassReference->GetCollectionIndex() != static_cast<uint>(eClass)) continue;
                    const GameCore::Map::Plot::Instance * districtPlot = pkDistrict->GetPlot();
                    if (!districtPlot) break;
                    const int citizensWorkingDistrict = city.GetCitizens().GetPlotWorkers(districtPlot) +
                        city.GetCitizens().GetPlotForcedWorkers(districtPlot);
                    if (citizensWorkingDistrict <= 0) continue;
                    xCityPoints += GameCore::FixedPoint(it->GetPointsPerTurn() * citizensWorkingDistrict);
                }
            }
            const auto & buildingPoints = Definitions::GetBuilding_GreatPersonPointDefinitions();
            for (auto * const & it : buildingPoints) {
                const GameCore::Definition::GreatPersonClass * const pClassReference = it->GetGreatPersonClassReference();
                if (!pClassReference) continue;
                if (pClassReference->GetCollectionIndex() != static_cast<uint>(eClass)) continue;
                const GameCore::Definition::Building * const pBuildingReference = it->GetBuildingReference();
                if (!pBuildingReference) continue;
                const GameCore::BuildingTypes eBuilding = static_cast<GameCore::BuildingTypes>(pBuildingReference->GetCollectionIndex());
                const int iNumBuildings = city.GetBuildings().HasBuilding(eBuilding);
                if (iNumBuildings == 0) continue;
                if (city.GetBuildings().IsPillaged(eBuilding)) continue;
                xCityPoints += GameCore::FixedPoint(it->GetPointsPerTurn());
            }
            const int iCityBonusPercent = city.GetGreatPersonPointBonusPercent();
            if (xCityPoints != GameCore::FixedPoint(0)) {
                if (iCityBonusPercent != 0) {
                    xCityPoints = (xCityPoints * GameCore::FixedPoint(iCityBonusPercent + 100)) /
                        GameCore::FixedPoint(100);
                }
            }
            xPoints += xCityPoints;
            if (city.HasCityBuildAI()) {
                city.EditCityBuildAI().CacheCityPseudoYield(
                    xCityPoints,
                    static_cast<GameCore::PseudoYieldTypes>(Definitions::GetGreatPersonClassDefinitions()
                        .At(static_cast<uint>(eClass))->GetPseudoYieldReference()->GetCollectionIndex()));
            }
        }
        for (const GameCore::City::Instance & kCity : GetPlayer().GetCities()) {
            const GameCore::HappinessTypes eHappiness = kCity.GetGrowth().GetHappiness();
            xPoints += kCity.GetCityHappinessGreatPersonModifier(eHappiness, eClass);
        }
        xPoints += GameCore::FixedPoint(GetBonusPointsPerTurn(eClass).AsInt());
        const int iModifier = GetBonusPointsPerTurnPercent(eClass);
        if (iModifier > 0) {
            xPoints += xPoints * (GameCore::FixedPoint(iModifier) / GameCore::FixedPoint(100));
        }
    }
    return xPoints;
}

// Linux XP2 RVA 0x2b131b0
void GreatPeoplePoints::OnProjectAdvanced(GameCore::ProjectTypes eProject, GameCore::IDType cityID) {
    const GameCore::Definition::Project * const pProjectInfo = Definitions::GetProjectDefinitions().At(static_cast<uint>(eProject));
    if (!pProjectInfo) return;
    const GameCore::Definition::Project_GreatPersonPointReferenceCollection & kPointInfos =
        pProjectInfo->GetGreatPersonPointsReference();
    const GameCore::City::Instance * pCity = GetPlayer().GetCities().Find(cityID);
    const GameCore::Definition::District * pDistrictRef = pProjectInfo->GetPrereqDistrictReference();
    int pointsMultiplierFromBuildings = 100;
    if (pCity && pDistrictRef) {
        const GameCore::District::Instance * pDistrict = pCity->GetDistricts().GetDistrict(
            static_cast<GameCore::DistrictTypes>(pDistrictRef->GetCollectionIndex()), true);
        if (pDistrict && pDistrict->GetPlot() && !pDistrict->IsPillaged() && pDistrict->IsComplete()) {
            const int iNumBuildings = pCity->GetBuildings().GetNumBuildingsAtLocation(pDistrict->GetPlot()->GetIndex());
            pointsMultiplierFromBuildings += iNumBuildings * static_cast<int>(GetPlayer().GetDynamicProperties().GetVariant(0x27be6039));
        }
    }
    for (const GameCore::Definition::Project_GreatPersonPoint * const & pPointInfo : kPointInfos) {
        if (!pPointInfo) continue;
        const GameCore::Definition::GreatPersonClass * const pClassReference = pPointInfo->GetGreatPersonClassReference();
        if (!pClassReference) continue;
        const auto eClass = static_cast<GameCore::GreatPersonClassTypes>(pClassReference->GetCollectionIndex());
        int iPoints = IsGreatPersonClassNoPoints(eClass) ? 0 : pPointInfo->GetPoints();
        iPoints = iPoints * pointsMultiplierFromBuildings / 100;
        const GameCore::CostProgressionModels eModel = GameCore::Definition::Utility::NameToCostProgressionModel(
            static_cast<int>(pPointInfo->GetPointProgressionModelHash()));
        if (eModel == GameCore::CostProgressionModels::COST_PROGRESSION_GAME_PROGRESS) {
            const int iParam1 = pPointInfo->GetPointProgressionParam1();
            const int iTechProgress = GetPlayer().GetTechs().GetPercentCompleteAllTechs();
            const int iCivicProgress = GetPlayer().GetCulture().GetPercentCompleteAllCivics();
            const int iData1 = iTechProgress > iCivicProgress ? GetPlayer().GetTechs().GetPercentCompleteAllTechs()
                                                               : GetPlayer().GetCulture().GetPercentCompleteAllCivics();
            iPoints = Rules::Economic::Get().ComputeCostEscalation(eModel, iPoints, iParam1, iData1, m_pPlayer.edit());
        }
        const GameCore::FixedPoint xPoints(iPoints);
        m_axPointsEarnedThisTurn.edit()[static_cast<size_t>(eClass)] += xPoints;
        ChangePointsTotal(eClass, GameCore::FixedPoint(iPoints));
    }
}

// Linux XP2 RVA 0x2b134e0
void GreatPeoplePoints::OnGreatPersonCreated(GameCore::Unit::Instance * greatPerson,
                                              GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int) {
    GreatPersonEarnedBoostList aList = GetGreatPersonEarnedBoosts(greatPerson->GetGreatPerson().GetClass());
    for (auto & kBoost : aList) {
        if (kBoost.m_bOtherPlayers && greatPerson->GetOwner() == m_pPlayer->GetID()) continue;
        if (!kBoost.m_bOtherPlayers && greatPerson->GetOwner() != m_pPlayer->GetID()) continue;
        if (kBoost.m_bTechBoost)
            m_pPlayer->EditTechs().GrantRandomBoostGoodyHut(1, GameCore::BOOST_SOURCE_WONDER);
        else
            m_pPlayer->EditCulture().GrantRandomBoostGoodyHut(1, GameCore::BOOST_SOURCE_WONDER);
    }
}

// Linux XP2 RVA 0x2b13610
GreatPersonEarnedBoostList GreatPeoplePoints::GetGreatPersonEarnedBoosts(GameCore::GreatPersonClassTypes eGPClass) const {
    GreatPersonEarnedBoostList aReturnList;
    const auto & boosts = m_aGreatPersonBoostList.get();
    GreatPersonEarnedBoostList::const_iterator it = boosts.begin();
    for (; it != boosts.end(); ++it)
        if (it->m_eGreatPersonClass == eGPClass) aReturnList.push_back(*it);
    return aReturnList;
}

// Linux XP2 RVA 0x2b136c0
void GreatPeoplePoints::RemoveGreatPersonEarnedBoost(GameCore::GreatPersonClassTypes eGPClass,
                                                      bool bTechBoost, bool bOtherPlayers) {
    const auto newEnd = std::remove_if(m_aGreatPersonBoostList.edit().begin(), m_aGreatPersonBoostList.edit().end(),
        [eGPClass, bTechBoost, bOtherPlayers](const GreatPersonEarnedBoost & boost) {
            return boost.m_eGreatPersonClass == eGPClass && boost.m_bTechBoost == bTechBoost &&
                   boost.m_bOtherPlayers == bOtherPlayers;
        });
    m_aGreatPersonBoostList.edit().erase(newEnd, m_aGreatPersonBoostList.edit().end());
}

// Linux XP2 RVA 0x2b137e0
void GreatPeoplePoints::SetGreatPersonClassNoPoints(GameCore::GreatPersonClassTypes eGPClass, bool bNoPoints) {
    if (eGPClass == static_cast<GameCore::GreatPersonClassTypes>(-1)) return;
    auto & classes = m_aGreatPersonClassNoPoints.edit();
    if (bNoPoints) {
        classes.push_back(eGPClass);
        return;
    }
    for (auto it = classes.begin(); it != m_aGreatPersonClassNoPoints.edit().end(); ++it) {
        if (*it == eGPClass) {
            m_aGreatPersonClassNoPoints.edit().erase(it);
            return;
        }
    }
}

// Linux XP2 RVA 0x29d3be0
int GreatPeoplePoints::GetFreeGreatPersonPoints() const {
    return m_iFreeGreatPersonPoints.get();
}

// Linux XP2 RVA 0x2b12830
int GreatPeoplePoints::GetPointsRefundPercent() const {
    return m_iPointsRefundPercent.get();
}

// Linux XP2 RVA 0x20a10a0
GameCore::FixedPoint GreatPeoplePoints::GetPointsEarnedThisTurn(GameCore::GreatPersonClassTypes eClass) const {
    return m_axPointsEarnedThisTurn.get().at(static_cast<size_t>(eClass));
}

// Linux XP2 RVA 0x2b13690
void GreatPeoplePoints::AddGreatPersonEarnedBoost(GameCore::GreatPersonClassTypes eGPClass, bool bTechBoost, bool bOtherPlayers) {
    const GreatPersonEarnedBoost entry{eGPClass, bTechBoost, bOtherPlayers};
    m_aGreatPersonBoostList.edit().push_back(entry);
}

// Linux XP2 RVA 0x2b11c10
bool GreatPeoplePoints::CanEarnPoints() const {
    if (!(m_pPlayer != nullptr)) return false;
    if (!GetPlayer().IsAlive()) return false;
    const auto* level = Definitions::GetCivilizationLevelDefinitions().Find(
        static_cast<uint>(GetPlayer().GetLevel()));
    return level && level->IsCanEarnGreatPeople();
}

// Linux XP2 RVA 0x2b127d0
void GreatPeoplePoints::ChangeFreeGreatPersonPoints(int iChange) {
    m_iFreeGreatPersonPoints = m_iFreeGreatPersonPoints.get() + iChange;
    Reporting::Event::Type event(0x884c48ceu);
    const int playerId = static_cast<int>(GetPlayer().GetID());
    Reporting::Event::Send(event, playerId);
}

// Linux XP2 RVA 0x2b12840
void GreatPeoplePoints::ChangePointsRefundPercent(int iChange) {
    m_iPointsRefundPercent = m_iPointsRefundPercent.get() + iChange;
    if (m_iPointsRefundPercent.get() > 100) m_iPointsRefundPercent = 100;
    if (m_iPointsRefundPercent.get() < 0) m_iPointsRefundPercent = 0;
}

// Linux XP2 RVA 0x2b11a80
void GreatPeoplePoints::Uninitialize() {
    m_axPointsTotal.edit().clear();
    m_axPointsEarnedThisTurn.edit().clear();
    m_axBonusPointsPerTurn.edit().clear();
    m_aiBonusPointsPerTurnPercent.edit().clear();
    m_aiPatronageDiscountPercent.edit().clear();
    m_axYieldModifierPerEarnedGreatPerson.edit().clear();
    m_aYieldChangePerEarnedGreatPersonClass.edit().clear();
    m_syncArchive.SetID(UINT32_MAX);
}

// Linux XP2 RVA 0x2b11850
void GreatPeoplePoints::Reset() {
    m_iFreeGreatPersonPoints = 0;
    m_iPointsRefundPercent = 0;
    m_bNoPatronageFaith = false;
    m_bNoPatronageGold = false;
    m_axPointsTotal.edit().clear();
    m_axBonusPointsPerTurn.edit().clear();
    m_aiBonusPointsPerTurnPercent.edit().clear();
    m_aiPatronageDiscountPercent.edit().clear();
    m_axYieldModifierPerEarnedGreatPerson.edit().clear();

    const auto classes = Definitions::GetGreatPersonClassDefinitions().GetCount();
    m_axPointsTotal.edit().resize(classes, FixedPoint(0));
    m_axPointsEarnedThisTurn.edit().assign(classes, FixedPoint(0));
    m_axBonusPointsPerTurn.edit().resize(classes, FixedPoint(0));
    m_aiBonusPointsPerTurnPercent.edit().resize(classes, 0);
    const auto yields = Definitions::GetYieldDefinitions().GetCount();
    m_aiPatronageDiscountPercent.edit().resize(yields, 0);
    m_axYieldModifierPerEarnedGreatPerson.edit().resize(yields, FixedPoint(0));
    m_aYieldChangePerEarnedGreatPersonClass.edit().clear();
    m_aGreatPersonBoostList.edit().clear();
    m_aGreatPersonClassNoPoints.edit().clear();
}

// Linux XP2 RVA 0x2b11b20
void GreatPeoplePoints::DoTurn() {
    if (!CanEarnPoints()) return;
    for (const auto* row : Definitions::GetGreatPersonClassDefinitions()) {
        const auto type = GreatPersonClassTypes(row->GetCollectionIndex());
        const auto points = CalculatePointsPerTurn(type);
        m_axPointsEarnedThisTurn.edit()[static_cast<size_t>(type)] = points;
        if (points != FixedPoint(0)) ChangePointsTotal(type, points);
    }
}

} // namespace GameCore::Player
