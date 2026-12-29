#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AddBelief.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundReligion.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AddBelief.cpp.h"

// Linux XP2 RVA 0x23439d0
bool GameEffects::Effects::AddBelief::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23438c0
const char * AddBelief::GetTypeName() { return "EFFECT_ADD_BELIEF"; }

// Linux XP2 RVA 0x23438d0
void AddBelief::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.CommonName("AddBelief");
    info.Description("Awards an extra belief to a player's religion");
    info.SubjectInterface<GameEffects::IPlayerInterface>();
    info.GameCapability("CAPABILITY_RELIGION");
}

// Linux XP2 RVA 0x2343910
bool AddBelief::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 1).AsInt();
    return true;
}

// Linux XP2 RVA 0x23439c0
bool AddBelief::Remove(GameEffects::PlayerReference object) { return false; }

// Linux XP2 RVA 0x23439a0
bool AddBelief::Apply(GameEffects::PlayerReference object) {
    object->EditReligion().ChangeNumBeliefsEarned(m_iAmount);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AddBelief>> autoregAddBelief;
}
