#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantFreeEnvoysHere.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/GrantFreeEnvoysHere.cpp.h"

// Linux XP2 RVA 0x236ab30
bool GameEffects::Effects::GrantFreeEnvoysHere::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236a990
const char * GrantFreeEnvoysHere::GetTypeName() { return "EFFECT_GRANT_FREE_ENVOYS_HERE"; }

// Linux XP2 RVA 0x236a9a0
void GrantFreeEnvoysHere::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236a9b0
bool GrantFreeEnvoysHere::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x236aa30
bool GrantFreeEnvoysHere::Apply(GameEffects::UnitReference object) {
    if (!object || !object->GetPlot()) return false;

    auto & owner = GameCore::Player::Manager::GetInstance().EditPlayer(object->GetOwner());
    auto & cityState = GameCore::Player::Manager::GetInstance().EditPlayer(object->GetPlot()->GetOwner());
    if (!cityState.IsValid() || !owner.IsValid()) return false;
    if (!cityState.IsMinor() || !owner.IsMajor()) return false;

    for (int i = 0; i < m_Amount; ++i) {
        owner.EditInfluence().GiveFreeTokenToPlayer(cityState.GetID());
    }
    return true;
}

// Linux XP2 RVA 0x236ab20
bool GrantFreeEnvoysHere::Remove(GameEffects::UnitReference object) { return false; }

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeEnvoysHere>> autoregGrantFreeEnvoysHere;
}
