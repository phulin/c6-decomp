#include "GameCore/Definition/Resource.inl"
#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameEffects/Effects/AdjustPlayerFreeResourceImport.hpp"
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
#include "au/GameEffects/Effects/AdjustPlayerFreeResourceImport.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234e880
const char * AdjustPlayerFreeResourceImport::GetTypeName() { return "EFFECT_ADJUST_PLAYER_FREE_RESOURCE_IMPORT"; }

// Linux XP2 RVA 0x234e890
void AdjustPlayerFreeResourceImport::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234e8a0
bool AdjustPlayerFreeResourceImport::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_ResourceType = GameCore::ResourceTypes(
        args.GetDefinitionIndex("ResourceType", GameCore::Definitions::GetResourceDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x234e960
bool AdjustPlayerFreeResourceImport::Apply(GameEffects::PlayerReference object) {
    object->EditResources().BeginImportResource(m_ResourceType, m_Amount);
    return true;
}

// Linux XP2 RVA 0x234e980
bool AdjustPlayerFreeResourceImport::Remove(GameEffects::PlayerReference object) {
    object->EditResources().EndImportResource(m_ResourceType, m_Amount);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerFreeResourceImport.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFreeResourceImport>> autoregAdjustPlayerFreeResourceImport;
}
