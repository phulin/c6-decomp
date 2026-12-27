#pragma once
#include "GameCore/Player/Espionage.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Player/OffMapSpy.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/IInstanceComponentID.inl"
#include "c6elems.hpp"
#include "GameCore/Player/CityWarWeariness.hpp"
#include "GameCore/Player/MessageData.hpp"
#include "GameCore/Unit/Sight/PlotEntry.hpp"
#include "GameCore/Definition/UnitTypeHash.inl"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "GameCore/ParentPtr.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/PlotCoordOperations.inl"
#include "FixedPointT.inl"
#include "Types/Vector.inl"
#include "AutoVariable/Functions.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/List.hpp"
#include "GameCore/Player/OffMapSpyList.hpp"
#include "GameCore/Player/NameManager.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/InitializationParameters.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/SpyListeningPost.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "Localization/Functions.hpp"
namespace GameCore::Player {
inline int Espionage::GetNumSpiesOffMap() const {
    return m_OffMapSpies.get().size();
}
}
namespace GameCore::Player {
inline void Espionage::ChangeGlobalOffenseBonus(int iDelta) {
    m_iGlobalOffenseBonus = m_iGlobalOffenseBonus.get() + iDelta;
}
}
namespace GameCore::Player {
inline void Espionage::ChangeGlobalDefenseBonus(int iDelta) {
    m_iGlobalDefenseBonus = m_iGlobalDefenseBonus.get() + iDelta;
}
}
namespace GameCore::Player {
inline void Espionage::ChangeExtraStealTechBoosts(int iDelta) {
    m_iExtraStealTechBoosts = m_iExtraStealTechBoosts.get() + iDelta;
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
inline void Espionage::AddCounterSpyYieldAwardPerLevel(GameCore::YieldTypes eYield, int iAmount,
                                                 int iPerXAmount) {
    const CounterSpyYieldAward entry{eYield, iAmount, iPerXAmount};
    m_aCounterSpyYieldAward.edit().push_back(entry);
}
}
namespace GameCore::Player {
inline void Espionage::OnSpySuccessful(GameCore::PlayerTypes ePlayer, GameCore::City::Instance * pkCity, bool) {
    if (ePlayer == static_cast<GameCore::PlayerTypes>(-1) || ePlayer != GetPlayer().GetID() || !pkCity) return;
    const auto & yields = m_aTargetCitySpyYieldPercent.get();
    for (const GameCore::Player::TargetCitySpyYieldPercent & entry : yields) {
        const GameCore::FixedPoint base = pkCity->GetYield(entry.m_eYieldType);
        const GameCore::FixedPoint amount =
            base.ScaleByPercentage(GameCore::FixedPoint(entry.m_iPercent), nullptr);
        EditPlayer().GrantYield(entry.m_eYieldType, amount);
    }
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
inline GameCore::FixedPoint Espionage::GetCounterSpyYieldAwardPerLevel(GameCore::YieldTypes eYield) const {
    const GameCore::YieldTypes yield = GameCore::Types::GetIndex(eYield);
    GameCore::FixedPoint result(0);
    for (auto it = m_aCounterSpyYieldAward.get().begin();
         it != m_aCounterSpyYieldAward.get().end(); ++it) {
        if (it->m_eYieldType != yield || it->m_iPerXLevel <= 0) continue;
        result += GameCore::FixedPoint(it->m_iAmount) / GameCore::FixedPoint(it->m_iPerXLevel);
    }
    return result;
}
}
