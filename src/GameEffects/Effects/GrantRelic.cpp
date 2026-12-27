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
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/GrantRelic.cpp.h"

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

// Linux XP2 RVA 0x236d0b0
bool GrantRelic::Apply(GameEffects::PlayerReference object) {
    if (!object) return false;

    GameCore::City::Instance * capital = object->GetCities().GetCapitalCity();
    if (!capital) return false;

    const GameCore::PlotCoord location(capital->GetLocation());
    for (int i = 0; i < m_Amount; ++i) {
        object->EditReligion().CreateRelic(GameCore::PlotCoord(location), m_eRelicSource);
    }
    return false;
}

// Linux XP2 RVA 0x236d150
bool GrantRelic::Remove(GameEffects::PlayerReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantRelic.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRelic>> autoregGrantRelic;
}
