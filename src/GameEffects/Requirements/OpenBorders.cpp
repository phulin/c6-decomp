#include "GameEffects/Requirements/OpenBorders.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Requirements/OpenBorders.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237ae70
void OpenBorders::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237b100
// Linux XP2 RVA 0x237b1b0
OpenBorders::~OpenBorders() {
    m_OnEstablishedEventHandle.Unsubscribe();
    m_OnEndedEventHandle.Unsubscribe();
    m_OnOwnerTurnStarted.Unsubscribe();
}

// Linux XP2 RVA 0x237ae60
const char* OpenBorders::GetTypeName() {
    return "REQUIREMENT_OPEN_BORDERS";
}

// Linux XP2 RVA 0x237ae80
bool OpenBorders::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor argumentProcessor(parameters);
    m_gracePeriod = argumentProcessor.GetNumericValue("GracePeriod", FixedPointT<8>(0)).AsInt();

    auto* contextInterface = GetContext()->QueryInterface<GameEffects::IPlayerInterface>();
    const int owner = contextInterface ? static_cast<int>(contextInterface->GetPlayer()->GetID()) : -1;
    // Linux XP2 RVA 0x23ffe70
    auto changed = [this](const GameCore::Player::Instance* receiver, const GameCore::Player::Instance* granter) {
        GameEffects::PlayerReference receiverReference = const_cast<GameCore::Player::Instance*>(receiver);
        GameEffects::PlayerReference granterReference = const_cast<GameCore::Player::Instance*>(granter);
        OnOpenBordersEstablished(receiverReference, granterReference);
    };
    {
    auto& signals_ = parameters.GameEffects.GetSignals();
    m_OnEstablishedEventHandle = signals_.OnOpenBordersDeclared.Subscribe(changed);
    }
    {
    auto& signals_ = parameters.GameEffects.GetSignals();
    m_OnEndedEventHandle = signals_.OnOpenBordersEnded.Subscribe(changed);
    }
    if (m_gracePeriod > 0) {
        {
        auto& signals_ = parameters.GameEffects.GetSignals();
        m_OnOwnerTurnStarted = signals_.OnPlayerTurnStarted.Subscribe(
            // Linux XP2 RVA 0x23fff70
            [this, owner](GameEffects::PlayerReference player) {
                if (static_cast<int>(player->GetID()) == owner) OnPlayerTurnStarted(player);
            });
        }
    }
    return true;
}

// Linux XP2 RVA 0x237b1d0
GameEffects::RequirementState OpenBorders::Test() {
    auto* contextInterface = GetContext()->QueryInterface<GameEffects::IPlayerInterface>();
    auto* subjectInterface = GetSubject()->QueryInterface<GameEffects::IPlayerInterface>();
    if (contextInterface && subjectInterface) {
        const auto* context = contextInterface->GetPlayer();
        const auto* subject = subjectInterface->GetPlayer();
        GameCore::Context::Globals::GetMap();
        context->GetID();
        if (context->GetDiplomacy().HasOpenBordersFrom(subject->GetID())) return RequirementState::Met;
        if (m_gracePeriod > 0) {
            const auto elapsed = context->GetDiplomacy().GetTurnsSinceOpenBordersEnded(subject->GetID());
            if (elapsed >= 0 && elapsed < m_gracePeriod) return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x237b2c0
void OpenBorders::OnOpenBordersEstablished(const GameEffects::PlayerReference& receiver,
                                           const GameEffects::PlayerReference& granter) {
    const auto* context = GetContext()->QueryInterface<GameEffects::IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<GameEffects::IPlayerInterface>()->GetPlayer();
    if (context && context->GetID() == receiver->GetID() && subject && subject->GetID() == granter->GetID())
        Invalidate();
}

// Linux XP2 RVA 0x237b360
void OpenBorders::OnPlayerTurnStarted(const GameEffects::PlayerReference &) {
    Invalidate();
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/OpenBorders.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpenBorders>> autoregOpenBorders;
}
