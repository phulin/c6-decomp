#include "Types/Vector.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/GrantPromotion.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/GrantPromotion.cpp.h"

// XP2 emits the promotion-list parser at 0x2423fd0 with the other
// ArgumentProcessor instantiations. Share that definition in factory builds.
namespace GameEffects {
extern template ArgumentProcessor::ArgumentIndexList::iterator
ArgumentProcessor::GetDefinitionIndices(
    ArgumentName, const GameCore::Definition::DefinitionCollectionWithTypeIndex<
        GameCore::Definition::UnitPromotion>&, ArgumentIndexList&) const;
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
        .ArgumentType("database")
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantPromotion.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPromotion>> autoregGrantPromotion;
}
