#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustMultiplyTreasury.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"

#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234dc20
const char * AdjustMultiplyTreasury::GetTypeName() { return "EFFECT_ADJUST_MULTIPLY_TREASURY"; }

// Linux XP2 RVA 0x234dc30
void AdjustMultiplyTreasury::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234dc40
bool AdjustMultiplyTreasury::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x234dcd0
bool AdjustMultiplyTreasury::Apply(GameEffects::PlayerReference object) {
    object->EditTreasury().MultiplyGoldBalance(m_Amount);
    return false;
}

// Linux XP2 RVA 0x234dd10
bool AdjustMultiplyTreasury::Remove(GameEffects::PlayerReference object) { return false; }

} // namespace GameEffects::Effects

// Linux XP2 RVA 0x234dd20
bool GameEffects::Effects::AdjustMultiplyTreasury::SupportsRemove() const {
    return false;
}

namespace {

GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustMultiplyTreasury>> autoregAdjustMultiplyTreasury;

} // namespace
