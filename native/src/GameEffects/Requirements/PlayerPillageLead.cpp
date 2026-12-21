#include "GameEffects/Requirements/PlayerPillageLead.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c27d0
const char * PlayerPillageLead::GetTypeName() { return "REQUIREMENT_PLAYER_PILLAGE_LEAD"; }

// Linux XP2 RVA 0x23c27e0
void PlayerPillageLead::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c2980
// Linux XP2 RVA 0x23c29e0
PlayerPillageLead::~PlayerPillageLead() {
    m_OnPlayerTurnStartHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c2ad0
void PlayerPillageLead::OnPlayerTurnStart(const GameEffects::PlayerReference & player) {
    const auto* context = SimpleRequirement::GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context->GetID() == player->GetID()) Invalidate();
}

// Linux XP2 RVA 0x23c2a00
RequirementState PlayerPillageLead::Test() {
    auto* context = GetContext()->QueryInterface<IPlayerInterface>()->EditPlayer();
    auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->EditPlayer();
    const auto a = context->GetStats().GetNumtTilesPillaged();
    const auto b = subject->GetStats().GetNumtTilesPillaged();
    if (a <= 0 && b <= 0) return RequirementState::NotMet;
    const auto delta = static_cast<long long>(a) - static_cast<long long>(b);
    if ((delta < 0 ? -delta : delta) < m_MinimumDelta) return RequirementState::NotMet;
    const bool met = m_Ratio > 0 ? b >= a * m_Ratio : a >= -(b * m_Ratio);
    return met ? RequirementState::Met : RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
