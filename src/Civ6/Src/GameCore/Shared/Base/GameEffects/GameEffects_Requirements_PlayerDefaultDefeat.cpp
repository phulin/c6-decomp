#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerDefaultDefeat.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Requirements/PlayerDefaultDefeat.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237d2d0
const char * PlayerDefaultDefeat::GetTypeName() { return "REQUIREMENT_PLAYER_DEFAULT_DEFEAT"; }

// Linux XP2 RVA 0x237d2e0
void PlayerDefaultDefeat::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.CommonName("PlayerDefaultDefeat");
    info.SubjectInterface<GameEffects::IPlayerInterface>();
    info.Description("Requirement for handling the most common causes of a player being defeated.");
    info.Argument("IgnoreCities")
        .Description("If set, the requirement will ignore checking the player's cities.")
        .ArgumentType("bool")
        .DefaultValue("false");
    info.Argument("IgnoreUnits")
        .Description("If set, the requirement will ignore checking the player's units.")
        .ArgumentType("bool")
        .DefaultValue("false");
    info.Argument("UnitType")
        .Description("If defined, the player must possess at least 1 'UnitType' or (if IgnoreCities is false) the player must possess at least one city.")
        .ArgumentType(::GameEffects::ArgumentTypes::DATABASE)
        .DatabaseKind("KIND_UNIT")
        .DefaultValue("UNIT_SETTLER");
}

// Linux XP2 RVA 0x237d3e0
bool PlayerDefaultDefeat::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    const auto & subject = GetSubject();
    if (subject) {
        auto * playerInterface = subject->QueryInterface<GameEffects::IPlayerInterface>();
        if (playerInterface) m_PlayerId = playerInterface->GetPlayerId();
    }
    if (m_PlayerId == GameCore::PlayerTypes::NO_PLAYER) return false;

    m_bIgnoreUnits = arguments.GetBooleanValue("IgnoreUnits", false);
    m_bIgnoreCities = arguments.GetBooleanValue("IgnoreCities", false);
    m_SettlerType = GameCore::UnitTypes::NO_UNIT;

    auto unitType = arguments.GetStringValue("UnitType", "");
    if (unitType.empty()) unitType = "UNIT_SETTLER";
    if (unitType != "NO_UNIT") {
        const auto & definitions = GameCore::Definitions::GetUnitDefinitions();
        const auto definition = std::find_if(definitions.begin(), definitions.end(),
            // Linux XP2 RVA 0x2400440
            [&unitType](const GameCore::Definition::Unit * const & unit) {
                return unitType == unit->GetUnitType();
            });
        if (definition != definitions.end()) {
            m_SettlerType = static_cast<GameCore::UnitTypes>((*definition)->GetCollectionIndex());
        }
    }

    if (!m_bIgnoreCities) {
        // Linux XP2 RVA 0x2400580
        auto cityDestroyed = [this](GameCore::City::Instance * city) { OnCityDestroyed(city); };
        {
        auto& signals_ = parameters.GameEffects.GetSignals();
        m_OnCityDestroyedEventHandle = signals_.OnCityDestroyed.Subscribe(cityDestroyed);
        }
    }
    if (!m_bIgnoreUnits) {
        // Linux XP2 RVA 0x2400660
        auto unitDestroyed = [this](GameCore::Unit::Instance * unit) { OnUnitDestroyed(unit); };
        {
        auto& signals_ = parameters.GameEffects.GetSignals();
        m_OnUnitDestroyedEventHandle = signals_.OnUnitDestroyed.Subscribe(unitDestroyed);
        }
    }
    return true;
}

// Linux XP2 RVA 0x237d810
GameEffects::RequirementState PlayerDefaultDefeat::Test() {
    if (m_PlayerId == GameCore::PlayerTypes::NO_PLAYER) return GameEffects::RequirementState::NeverMet;

    auto state = GameEffects::RequirementState::NotMet;
    const auto subject = GetSubject();
    const auto * playerInterface = subject
        ? subject->QueryInterface<GameEffects::IPlayerInterface>()
        : nullptr;
    const auto * player = playerInterface ? playerInterface->GetPlayer() : nullptr;
    if (player) {
        bool hasCities = false;
        if (!m_bIgnoreCities) {
            const auto & cities = player->GetCities();
            if (cities.GetPeakCities() != 0) {
                hasCities = true;
                const auto hasLivingCity = std::any_of(cities.begin(), cities.end(),
                    // Linux XP2 RVA 0x2400670
                    [](const GameCore::City::Instance & city) { return !city.IsDelayedDeath(); });
                if (!hasLivingCity) state = GameEffects::RequirementState::AlwaysMet;
            }
        }

        if (!hasCities && !m_bIgnoreUnits) {
            const auto & units = player->GetUnits();
            if (units.GetPeakUnits() != 0) {
                if (m_SettlerType != GameCore::UnitTypes::NO_UNIT) {
                    const auto hasLivingSettler = std::any_of(units.begin(), units.end(),
                        // Linux XP2 RVA 0x2400680
                        [this](const GameCore::Unit::Instance & unit) {
                            return !unit.IsDead() && !unit.IsDelayedDeath() && unit.GetType() == m_SettlerType;
                        });
                    if (!hasLivingSettler) state = GameEffects::RequirementState::AlwaysMet;
                } else {
                    const auto hasLivingUnit = std::any_of(units.begin(), units.end(),
                        // Linux XP2 RVA 0x24006c0
                        [](const GameCore::Unit::Instance & unit) {
                            return !unit.IsDead() && !unit.IsDelayedDeath();
                        });
                    if (!hasLivingUnit) state = GameEffects::RequirementState::AlwaysMet;
                }
            }
        }
    }

    return state;
}

// Linux XP2 RVA 0x237d770
// Linux XP2 RVA 0x237d7f0
PlayerDefaultDefeat::~PlayerDefaultDefeat() {
    m_OnCityDestroyedEventHandle.Unsubscribe();
    m_OnUnitDestroyedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x237da90
void PlayerDefaultDefeat::OnCityDestroyed(GameCore::City::Instance* city) {
    if (city && city->GetOwner() == m_PlayerId) Invalidate();
}

// Linux XP2 RVA 0x237dac0
void PlayerDefaultDefeat::OnUnitDestroyed(GameCore::Unit::Instance* unit) {
    if (unit && unit->GetOwner() == m_PlayerId &&
        (m_SettlerType == GameCore::UnitTypes::NO_UNIT || unit->GetType() == m_SettlerType)) Invalidate();
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerDefaultDefeat>> autoregPlayerDefaultDefeat;
}
