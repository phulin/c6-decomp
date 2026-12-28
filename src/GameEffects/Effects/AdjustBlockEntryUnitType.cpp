#include "GameCore/Player/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustBlockEntryUnitType.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustBlockEntryUnitType.cpp.h"

// Linux XP2 RVA 0x23ce180
bool GameEffects::Effects::AdjustBlockEntryUnitType::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23ce080
const char * AdjustBlockEntryUnitType::GetTypeName() { return "EFFECT_ADJUST_PLAYER_BLOCK_UNIT_ENTRY"; }

// Linux XP2 RVA 0x23ce090
void AdjustBlockEntryUnitType::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Argument("UnitType")
        .ArgumentType(::GameEffects::ArgumentTypes::DATABASE)
        .DatabaseKind("KIND_UNIT")
        .IsRequired();
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23ce0d0
bool AdjustBlockEntryUnitType::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_eUnitType = static_cast<GameCore::UnitTypes>(
        args.GetDefinitionIndex("UnitType", GameCore::Definitions::GetUnitDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23ce140
bool AdjustBlockEntryUnitType::Apply(GameEffects::PlayerReference object) {
    object->EditDiplomacy().SetBlockedEntry(m_eUnitType, true);
    return true;
}

// Linux XP2 RVA 0x23ce160
bool AdjustBlockEntryUnitType::Remove(GameEffects::PlayerReference object) {
    object->EditDiplomacy().SetBlockedEntry(m_eUnitType, false);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustBlockEntryUnitType.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBlockEntryUnitType>> autoregAdjustBlockEntryUnitType;
}
