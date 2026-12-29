#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b25010
inline const GameCore::Player::Instance & Influence::GetPlayer() const {
    return *m_pPlayer;
}

// Linux XP2 RVA 0x2b25870
inline GameCore::Player::Instance & Influence::EditPlayer() {
    return *m_pPlayer;
}

} // namespace GameCore::Player

#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Bonuses.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
namespace GameCore::Player {
inline int Influence::GetTokensToGive() const {
    return m_iTokensToGive.get();
}
}
namespace GameCore::Player {
inline int Influence::GetTokensPerThreshold() const {
    return m_iTokensPerThreshold.get();
}
}
namespace GameCore::Player {
inline int Influence::GetDuplicateTokensWhenSameReligion() const {
    return m_iDuplicateTokensWhenSameReligion.get();
}
}
namespace GameCore::Player {
inline int Influence::GetPointsThreshold() const {
    return m_iPointsThreshold.get();
}
}
namespace GameCore::Player {
inline void Influence::ChangeDuplicateFirstTokens(int change) {
    SetDuplicateFirstTokens(GetDuplicateFirstTokens() + change);
}
}
namespace GameCore::Player {
inline void Influence::ChangeDuplicateTokensWhenRivalGovernment(int change) {
    SetDuplicateTokensWhenRivalGovernment(GetDuplicateTokensWhenRivalGovernment() + change);
}
}
namespace GameCore::Player {
inline void Influence::ChangeDuplicateTokensWhenTradeRouteTo(int change) {
    SetDuplicateTokensWhenTradeRouteTo(GetDuplicateTokensWhenTradeRouteTo() + change);
}
}
namespace GameCore::Player {
inline void Influence::ChangeTokensOnFirstToMeet(int change) {
    SetTokensOnFirstToMeet(GetTokensOnFirstToMeet() + change);
}
}
namespace GameCore::Player {
inline void Influence::ChangeTokensOnTradeRouteStarted(int change) {
    SetTokensOnTradeRouteStarted(GetTokensOnTradeRouteStarted() + change);
}
}
namespace GameCore::Player {
inline void Influence::ChangeTokensToGive(int change) {
    SetTokensToGive(GetTokensToGive() + change);
}
}
namespace GameCore::Player {
inline void Influence::SetNotEarningPoints(bool bNewValue) {
    m_bNotEarningPoints = bNewValue;
}
}
namespace GameCore::Player {
inline void Influence::ChangeDuplicateTokensWhenSameReligion(int change) {
    SetDuplicateTokensWhenSameReligion(GetDuplicateTokensWhenSameReligion() + change);
}
}
namespace GameCore::Player {
inline GameCore::FixedPoint Influence::GetPointsEarned() const {
    return m_xPointsEarned.get();
}
}
namespace GameCore::Player {
inline void Influence::SetTokensOnTradeRouteStarted(int value) {
    if (CanGiveInfluence()) {
        if (value < 0) value = 0;
        m_iTokensOnTradeRouteStarted = value;
    }
}
}
inline int GameCore::Player::Influence::GetSuzerainChangedCount() const { return m_iSuzerainChangedCount.get(); }
namespace GameCore::Player {
inline bool Influence::HasLevyActive() const {
    return GetLevyTurnCounter() >= 0;
}
}
namespace GameCore::Player {
inline void Influence::ChangeYieldPerGivenToken(YieldTypes yield, FixedPoint change) {
    SetYieldPerGivenToken(yield, GetYieldPerGivenToken(yield) + change);
}
}
namespace GameCore::Player {
inline void Influence::ChangeYieldPerTributary(YieldTypes yield, FixedPoint change) {
    SetYieldPerTributary(yield, GetYieldPerTributary(yield) + change);
}
}
namespace GameCore::Player {
inline void Influence::ChangeYieldModifierPerTributary(YieldTypes yield, FixedPoint change) {
    SetYieldModifierPerTributary(yield, GetYieldModifierPerTributary(yield) + change);
}
}
namespace GameCore::Player {
inline void Influence::SetPointsThreshold(int value) {
    if (value < 0) value = 0;
    m_iPointsThreshold = value;
    Reporting::Event::Send(0xd35e571du, int(GetPlayer().GetID()));
}
}
namespace GameCore::Player {
inline void Influence::SetTokensPerThreshold(int value) {
    if (value < 0) value = 0;
    m_iTokensPerThreshold = value;
    Reporting::Event::Send(0xd35e571du, int(GetPlayer().GetID()));
}
}
namespace GameCore::Player {
inline void Influence::GrantPlayerSuzerainship(PlayerTypes fromPlayer) {
    auto * sender = Manager::GetInstance().EditValidPlayer(fromPlayer);
    if (!sender) return;
    sender->EditDiplomacy().MakePeaceWith(GetPlayer().GetID(), true);
    int minimumTokensRequired = Context::Globals::GetParameters()->INFLUENCE_TOKENS_MINIMUM_FOR_SUZERAIN();
    const int mostTokensReceived = GetMostTokensReceived();
    const int tokensRequired = minimumTokensRequired > mostTokensReceived
        ? minimumTokensRequired : mostTokensReceived + 1;
    if (!CanReceiveInfluence() ||
        !Context::Globals::GetPlayer(fromPlayer).GetInfluence().CanGiveTokensToAnyPlayer()) return;
    SetTokensReceived(fromPlayer, tokensRequired);
}
}
namespace GameCore::Player {
inline int Influence::GetDuplicateFirstTokens() const {
    return m_iDuplicateFirstTokens.get();
}
}
namespace GameCore::Player {
inline int Influence::GetDuplicateTokensWhenRivalGovernment() const {
    return m_iDuplicateTokensWhenRivalGovernment.get();
}
}
namespace GameCore::Player {
inline int Influence::GetDuplicateTokensWhenTradeRouteTo() const {
    return m_iDuplicateTokensWhenTradeRouteTo.get();
}
}
namespace GameCore::Player {
inline int Influence::GetTokensOnFirstToMeet() const {
    return m_iTokensOnFirstToMeet.get();
}
}
namespace GameCore::Player {
inline int Influence::GetTokensOnTradeRouteStarted() const {
    return m_iTokensOnTradeRouteStarted.get();
}
}
namespace GameCore::Player {
inline void Influence::ChangePointsThreshold(int change) {
    SetPointsThreshold(GetPointsThreshold() + change);
}
}
namespace GameCore::Player {
inline void Influence::ChangeTokensPerThreshold(int change) {
    SetTokensPerThreshold(GetTokensPerThreshold() + change);
}
}
namespace GameCore::Player {
inline void Influence::ChangeBasePointsPerTurn(FixedPoint change) {
    SetBasePointsPerTurn(m_xBasePointsPerTurn.get() + change);
}
}
namespace GameCore::Player {
inline void Influence::ChangePointsEarned(FixedPoint change) {
    SetPointsEarned(GetPointsEarned() + change);
}
}
namespace GameCore::Player {
inline void Influence::ManageIndividualLevies() {
    eastl::vector<GameCore::Player::UnitID, eastl::allocator> unitsToReturn;
    for (const auto & unit : GetPlayer().GetUnits().GetList()) {
        if (unit.IsLevied() && !unit.IsDelayedDeath() && unit.GetOriginalOwner() != unit.GetOwner()) {
            const auto * pLevyTurn = unit.GetDynamicProperties().FindVariant(0xa61b2d8cu);
            const auto * pLevyDuration = unit.GetDynamicProperties().FindVariant(0x22d3a66au);
            if (pLevyTurn && pLevyDuration &&
                static_cast<int>(*pLevyTurn) + static_cast<int>(*pLevyDuration) <=
                    Context::Globals::GetGame()->GetCurrentGameTurn())
                unitsToReturn.push_back(unit.GetComponentID());
        }
    }
    for (GameCore::Player::UnitID id : unitsToReturn) {
        if (auto * unit = Unit::CManager::EditUnit(id)) {
            if (Context::Globals::IsPlayerAlive(unit->GetOriginalOwner()))
                Unit::Manager::Edit().ChangeOwner(unit, unit->GetOriginalOwner(), false, true, nullptr);
            else
                Unit::Manager::Edit().Kill(unit, true, PlayerTypes::NO_PLAYER);
        }
    }
    Reporting::Event::Send(0xf2f69b23u, int(GetPlayer().GetID()));
}
}
