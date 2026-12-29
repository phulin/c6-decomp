#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/OffMapSpy.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceComponentID.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Espionage/Functions.hpp"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/InitializationParameters.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyListeningPost.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
namespace GameCore::Player {
inline int Espionage::GetNumSpiesOffMap() const {
    return m_OffMapSpies.get().size();
}
}
namespace GameCore::Player {
inline void Espionage::ChangeGlobalOffenseBonus(int iDelta) {
    m_iGlobalOffenseBonus += iDelta;
}
}
namespace GameCore::Player {
inline void Espionage::ChangeGlobalDefenseBonus(int iDelta) {
    m_iGlobalDefenseBonus += iDelta;
}
}
namespace GameCore::Player {
inline void Espionage::ChangeExtraStealTechBoosts(int iDelta) {
    m_iExtraStealTechBoosts += iDelta;
}
}
namespace GameCore::Player {
inline int Espionage::GetGlobalOffenseBonus() const {
    return m_iGlobalOffenseBonus.get();
}
}
namespace GameCore::Player {
inline int Espionage::GetGlobalDefenseBonus() const {
    return m_iGlobalDefenseBonus.get();
}
}
namespace GameCore::Player {
inline int Espionage::GetExtraStealTechBoosts() const {
    return m_iExtraStealTechBoosts.get();
}
}
namespace GameCore::Player {
inline const GameCore::Player::OffMapSpy * Espionage::GetNthOffMapSpy(int iIndex) const {
    return &m_OffMapSpies.get()[iIndex];
}
}
namespace GameCore::Player {
inline int Espionage::GetSpyCapacity() const {
    return m_iSpyCapacity.get();
}
}
namespace GameCore::Player {
inline const GameCore::Player::CapturedSpyList & Espionage::GetCapturedSpies() const {
    return m_CapturedSpies.get();
}
}
namespace GameCore::Player {
inline const GameCore::Player::CapturedSpy * Espionage::GetNthCapturedSpy(int iIndex) const {
    if (iIndex < 0 || iIndex >= GetNumSpiesCaptured()) return nullptr;
    return &m_CapturedSpies.get()[iIndex];
}
}
namespace GameCore::Player {
inline const GameCore::Player::Instance & Espionage::GetPlayer() const {
    return *m_pPlayer;
}
}
namespace GameCore::Player {
inline GameCore::Player::Instance & Espionage::EditPlayer() {
    return *m_pPlayer;
}
}
namespace GameCore::Player {
inline const GameCore::Player::MissionHistoryList & Espionage::GetMissionHistories() const {
    return m_MissionHistories.get();
}
}
namespace GameCore::Player {
inline int Espionage::GetNumSpiesCaptured() const {
    return m_CapturedSpies.get().size();
}
}
namespace GameCore::Player {
inline void Espionage::RemoveCounterSpyYieldAwardPerLevel(GameCore::YieldTypes eYield, int iAmount,
                                                    int iPerXAmount) {
    const GameCore::YieldTypes yield = GameCore::Types::GetIndex(eYield);
    eastl::vector<GameCore::Player::CounterSpyYieldAward, eastl::allocator> aTemp;
    aTemp = m_aCounterSpyYieldAward.get();
    m_aCounterSpyYieldAward.edit().clear();
    bool removed = false;
    for (auto it = aTemp.begin(); it != aTemp.end(); ++it) {
        if (!removed && (it->m_eYieldType == yield || it->m_iAmount == iAmount ||
                         it->m_iPerXLevel == iPerXAmount)) {
            removed = true;
        } else {
            m_aCounterSpyYieldAward.edit().push_back(*it);
        }
    }
}
}
namespace GameCore::Player {
inline int Espionage::GetTargetCitySpyYieldPercent(GameCore::YieldTypes eYield) const {
    if (eYield == static_cast<GameCore::YieldTypes>(-1)) return 0;
    const GameCore::YieldTypes yield = GameCore::Types::GetIndex(eYield);
    const auto & entries = m_aTargetCitySpyYieldPercent.get();
    auto it = eastl::find_if(
        entries.begin(), entries.end(), [yield](const GameCore::Player::TargetCitySpyYieldPercent & row) {
            return row.m_eYieldType == yield;
        });
    if (!it) return 0;
    if (it == entries.end()) return 0;
    return it->m_iPercent;
}
}
