#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustPlayerAlliedWarWarmongerDiscount.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustPlayerAlliedWarWarmongerDiscount.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234dfc0
const char * AdjustPlayerAlliedWarWarmongerDiscount::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ALLIED_WAR_DISCOUNT"; }

// Linux XP2 RVA 0x234dfd0
void AdjustPlayerAlliedWarWarmongerDiscount::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234dfe0
bool AdjustPlayerAlliedWarWarmongerDiscount::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Discount = args.GetNumericValue("Discount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x234e060
bool AdjustPlayerAlliedWarWarmongerDiscount::Apply(GameEffects::PlayerReference object) {
    object->EditDiplomacy().ChangeAlliedWarWarmongerDiscount(m_Discount);
    return true;
}

// Linux XP2 RVA 0x234e080
bool AdjustPlayerAlliedWarWarmongerDiscount::Remove(GameEffects::PlayerReference object) {
    object->EditDiplomacy().ChangeAlliedWarWarmongerDiscount(static_cast<int>(0u - m_Discount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliedWarWarmongerDiscount>> autoregAdjustPlayerAlliedWarWarmongerDiscount;
}
