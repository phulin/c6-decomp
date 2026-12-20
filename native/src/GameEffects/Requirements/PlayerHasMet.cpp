#include "GameEffects/Requirements/PlayerHasMet.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2383580
const char * PlayerHasMet::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_MET"; }

// Linux XP2 RVA 0x2383590
void PlayerHasMet::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2383650
// Linux XP2 RVA 0x23836b0
PlayerHasMet::~PlayerHasMet() {
    m_OnHasMetEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23835a0
bool PlayerHasMet::OnInitialize(const RequirementParameters& parameters) {
    m_OnHasMetEventHandle = parameters.GameEffects.GetSignals().OnPlayersMet.Subscribe(
        // Linux XP2 RVA 0x2403330
        [this](GameCore::Player::Instance* a, GameCore::Player::Instance* b) {
            OnPlayersMet(a, b);
        });
    return true;
}

} // namespace GameEffects::Requirements
