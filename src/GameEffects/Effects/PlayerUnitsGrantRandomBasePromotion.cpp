#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/PlayerUnitsGrantRandomBasePromotion.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/PlayerUnitsGrantRandomBasePromotion.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2370e50
const char * PlayerUnitsGrantRandomBasePromotion::GetTypeName() { return "EFFECT_GRANT_RANDOM_BASE_PROMOTION"; }

// Linux XP2 RVA 0x2370e60
void PlayerUnitsGrantRandomBasePromotion::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2370e70
bool PlayerUnitsGrantRandomBasePromotion::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_eUnitType = GameCore::UnitTypes(
        args.GetDefinitionIndex("UnitType", GameCore::Definitions::GetUnitDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x2370f00
bool PlayerUnitsGrantRandomBasePromotion::Remove(GameEffects::PlayerReference object) { return false; }

// Linux XP2 RVA 0x2370ee0
bool PlayerUnitsGrantRandomBasePromotion::Apply(GameEffects::PlayerReference object) {
    object->EditUnits().AddRandomBasePromotion(m_eUnitType);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/PlayerUnitsGrantRandomBasePromotion.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion>> autoregPlayerUnitsGrantRandomBasePromotion;
}
