#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
namespace GameCore::Emergency {
inline void Manager::CheckBackstabStart(Player::Instance * pTarget, Player::Instance * pDefender,
        const Definition::EmergencyAllianceReference & kEmergency, WarTypes eWar) {
    if (!pTarget) return;
    if (!pDefender) return;
    switch (eWar) {
    case static_cast<WarTypes>(0xfb189687):
    case static_cast<WarTypes>(0x1f4de45):
    case static_cast<WarTypes>(0x114b1c94):
        return;
    default:
        break;
    }
    const PlayerTypes target = pTarget->GetID();
    StartEmergency(target, kEmergency, [pDefender](Instance * emergency) {
        emergency->m_Data.resize(1);
        emergency->m_Data[0] = static_cast<uint>(pDefender->GetID());
        emergency->m_DataType = static_cast<Instance::DataTypes>(1);
        emergency->m_sStringData.resize(3);
        emergency->m_sStringData[0] = "";
        emergency->m_sStringData[1] = "";
        emergency->m_sStringData[2] = pDefender->GetName();
    });
}
}
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAlliance.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyScoreSource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyBuff.parts/EmergencyBuff.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyReward.parts/EmergencyReward.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.parts/EmergencyAlliance_XP2.inl"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.parts/EmergencyReference.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/InstanceData.inl"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.parts/Type.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
namespace GameCore::Emergency {
inline const Game::Instance * Manager::GetParent() const {
    return static_cast<Game::Instance*>(m_pkParent);
}
}
namespace GameCore::Emergency {
inline Game::Instance * Manager::EditParent() {
    return static_cast<Game::Instance*>(m_pkParent);
}
}
namespace GameCore::Emergency {
inline void Manager::PlayerGlancedAtEmergency(PlayerTypes playerID, Instance * pEmergency) {
    if (pEmergency) pEmergency->SetPlayerExamined(playerID, true);
}
}
namespace GameCore::Emergency {
inline void Manager::CheckSettlementAllianceStart(const City::Instance * city, bool,
        const Definition::EmergencyAllianceReference & kEmergency) {
    if (!city || !city->GetPlot()) return;
    StartEmergency(static_cast<PlayerTypes>(-1), kEmergency, [city](Instance * emergency) {
        emergency->m_Data.resize(1);
        emergency->m_Data[0] = city->GetPlot()->GetIndex();
        emergency->m_DataType = static_cast<Instance::DataTypes>(0);
    });
}
}
namespace GameCore::Emergency {
inline void Manager::CheckSpyingStart(const Player::Instance * pTarget, const Player::Instance * pDefender,
        const Definition::EmergencyAllianceReference & kEmergency) {
    if (!pTarget || !pDefender) return;
    const PlayerTypes target = pTarget->GetID();
    StartEmergency(target, kEmergency, [](Instance * emergency) {
        emergency->m_Data.resize(0);
        emergency->m_DataType = static_cast<Instance::DataTypes>(-1);
    });
}
}
namespace GameCore::Emergency {
inline void Manager::CheckNuclearStart(const Player::Instance * pTarget, const PlotCoord &,
        const Definition::EmergencyAllianceReference & kEmergency) {
    if (!pTarget) return;
    const PlayerTypes target = pTarget->GetID();
    StartEmergency(target, kEmergency, [](Instance * emergency) {
        emergency->m_Data.resize(0);
        emergency->m_DataType = static_cast<Instance::DataTypes>(-1);
    });
}
}
namespace GameCore::Emergency {
inline void Manager::CheckInjectionStart(const Definition::EmergencyAllianceReference & kEmergency) {
    StartEmergency(static_cast<PlayerTypes>(-1), kEmergency, [](Instance * emergency) {
        emergency->m_Data.resize(0);
        emergency->m_DataType = static_cast<Instance::DataTypes>(-1);
    });
}
}
namespace GameCore::Emergency {
inline void Manager::CheckMilitaryAllianceGoal(PlayerTypes eTarget, const City::Instance * city,
        const Definition::EmergencyAllianceReference & kEmergency) {
    if (!city) return;
    ApplyFunctionToMatchingEmergencies(kEmergency, [eTarget, city](Instance * emergency) {
        if (emergency->eTarget != eTarget) return;
        uint i = 0;
        for (auto data = emergency->GetData(static_cast<Instance::DataTypes>(0));
                data != emergency->GetDataEnd(); ++data, ++i)
            if (city->GetPlot()->GetIndex() == *data) emergency->m_Success[i] = true;
    });
}
}
namespace GameCore::Emergency {
inline void Manager::CheckCityStateGoal(const City::Instance * city,
        const Definition::EmergencyAllianceReference & kEmergency) {
    if (!city) return;
    ApplyFunctionToMatchingEmergencies(kEmergency, [city](Instance * emergency) {
        uint i = 0;
        for (auto data = emergency->GetData(static_cast<Instance::DataTypes>(0));
                data != emergency->GetDataEnd(); ++data, ++i)
            if (city->GetPlot()->GetIndex() == *data) emergency->m_Success[i] = true;
    });
}
}
namespace GameCore::Emergency {
inline void Manager::CheckReligiousGoal(const City::Instance * city, ReligionTypes rOld, ReligionTypes rNew,
        const Definition::EmergencyAllianceReference & kEmergency) {
    if (!city) return;
    ApplyFunctionToMatchingEmergencies(kEmergency, [city, rOld, rNew, this](Instance * emergency) {
        const auto religion = GetParent()->GetPlayer(emergency->eTarget).GetReligion().GetReligionTypeCreated();
        if (rOld != religion) return;
        uint i = 0;
        for (auto data = emergency->GetData(static_cast<Instance::DataTypes>(0));
                data != emergency->GetDataEnd(); ++data, ++i)
            if (city->GetPlot()->GetIndex() == *data && rNew != religion)
                emergency->m_Success[i] = true;
    });
}
}
namespace GameCore::Emergency {
inline void Manager::CheckNewReligiousGoal(const Definition::EmergencyAllianceReference & kEmergency, uint iTurn) {
    ApplyFunctionToMatchingEmergencies(kEmergency, [this, iTurn](Instance * pEmergency) {
        const auto rTargetReligion = GetParent()->GetPlayer(pEmergency->eTarget)
            .GetReligion().GetReligionTypeCreated();
        if (static_cast<int>(iTurn) <= pEmergency->GetStartingTurn() + 1) return;
        uint i = 0;
        const uint * pCityPlotIndex = pEmergency->GetData(Instance::CITY_ID);
        for (; pCityPlotIndex != pEmergency->GetDataEnd(); ++pCityPlotIndex, ++i) {
            if (pEmergency->m_Success[i]) continue;
            const auto * pTargetCity = City::CManager::GetCityAt(*pCityPlotIndex);
            if (pTargetCity && pTargetCity->GetReligion().GetMajorityReligion() != rTargetReligion) {
                pEmergency->m_Success[i] = true;
            } else if (pEmergency->GetNumGoals() - i > pEmergency->GetTurnsRemaining()) {
                pEmergency->bForceTargetWin = true;
            }
            break;
        }
    });
}
}
namespace GameCore::Emergency {
inline void Manager::ScoreOnSacrificedUnit(const Unit::Instance * pUnit,
        const Definition::EmergencyScoreSourceReference & kScoreSource) {
    ChangePlayerScore(pUnit->GetOwner(), static_cast<EmergencyTypes>(kScoreSource->GetEmergencyTypeHash()),
        pUnit->GetCombat(true) * kScoreSource->GetScoreAmount());
}
}
namespace GameCore::Emergency {
inline Instance * Manager::EditEmergency(PlayerTypes eTarget, EmergencyTypes eEmergencyType, int iStartingTurn) {
    for (auto& entry : m_Emergencies)
        if (entry.eTarget == eTarget && (int(eEmergencyType) == -1 || entry.eEmergencyType == eEmergencyType) &&
            entry.iStartingTurn == iStartingTurn) return &entry;
    return nullptr;
}
}
