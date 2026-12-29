#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerCivilized.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/GameEffects/Requirements/PlayerCivilized.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237c700
void PlayerCivilized::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237c710
bool PlayerCivilized::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_iClearedBanditCampValue = args.GetNumericValue(
        "ClearedCampValue", GameEffects::ArgumentNumeric(1)).AsInt();
    m_iIgnoredBanditCampValue = args.GetNumericValue(
        "IgnoredCampValue", GameEffects::ArgumentNumeric(1)).AsInt();
    m_iCampToCityDistanceThreshold = args.GetNumericValue(
        "CampToCityDistance", GameEffects::ArgumentNumeric(10)).AsInt();
    m_iTotalScoreThreshold = args.GetNumericValue(
        "TotalScoreThreshold", GameEffects::ArgumentNumeric(0)).AsInt();
    m_bBelowThreshold = args.GetBooleanValue("BelowThreshold", false);
    m_OnTurnStartedHandle = parameters.GameEffects.GetSignals().OnPlayerTurnStarted.Subscribe(
        // Linux XP2 RVA 0x2400270
        [this](GameCore::Player::Instance* player) {
            OnTurnStarted(player);
        });
    return true;
}

// Linux XP2 RVA 0x237c980
// Linux XP2 RVA 0x237c9e0
PlayerCivilized::~PlayerCivilized() {
    m_OnTurnStartedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x237c6f0
const char* PlayerCivilized::GetTypeName() {
    return "REQUIREMENT_PLAYER_CIVILIZED";
}

// Linux XP2 RVA 0x237cc00
void PlayerCivilized::OnTurnStarted(const GameEffects::PlayerReference player) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context->GetID() == player->GetID()) Invalidate();
}

// Linux XP2 RVA 0x237ca00
RequirementState PlayerCivilized::Test() {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context->GetID() == subject->GetID()) return RequirementState::NotMet;
    const int cleared = context->GetStats().GetMetOtherPlayerClearedBanditCampCount(subject->GetID());
    int ignored = 0;
    for (const auto& city : subject->GetCities()) {
        const auto location = city.GetLocation();
        for (const auto& camp : context->GetTargets().GetKnowledgeBase().GetKnownBarbCamps()) {
            const auto campLocation = camp.GetLocation();
            const int dist = GameCore::Context::Globals::GetMap()->GetPlotDistance(location, campLocation);
            if (dist <= m_iCampToCityDistanceThreshold)
                ++ignored;
        }
    }
    int score = static_cast<int>(static_cast<unsigned>(cleared) * m_iClearedBanditCampValue);
    if (ignored > 0)
        score = -ignored * m_iIgnoredBanditCampValue;
    if (m_bBelowThreshold) {
        if (score < m_iTotalScoreThreshold) return RequirementState::Met;
    } else if (score > m_iTotalScoreThreshold) {
        return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerCivilized>> autoregPlayerCivilized;
}
