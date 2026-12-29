#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/GrantPromotion.cpp.h"

// XP2 emits the promotion-list parser at 0x2423fd0 with the other
// ArgumentProcessor instantiations. Share that definition in factory builds.
namespace GameEffects {
}

// Linux XP2 RVA 0x236c910
bool GameEffects::Effects::GrantPromotion::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236c770
const char * GrantPromotion::GetTypeName() { return "EFFECT_GRANT_PROMOTION"; }

// Linux XP2 RVA 0x236c780
void GrantPromotion::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Argument("PromotionType")
        .ArgumentType(::GameEffects::ArgumentTypes::DATABASE)
        .DatabaseKind("KIND_UNITPROMOTION")
        .IsRequired();
}

// Linux XP2 RVA 0x236c7c0
bool GrantPromotion::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    std::array<unsigned int, 32> indices;
    const auto end = args.GetDefinitionIndices("PromotionType", GameCore::Definitions::GetUnitPromotionDefinitions(), indices);
    m_Promotions.clear();
    m_Promotions.reserve(indices.size());
    for (auto it = indices.begin(); it != end; ++it)
        m_Promotions.push_back(GameCore::UnitPromotionTypes(*it));
    return true;
}

// Linux XP2 RVA 0x236c890
bool GrantPromotion::Apply(GameEffects::UnitReference object) {
    for (std::size_t i = 0; i < m_Promotions.size(); ++i)
        object->EditExperience().GrantPromotion(m_Promotions[i], true);
    return true;
}

// Linux XP2 RVA 0x236c900
bool GrantPromotion::Remove(GameEffects::UnitReference object) { return false; }

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPromotion>> autoregGrantPromotion;
}
