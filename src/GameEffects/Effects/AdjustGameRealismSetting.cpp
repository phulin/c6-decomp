#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"
#include "GameCore/Game/RandomEvents/Damage.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Definition/RealismSetting.hpp"
#include "GameEffects/Effects/AdjustGameRealismSetting.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d04a0
const char* AdjustGameRealismSetting::GetTypeName() { return "EFFECT_ADJUST_GAME_REALISM_SETTING"; }

// Linux XP2 RVA 0x23d04b0
void AdjustGameRealismSetting::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d04c0
bool AdjustGameRealismSetting::Initialize(const EffectParameters& parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_Setting = int(args.GetDefinitionHash("RealismSettingType", GameCore::Definitions::GetRealismSettingDefinitions(), UINT64_MAX));
    return true;
}

// Linux XP2 RVA 0x23d0530
bool AdjustGameRealismSetting::Apply(GameReference object) {
    auto* events = object->components ? GameCore::Game::RandomEvents::Edit(*object->components) : nullptr;
    if (!events) return false;
    auto& game = events->builder.game.grants.game;
    const auto& rows = GameCore::Definitions::GetRealismSettingDefinitions();
    std::vector<const GameCore::Definition::RealismSetting*> settings;
    for (const auto& row : rows) if (row) settings.push_back(row.get());
    events->SetRealism(m_Setting, settings, game.GetCurrentGameTurn(), game.gameplay);
    return true;
}

// Linux XP2 RVA 0x23d0550
bool AdjustGameRealismSetting::Remove(GameReference) { return false; }

// Linux XP2 RVA 0x2437930
AdjustGameRealismSetting::~AdjustGameRealismSetting() = default;

// Linux XP2 RVA 0x25f2b00
AdjustGameRealismSetting::AdjustGameRealismSetting() = default;

} // namespace GameEffects::Effects
