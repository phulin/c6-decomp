#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantPlayerRandomCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "au/GameEffects/Effects/GrantPlayerRandomCivic.cpp.h"

// Linux XP2 RVA 0x236bdb0
bool GameEffects::Effects::GrantPlayerRandomCivic::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236bd70
bool GrantPlayerRandomCivic::Apply(const GameEffects::ModifierObjectReference & object, int) {
    auto* subject = object->QueryInterface<GameEffects::IPlayerInterface>();
    auto* player = subject ? subject->EditPlayer() : nullptr;
    if (!player) return false;
    player->EditCulture().GrantRandomCivics(m_Amount);
    return true;
}

// Linux XP2 RVA 0x236bcd0
const char * GrantPlayerRandomCivic::GetTypeName() { return "EFFECT_GRANT_PLAYER_RANDOM_CIVIC"; }

// Linux XP2 RVA 0x236bce0
void GrantPlayerRandomCivic::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236bcf0
bool GrantPlayerRandomCivic::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerRandomCivic>> autoregGrantPlayerRandomCivic;
}
