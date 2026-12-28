#pragma once
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
namespace GameCore::Player {
inline const GameCore::Player::Instance & GreatPeoplePoints::GetPlayer() const {
    return *m_pPlayer;
}
}
namespace GameCore::Player {
inline void GreatPeoplePoints::ChangeYieldModifierPerEarnedGreatPerson(GameCore::YieldTypes eYield, GameCore::FixedPoint xChange) {
    SetYieldModifierPerEarnedGreatPerson(eYield, GetYieldModifierPerEarnedGreatPerson(eYield) + xChange);
}
}
namespace GameCore::Player {
inline int GreatPeoplePoints::GetFreeGreatPersonPoints() const {
    return m_iFreeGreatPersonPoints.get();
}
}
namespace GameCore::Player {
inline GameCore::FixedPoint GreatPeoplePoints::GetPointsEarnedThisTurn(GameCore::GreatPersonClassTypes eClass) const {
    return m_axPointsEarnedThisTurn.get().at(static_cast<size_t>(eClass));
}
}
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Resolution.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Player/YieldChangePerEarnedGreatPersonClassOnResourceTypeArray.hpp"
#include "c6elems.hpp"
#include "GameCore/AI/CityPlotReservationInfo.hpp"
#include "GameCore/Player/GovernmentSlot.hpp"
#include "GameCore/Player/GovernmentSlotReplacement.hpp"
#include "GameCore/Player/GovernmentTypeSlotModifier.hpp"
#include "GameCore/Unit/Sight/PlotEntry.hpp"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "GameCore/ParentPtr.inl"
#include "GameCore/Definition/AiScoutUse.hpp"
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
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/CultureAccess.inl"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Unit/GreatPerson.hpp"
#include "GameCore/Unit/IInstance.hpp"
#include "AutoVariableBodies.hpp"
namespace GameCore::Player {
inline GameCore::Player::Instance & GreatPeoplePoints::EditPlayer() {
    return *m_pPlayer;
}
}
namespace GameCore::Player {
inline GameCore::FixedPoint GreatPeoplePoints::GetBonusPointsPerTurn(GameCore::GreatPersonClassTypes eClass) const {
    const int index = static_cast<int>(eClass);
    if (index < 0 || index >= static_cast<int>(m_axBonusPointsPerTurn.get().size())) return GameCore::FixedPoint(0);
    return m_axBonusPointsPerTurn.get()[static_cast<uint>(index)];
}
}
namespace GameCore::Player {
inline int GreatPeoplePoints::GetBonusPointsPerTurnPercent(GameCore::GreatPersonClassTypes eClass) const {
    const int index = static_cast<int>(eClass);
    if (index < 0 || index >= static_cast<int>(m_axBonusPointsPerTurn.get().size())) return 0;
    return m_aiBonusPointsPerTurnPercent.get()[static_cast<uint>(index)] +
           Bonuses::Get(GetPlayer()).GetTotalBonus(GameCore::GovernmentBonusTypes::GOVERNMENTBONUS_GREAT_PEOPLE);
}
}
namespace GameCore::Player {
inline void GreatPeoplePoints::ChangeChangeYieldChangePerEarnedGreatPersonClassOnResource(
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
}
namespace GameCore::Player {
inline int GreatPeoplePoints::GetYieldChangePerEarnedGreatPersonClassOnResource(
    GameCore::YieldTypes eYield, GameCore::GreatPersonClassTypes eClass, GameCore::ResourceTypes eResource) const {
    int iReturnValue = 0;
    for (const auto & kYieldChangePerEarned : m_aYieldChangePerEarnedGreatPersonClass.get())
        if (kYieldChangePerEarned.m_eYield == eYield && kYieldChangePerEarned.m_eGreatPersonClass == eClass &&
            kYieldChangePerEarned.m_eResource == eResource)
            iReturnValue += kYieldChangePerEarned.m_iAmount;
    return iReturnValue;
}
}
namespace GameCore::Player {
inline int GreatPeoplePoints::CalculateYieldChangePerEarnedGreatPersonClassOnResource(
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
}
namespace GameCore::Player {
inline void GreatPeoplePoints::OnProjectAdvanced(GameCore::ProjectTypes eProject, GameCore::IDType cityID) {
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
}
namespace GameCore::Player {
inline GreatPersonEarnedBoostList GreatPeoplePoints::GetGreatPersonEarnedBoosts(GameCore::GreatPersonClassTypes eGPClass) const {
    GreatPersonEarnedBoostList aReturnList;
    const auto & boosts = m_aGreatPersonBoostList.get();
    GreatPersonEarnedBoostList::const_iterator it = boosts.begin();
    for (; it != boosts.end(); ++it)
        if (it->m_eGreatPersonClass == eGPClass) aReturnList.push_back(*it);
    return aReturnList;
}
}
