#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasMostPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "au/GameEffects/Requirements/PlayerHasMostPromotionClass.cpp.h"

namespace Platform {
int strcmp(const char * left, const char * right);
}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23837e0
void PlayerHasMostPromotionClass::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2384090
void PlayerHasMostPromotionClass::OnGameTurnStarted() { Invalidate(); }

// Linux XP2 RVA 0x2383df0
// Linux XP2 RVA 0x2383ec0
PlayerHasMostPromotionClass::~PlayerHasMostPromotionClass() {
    m_OnGameTurnIncrementedEventHandle.Unsubscribe();
    m_OnUnitCreatedEventHandle.Unsubscribe();
    m_OnUnitDestroyedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23837d0
const char* PlayerHasMostPromotionClass::GetTypeName() {
    return "REQUIREMENT_PLAYER_HAS_MOST_PROMOTION_CLASS";
}

// Linux XP2 RVA 0x23839b0
bool PlayerHasMostPromotionClass::CheckUnitCount(
    int & subjectCount, GameEffects::Requirements::PlayerInstancePtrVec & tiedPlayers) const {
    const auto * context = GetContext()->QueryInterface<GameEffects::IGameInterface>();
    if (!context) return false;
    const auto & subject = GetSubject();
    const auto * playerInterface = subject->QueryInterface<GameEffects::IPlayerInterface>();
    if (!playerInterface) playerInterface = subject->QueryInterface<GameEffects::IPlayerInterface>();
    if (!playerInterface) return false;
    const auto * game = context->GetGame();
    if (!game) return false;
    const auto * player = playerInterface->GetPlayer();
    const auto playerID = player->GetID();
    subjectCount = player->GetUnits().GetNumUnitsOfPromotionClass(m_promotionClass.c_str());
    const auto & aliveMajors = game->GetPlayerManager().GetAliveMajors();
    auto it = aliveMajors.begin();
    const auto end = aliveMajors.end();
    while (it != end) {
        if ((*it)->GetID() != playerID) {
            const int count = (*it)->GetUnits().GetNumUnitsOfPromotionClass(m_promotionClass.c_str());
            if (count > subjectCount) return false;
            if (count == subjectCount)
                tiedPlayers.push_back(static_cast<const GameCore::Player::Instance *>(*it));
        }
        ++it;
    }
    return true;
}

// Linux XP2 RVA 0x2383b20
bool PlayerHasMostPromotionClass::OnInitialize(
    const GameEffects::RequirementParameters & parameters) {
    const GameEffects::ArgumentProcessor arguments(parameters);
    m_promotionClass = arguments.GetStringValue("PromotionClass", "");
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnGameTurnIncrementedEventHandle = signals.OnGameTurnStarted.Subscribe(
        // Linux XP2 RVA 0x2403410
        [this](const int &) { OnGameTurnStarted(); });
    m_OnUnitCreatedEventHandle = signals.OnUnitCreated.Subscribe(
        // Linux XP2 RVA 0x24034f0
        [this](GameCore::Unit::Instance * unit, const GameCore::City::Instance *) {
            OnUnitCreatedOrDestroyed(unit);
        });
    m_OnUnitDestroyedEventHandle = signals.OnUnitDestroyed.Subscribe(
        // Linux XP2 RVA 0x24035d0
        [this](GameCore::Unit::Instance * unit) { OnUnitCreatedOrDestroyed(unit); });
    return true;
}

// Linux XP2 RVA 0x2383ee0
RequirementState PlayerHasMostPromotionClass::Test() {
    const auto* context = GetContext()->QueryInterface<IGameInterface>();
    if (!context) return RequirementState::NotMet;
    const auto& object = GetSubject();
    const auto* subject = object->QueryInterface<IPlayerInterface>();
    if (!subject) subject = object->QueryInterface<IPlayerInterface>();
    if (!subject || !context->GetGame()) return RequirementState::NotMet;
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

// Linux XP2 RVA 0x23840a0
void PlayerHasMostPromotionClass::OnUnitCreatedOrDestroyed(GameCore::Unit::Instance * unit) {
    const auto * promotionClass = unit->GetDefinition()->GetPromotionClass();
    if (promotionClass && Platform::strcmp(promotionClass, m_promotionClass.c_str()) == 0)
        Invalidate();
}

// Linux XP2 RVA 0x23837f0
void PlayerHasMostPromotionClass::PushTextArguments(LocalizedString& str) const {
    const auto& subject = GetSubject();
    const auto* context = subject->QueryInterface<IGameInterface>();
    if (!context) return;
    const auto* view = subject->QueryInterface<IPlayerInterface>();
    if (!view) view = subject->QueryInterface<IPlayerInterface>();
    if (!view) return;
    const auto* game = context->GetGame();
    if (!game) return;
    int count;
    PlayerInstancePtrVec tied;
    const bool hasMost = CheckUnitCount(count, tied);
    auto state = SubRequirementState::InProgress;
    if (hasMost) state = tied.size() == 0 ? SubRequirementState::Completed : SubRequirementState::Tied;
    str.PushArgument(SubRequirementStateIcon(state));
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
    str.PushArgument(SubRequirementStateIcon(nukeWar ? SubRequirementState::Failed : SubRequirementState::Completed));
    str.NameArgument(str.GetArgumentCount(), "NoNukeWarStatusIcon");
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasMostPromotionClass>> autoregPlayerHasMostPromotionClass;
}
