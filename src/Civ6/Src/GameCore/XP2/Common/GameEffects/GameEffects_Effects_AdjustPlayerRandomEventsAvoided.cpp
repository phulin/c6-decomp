#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustPlayerRandomEventsAvoided.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustPlayerRandomEventsAvoided.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d4220
const char * AdjustPlayerRandomEventsAvoided::GetTypeName() { return "EFFECT_ADJUST_PLAYER_RANDOM_EVENT_AVOID"; }

// Linux XP2 RVA 0x23d4230
void AdjustPlayerRandomEventsAvoided::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d4240
bool AdjustPlayerRandomEventsAvoided::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Event = GameCore::RandomEventTypes(
        args.GetDefinitionIndex("RandomEventType", GameCore::Definitions::GetRandomEventDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23d42b0
bool AdjustPlayerRandomEventsAvoided::Apply(GameEffects::PlayerReference object) {
    object->SetAvoidedRandomEvents(m_Event);
    return true;
}

// Linux XP2 RVA 0x23d42d0
bool AdjustPlayerRandomEventsAvoided::Remove(GameEffects::PlayerReference object) {
    object->RemoveAvoidedRandomEvents(m_Event);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomEventsAvoided>> autoregAdjustPlayerRandomEventsAvoided;
}
