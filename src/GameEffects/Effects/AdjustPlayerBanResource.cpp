#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustPlayerBanResource.hpp"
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
#include "au/GameEffects/Effects/AdjustPlayerBanResource.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d2b00
const char * AdjustPlayerBanResource::GetTypeName() { return "EFFECT_ADJUST_PLAYER_BAN_RESOURCE"; }

// Linux XP2 RVA 0x23d2b10
void AdjustPlayerBanResource::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d2b20
bool AdjustPlayerBanResource::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Resource = GameCore::ResourceTypes(
        args.GetDefinitionIndex("ResourceType", GameCore::Definitions::GetResourceDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23d2b90
bool AdjustPlayerBanResource::Apply(GameEffects::PlayerReference object) {
    object->EditResources().ChangeBannedResource(m_Resource, 1);
    return true;
}

// Linux XP2 RVA 0x23d2bb0
bool AdjustPlayerBanResource::Remove(GameEffects::PlayerReference object) {
    object->EditResources().ChangeBannedResource(m_Resource, -1);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerBanResource.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanResource>> autoregAdjustPlayerBanResource;
}
