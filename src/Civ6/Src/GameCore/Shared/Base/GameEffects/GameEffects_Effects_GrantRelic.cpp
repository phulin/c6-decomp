#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantRelic.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Goody_Hut.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"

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
    if (source == "") {
        m_eRelicSource = GameCore::RelicSource(-1);
    } else {
        m_eRelicSource = GameCore::RelicSource(GameCore::Utilities::MakeHash(source.c_str()));
    }
    return true;
}

// Linux XP2 RVA 0x236d0b0
bool GrantRelic::Apply(GameEffects::PlayerReference object) {
    if (object) {
        GameCore::City::Instance * capital = object->GetCities().GetCapitalCity();
        if (capital) {
            const GameCore::PlotCoord location(capital->GetLocation());
            for (int i = 0; i < m_Amount; ++i) {
                object->EditReligion().CreateRelic(GameCore::PlotCoord(location), m_eRelicSource);
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x236d150
bool GrantRelic::Remove(GameEffects::PlayerReference object) { return false; }

} // namespace GameEffects::Effects

// Linux XP2 RVA 0x236d160
bool GameEffects::Effects::GrantRelic::SupportsRemove() const {
    return false;
}

namespace {

GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRelic>> autoregGrantRelic;

} // namespace
