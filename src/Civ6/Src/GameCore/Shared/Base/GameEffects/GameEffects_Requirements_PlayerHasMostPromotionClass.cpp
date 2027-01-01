#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasMostPromotionClass.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"

#include "CivTech/Libs/Localization/include/Localization.h"

namespace Platform {

int strcmp(const char * left, const char * right);

} // namespace Platform

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23837d0
const char* PlayerHasMostPromotionClass::GetTypeName() {
    return "REQUIREMENT_PLAYER_HAS_MOST_PROMOTION_CLASS";
}

// Linux XP2 RVA 0x23837e0
void PlayerHasMostPromotionClass::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23837f0
void PlayerHasMostPromotionClass::PushTextArguments(LocalizedString& str) const {
    const auto& subject = GetSubject();
    const auto* context = subject->QueryInterface<IGameInterface>();
    if (context) {
        const auto* view = subject->QueryInterface<IPlayerInterface>();
        if (!view) view = subject->QueryInterface<IPlayerInterface>();
        if (view) {
            const auto* game = context->GetGame();
            if (game) {
                int count;
                PlayerInstancePtrVec tied;
                const bool hasMost = CheckUnitCount(count, tied);
                auto state = SubRequirementState::InProgress;
                if (hasMost) state = tied.size() > 0 ? SubRequirementState::Tied : SubRequirementState::Completed;
                const char * countStatusStr = SubRequirementStateIcon(state);
                str.PushArgument(countStatusStr);
                str.NameArgument(str.GetArgumentCount(), "PromotionStatusIcon");
                str.PushArgument(count);
                str.NameArgument(str.GetArgumentCount(), "NumPromotionClass");
                bool nukeWar = false;
                for (const auto* player : game->GetPlayerManager().GetAliveMajors()) {
                    if (player->GetStats().GetWMDCityHits() > 0) {
                        nukeWar = true;
                        break;
                    }
                }
                const SubRequirementState nuclearWarStatus = nukeWar ? SubRequirementState::Failed : SubRequirementState::Completed;
                const char * nuclearWarStr = SubRequirementStateIcon(nuclearWarStatus);
                str.PushArgument(nuclearWarStr);
                str.NameArgument(str.GetArgumentCount(), "NoNukeWarStatusIcon");
            }
        }
    }
}

// Linux XP2 RVA 0x2383b20
bool PlayerHasMostPromotionClass::OnInitialize(
    const GameEffects::RequirementParameters & parameters) {
    const GameEffects::ArgumentProcessor arguments(parameters);
    m_promotionClass = arguments.GetStringValue("PromotionClass", "");
    auto& signals1 = parameters.GameEffects.GetSignals();
    m_OnGameTurnIncrementedEventHandle = signals1.OnGameTurnStarted.Subscribe(
        // Linux XP2 RVA 0x2403410
        [this](const int &) { OnGameTurnStarted(); });
    auto& signals2 = parameters.GameEffects.GetSignals();
    m_OnUnitCreatedEventHandle = signals2.OnUnitCreated.Subscribe(
        // Linux XP2 RVA 0x24034f0
        [this](GameCore::Unit::Instance * unit, const GameCore::City::Instance *) {
            OnUnitCreatedOrDestroyed(unit);
        });
    auto& signals3 = parameters.GameEffects.GetSignals();
    m_OnUnitDestroyedEventHandle = signals3.OnUnitDestroyed.Subscribe(
        // Linux XP2 RVA 0x24035d0
        [this](GameCore::Unit::Instance * unit) { OnUnitCreatedOrDestroyed(unit); });
    return true;
}

// Linux XP2 RVA 0x2383df0
// Linux XP2 RVA 0x2383ec0
PlayerHasMostPromotionClass::~PlayerHasMostPromotionClass() {
    m_OnGameTurnIncrementedEventHandle.Unsubscribe();
    m_OnUnitCreatedEventHandle.Unsubscribe();
    m_OnUnitDestroyedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2383ee0
RequirementState PlayerHasMostPromotionClass::Test() {
    const auto* context = GetContext()->QueryInterface<IGameInterface>();
    if (context) {
        const auto& object = GetSubject();
        const auto* subject = object->QueryInterface<IPlayerInterface>();
        if (!subject) subject = object->QueryInterface<IPlayerInterface>();
        if (subject) {
            if (context->GetGame()) {
                const auto* player = subject->GetPlayer();
                const auto id = player->GetID();
                int count;
                PlayerInstancePtrVec tied;
                if (!CheckUnitCount(count, tied)) return RequirementState::NotMet;
                if (tied.size() == 0) return RequirementState::Met;
                const int score = player->GetScore();
                for (auto it = tied.begin(); it != tied.end();) {
                    const int other = (*it)->GetScore();
                    if (other > score) return RequirementState::NotMet;
                    if (other < score) it = tied.erase(it);
                    else ++it;
                }
                if (tied.size() == 0) return RequirementState::Met;
                for (auto it = tied.begin(); it != tied.end(); ++it) {
                    if ((*it)->GetID() < id) return RequirementState::NotMet;
                }
                return RequirementState::Met;
            }
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23839b0
bool PlayerHasMostPromotionClass::CheckUnitCount(
    int & subjectCount, GameEffects::Requirements::PlayerInstancePtrVec & tiedPlayers) const {
    const auto * context = GetContext()->QueryInterface<GameEffects::IGameInterface>();
    if (context) {
        const auto & subject = GetSubject();
        const auto * playerInterface = subject->QueryInterface<GameEffects::IPlayerInterface>();
        if (!playerInterface) playerInterface = subject->QueryInterface<GameEffects::IPlayerInterface>();
        if (playerInterface) {
            if (const auto * game = context->GetGame()) {
                const auto * player = playerInterface->GetPlayer();
                const auto playerID = player->GetID();
                subjectCount = player->GetUnits().GetNumUnitsOfPromotionClass(m_promotionClass.c_str());
                const auto & aliveMajors = game->GetPlayerManager().GetAliveMajors();
                auto it = aliveMajors.begin();
                const auto end = aliveMajors.end();
                for (; it != end; ++it) {
                    if ((*it)->GetID() != playerID) {
                        const int count = (*it)->GetUnits().GetNumUnitsOfPromotionClass(m_promotionClass.c_str());
                        if (count > subjectCount) return false;
                        if (count == subjectCount) tiedPlayers.push_back(*it);
                    }
                }
                return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2384090
void PlayerHasMostPromotionClass::OnGameTurnStarted() { Invalidate(); }

// Linux XP2 RVA 0x23840a0
void PlayerHasMostPromotionClass::OnUnitCreatedOrDestroyed(GameCore::Unit::Instance * unit) {
    const auto * promotionClass = unit->GetDefinition()->GetPromotionClass();
    if (promotionClass && Platform::strcmp(promotionClass, m_promotionClass.c_str()) == 0)
        Invalidate();
}

} // namespace GameEffects::Requirements

namespace {

GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasMostPromotionClass>> autoregPlayerHasMostPromotionClass;

} // namespace
