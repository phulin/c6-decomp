#include "GameEffects/Effects/AdjustPlayerBanUnitProductionYield.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/TypeInfo.hpp"

#include "GameCore/Unit/Promotions.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d2bd0
const char* AdjustPlayerBanUnitProductionYield::GetTypeName() { return "EFFECT_ADJUST_PLAYER_BAN_UNIT_PRODUCTION_YIELD"; }

// Linux XP2 RVA 0x23d2be0
void AdjustPlayerBanUnitProductionYield::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("AdjustPlayerBanUnitProductionYield");
    info.Description("Game Effect for banning a specified unit production yield type (Production, Gold, or Faith)");
    info.Argument("YieldType")
        .Description("A text value indicating the YieldType to be banned from player use.")
        .ArgumentType("text")
        .DefaultValue("NO_YIELD");
}

// Linux XP2 RVA 0x25fc450
AdjustPlayerBanUnitProductionYield::AdjustPlayerBanUnitProductionYield(Simulation::Modifiers::WorldBindings& bindings)
    : Simulation::Modifiers::PlayerEffectAdapter(bindings) {}

// Linux XP2 RVA 0x2437ce0
AdjustPlayerBanUnitProductionYield::~AdjustPlayerBanUnitProductionYield() = default;

// Linux XP2 RVA 0x23d2c40
bool AdjustPlayerBanUnitProductionYield::Initialize(const Simulation::Modifiers::Definition& definition) {
    GameEffects::ArgumentProcessor args(definition, context);
    m_eProductionYield = GameCore::YieldTypes(args.GetYieldIndex("YieldType", data_.yield_types, -1));
    return true;
}

// Linux XP2 RVA 0x23d2cb0
bool AdjustPlayerBanUnitProductionYield::Apply(const Player& object) {
    auto& grants = data_.terrain.world.build.game.grants;
    auto& manager = Simulation::Initialization::UnitManager::ForPlayer(grants, object.GetID());
    manager.SetBannedProductionYield(static_cast<Simulation::PurchaseYield>(m_eProductionYield));
    return true;
}

// Linux XP2 RVA 0x23d2cd0
bool AdjustPlayerBanUnitProductionYield::Remove(const Player& object) {
    auto& grants = data_.terrain.world.build.game.grants;
    auto& manager = Simulation::Initialization::UnitManager::ForPlayer(grants, object.GetID());
    manager.SetBannedProductionYield(Simulation::PurchaseYield::none);
    return true;
}

// Linux XP2 RVA 0x23d2cf0
bool AdjustPlayerBanUnitProductionYield::SupportsRemove() const {
    return true;
}

} // namespace GameEffects::Effects
