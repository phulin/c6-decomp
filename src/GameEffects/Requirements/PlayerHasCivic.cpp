#include "GameEffects/Requirements/PlayerHasCivic.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/Requirements/ResearchHashes.inl"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/CivicPrereq.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Stats.hpp"
#include "CivicTypesSet.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/PlayerDistrictThreshold.hpp"
#include "GameEffects/Requirements/PlayerTypeMatches.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameEffects/Functions.hpp"
#include "Localization/String.hpp"
#include "au/GameEffects/Requirements/PlayerHasCivic.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237fc90
const char * PlayerHasCivic::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_CIVIC"; }

// Linux XP2 RVA 0x237fca0
void PlayerHasCivic::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237fcb0
bool PlayerHasCivic::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    const GameEffects::ArgumentProcessor args(parameters);
    const auto * view = GetSubject()->QueryInterface<IPlayerInterface>();
    if (!view) return false;
    m_PlayerId = view->GetPlayerId();
    m_eCivic = GameCore::CivicTypes(args.GetDefinitionIndex(
        "CivicType", GameCore::Definitions::GetCivicDefinitions(), UINT32_MAX));
    if (m_eCivic != GameCore::CivicTypes::NO_CIVIC && m_PlayerId != GameCore::PlayerTypes::NO_PLAYER) {
        auto& signals = parameters.GameEffects.GetSignals();
        m_OnCivicCompletedEventHandle = signals.OnCivicCulturevated.Subscribe(
            // Linux XP2 RVA 0x2401310
            [this](GameCore::Player::Instance * player, GameCore::CivicTypes eCivic) {
                OnCivicCompleted(player, eCivic);
            });
    }
    return true;
}

// Linux XP2 RVA 0x237fe00
bool PlayerHasCivic::GetProgress(int & current, int & total) const {
    if (m_PlayerId == GameCore::PlayerTypes::NO_PLAYER || m_eCivic == GameCore::CivicTypes::NO_CIVIC)
        return false;
    total = 0;
    current = 0;
    const auto & player = GameCore::Context::Globals::GetPlayerManager().GetPlayer(m_PlayerId);
    const auto & culture = player.GetCulture();
    CivicTypesSet seen;
    std::function<void(GameCore::CivicTypes)> visit =
    // Linux XP2 RVA 0x2401410
    [&seen, &total, &culture, &current, &visit](GameCore::CivicTypes civic) {
        seen.insert(civic);
        total += culture.GetCultureCost(civic);
        current += culture.GetCulturalProgress(civic).AsInt();
        const auto * definition = GameCore::Definitions::GetCivicDefinitions().At(
            static_cast<unsigned int>(civic));
        if (!definition) return;
        const auto & prerequisites = definition->GetPrereqCivicCollection();
        auto it = prerequisites.begin();
        const auto end = prerequisites.end();
        for (; it != end; ++it) {
            const auto prerequisite = (*it)->GetPrereqCivicReference()->GetCollectionIndex();
            const auto prerequisiteCivic = static_cast<GameCore::CivicTypes>(prerequisite);
            if (seen.find(prerequisiteCivic) == seen.end()) visit(prerequisiteCivic);
        }
    };
    visit(m_eCivic);
    return true;
}

// Linux XP2 RVA 0x2380150
// Linux XP2 RVA 0x23801b0
PlayerHasCivic::~PlayerHasCivic() {
    m_OnCivicCompletedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23801d0
RequirementState PlayerHasCivic::Test() {
    const auto* view = GetSubject()->QueryInterface<IPlayerInterface>();
    if (view) {
        if (const auto* player = view->GetPlayer()) {
            if (m_eCivic != GameCore::CivicTypes::NO_CIVIC &&
                player->GetCulture().HasCivic(m_eCivic))
                return RequirementState::AlwaysMet;
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x2380230
void PlayerHasCivic::OnCivicCompleted(const GameCore::Player::Instance* player, GameCore::CivicTypes eCivic) {
    if (m_eCivic == eCivic && m_PlayerId == player->GetID()) Invalidate();
}


// Linux XP2 RVA 0x237ff70
void PlayerHasCivic::PushTextArguments(LocalizedString& str) const {
    if (m_PlayerId == GameCore::PlayerTypes::NO_PLAYER || m_eCivic == GameCore::CivicTypes::NO_CIVIC)
        return;
    int total = 0;
    int current = 0;
    const auto & player = GameCore::Context::Globals::GetPlayerManager().GetPlayer(m_PlayerId);
    const auto & culture = player.GetCulture();
    CivicTypesSet seen;
    std::function<void(GameCore::CivicTypes)> visit =
    // Linux XP2 RVA 0x2401600
    [&seen, &total, &culture, &current, &visit](GameCore::CivicTypes civic) {
        seen.insert(civic);
        ++total;
        if (culture.HasCivic(civic)) ++current;
        const auto * definition = GameCore::Definitions::GetCivicDefinitions().At(
            static_cast<unsigned int>(civic));
        if (!definition) return;
        const auto & prerequisites = definition->GetPrereqCivicCollection();
        auto it = prerequisites.begin();
        const auto end = prerequisites.end();
        for (; it != end; ++it) {
            const auto prerequisite = (*it)->GetPrereqCivicReference()->GetCollectionIndex();
            const auto prerequisiteCivic = static_cast<GameCore::CivicTypes>(prerequisite);
            if (seen.find(prerequisiteCivic) == seen.end()) visit(prerequisiteCivic);
        }
    };
    visit(m_eCivic);
    str.PushArgument(culture.EstimateTurnsTo(m_eCivic));
    str.NameArgument(str.GetArgumentCount(), "EstimatedTurns");
    str.PushArgument(current);
    str.NameArgument(str.GetArgumentCount(), "NumCompleted");
    str.PushArgument(total);
    str.NameArgument(str.GetArgumentCount(), "NumTotal");
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerHasCivic.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasCivic>> autoregPlayerHasCivic;
}
