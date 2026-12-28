#pragma once
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Player/Manager.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/Emergency/Instance.inl"
#include "GameCore/Game/Instance.hpp"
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
#include "GameCore/PlotCoord.hpp"
#include "String/BasicT.inl"
#include "RecycledIDContainer.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Emergency/EmergencySignal.hpp"
#include "GameCore/Definition/EmergencyAlliance.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Signals.inl"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Unit/CInstance.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Combat/CombatMemberTypes.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Diplomacy/Deal/Item/Types.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/BuildingReplace.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/DistrictReplace.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Definition/EmergencyScoreSource.hpp"
#include "GameCore/Definition/EmergencyBuff.inl"
#include "GameCore/Definition/EmergencyReward.inl"
#include "GameCore/Definition/EmergencyAlliance_XP2.inl"
#include "GameCore/Types/Functions.hpp"
#include "GameEffects/EmergencyReference.inl"
#include "GameEffects/AttachModifierResult.hpp"
#include "GameEffects/IModifier.hpp"
#include "GameEffects/IModifierDefinition.hpp"
#include "GameEffects/ModifierSystem.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/IRequirementSet.hpp"
#include "GameEffects/GameSubType.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Emergency/InstanceData.inl"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Reporting/Value.hpp"
#include "Data/TypedVariantVectorMap.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Player/ComponentID.inl"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "ASL/StdLib/Sort.inl"
#include "Platform/Memory.hpp"
#include "Types/Vector.inl"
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
