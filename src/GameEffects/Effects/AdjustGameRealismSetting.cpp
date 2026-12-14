#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Definition/RealismSetting.hpp"
#include "GameEffects/Effects/AdjustGameRealismSetting.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d04a0
const char* AdjustGameRealismSetting::GetTypeName() { return "EFFECT_ADJUST_GAME_REALISM_SETTING"; }

// Linux XP2 RVA 0x23d04b0
void AdjustGameRealismSetting::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d04c0
bool AdjustGameRealismSetting::Initialize(const c6::modifiers::Definition& definition) {
    c6::modifiers::ArgumentProcessor args(definition, context);
    args.functions = data_.functions;
    m_Setting = int(args.GetDefinitionHash("RealismSettingType", data_.realism, UINT64_MAX));
    return true;
}

// Linux XP2 RVA 0x23d0530
bool AdjustGameRealismSetting::Apply(Game&) {
    auto& game = data_.terrain.world.build.game.grants.game;
    auto* events = game.components ? c6::random_events::Component::Edit(*game.components) : nullptr;
    if (!events) return false;
    events->SetRealism(m_Setting, data_.realism, game.GetCurrentGameTurn(), game.gameplay);
    return true;
}

// Linux XP2 RVA 0x23d0550
bool AdjustGameRealismSetting::Remove(Game&) { return false; }

// Linux XP2 RVA 0x2437930
AdjustGameRealismSetting::~AdjustGameRealismSetting() = default;

// Linux XP2 RVA 0x25f2b00
AdjustGameRealismSetting::AdjustGameRealismSetting(c6::modifiers::WorldBindings& bindings) : GameEffect(bindings) {}

} // namespace GameEffects::Effects
