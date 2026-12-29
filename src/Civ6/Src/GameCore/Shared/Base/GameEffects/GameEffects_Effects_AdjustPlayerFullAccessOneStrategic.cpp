#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustPlayerFullAccessOneStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustPlayerFullAccessOneStrategic.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234e9a0
const char * AdjustPlayerFullAccessOneStrategic::GetTypeName() { return "EFFECT_ADJUST_FULL_ACCESS_ONE_STRATEGIC"; }

// Linux XP2 RVA 0x234e9b0
void AdjustPlayerFullAccessOneStrategic::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Argument("Access")
        .ArgumentType("bool");
}

// Linux XP2 RVA 0x234e9d0
bool AdjustPlayerFullAccessOneStrategic::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Access = args.GetBooleanValue("Access", false);
    return true;
}

// Linux XP2 RVA 0x234ea30
bool AdjustPlayerFullAccessOneStrategic::Apply(GameEffects::PlayerReference object) {
    object->EditResources().SetFullAccessOneStrategic(m_Access);
    return true;
}

// Linux XP2 RVA 0x234ea50
bool AdjustPlayerFullAccessOneStrategic::Remove(GameEffects::PlayerReference object) {
    object->EditResources().SetFullAccessOneStrategic(!m_Access);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFullAccessOneStrategic>> autoregAdjustPlayerFullAccessOneStrategic;
}
