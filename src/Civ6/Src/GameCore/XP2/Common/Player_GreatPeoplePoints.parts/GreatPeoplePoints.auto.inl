#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Bonuses.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_CitizenGreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_GreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_GreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Reconstruction/inc/AutoVariableBodies.hpp"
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
