#include "GameEffects/Requirements/PlayerCivilized.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/CivKnowledge.hpp"
#include "GameCore/AI/BarbarianKnowledge.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "RecycledIDContainer.inl"
#include "Types/Vector.inl"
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerCivilized.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerCivilized>> autoregPlayerCivilized;
}
