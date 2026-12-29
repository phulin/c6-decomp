#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustPlayerMaxWarmongerPercent.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustPlayerMaxWarmongerPercent.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234f420
const char * AdjustPlayerMaxWarmongerPercent::GetTypeName() { return "EFFECT_ADJUST_PLAYER_MAX_WARMONGER_PERCENT"; }

// Linux XP2 RVA 0x234f430
void AdjustPlayerMaxWarmongerPercent::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234f440
bool AdjustPlayerMaxWarmongerPercent::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_MaxPercent = args.GetNumericValue("MaxPercent", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x234f4c0
bool AdjustPlayerMaxWarmongerPercent::Apply(GameEffects::PlayerReference object) {
    object->EditDiplomacy().SetMaxWarmongerPercent(m_MaxPercent);
    return true;
}

// Linux XP2 RVA 0x234f4e0
bool AdjustPlayerMaxWarmongerPercent::Remove(GameEffects::PlayerReference object) {
    object->EditDiplomacy().SetMaxWarmongerPercent(0);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerMaxWarmongerPercent>> autoregAdjustPlayerMaxWarmongerPercent;
}
