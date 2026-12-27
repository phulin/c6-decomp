#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustPlayerNoCapResource.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerNoCapResource.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d3e20
const char * AdjustPlayerNoCapResource::GetTypeName() { return "EFFECT_ADJUST_PLAYER_NO_CAP_RESOURCE"; }

// Linux XP2 RVA 0x23d3e30
void AdjustPlayerNoCapResource::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d3e40
bool AdjustPlayerNoCapResource::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Resource = GameCore::ResourceTypes(
        args.GetDefinitionIndex("ResourceType", GameCore::Definitions::GetResourceDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23d3eb0
bool AdjustPlayerNoCapResource::Apply(GameEffects::PlayerReference object) {
    object->EditResources().ChangeNoCapResource(m_Resource, 1);
    return true;
}

// Linux XP2 RVA 0x23d3ed0
bool AdjustPlayerNoCapResource::Remove(GameEffects::PlayerReference object) {
    object->EditResources().ChangeNoCapResource(m_Resource, -1);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerNoCapResource.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerNoCapResource>> autoregAdjustPlayerNoCapResource;
}
