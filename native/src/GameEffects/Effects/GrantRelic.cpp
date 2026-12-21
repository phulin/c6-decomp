#include "FixedPointT.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/GrantRelic.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Goody_Hut.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x236d160
bool GameEffects::Effects::GrantRelic::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236cf20
const char * GrantRelic::GetTypeName() { return "EFFECT_GRANT_RELIC"; }

// Linux XP2 RVA 0x236cf30
void GrantRelic::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
}

// Linux XP2 RVA 0x236cf60
bool GrantRelic::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    const auto source = args.GetStringValue("RelicSource", "");
    m_eRelicSource = GameCore::RelicSource(source == "" ? UINT32_MAX : GameCore::Utilities::MakeHash(source.c_str()));
    return true;
}

// Linux XP2 RVA 0x236d150
bool GrantRelic::Remove(GameEffects::PlayerReference object) { return false; }

} // namespace GameEffects::Effects
