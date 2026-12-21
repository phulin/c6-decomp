#include "GameEffects/Effects/GrantFreeUnitByDomain.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/InitializationParameters.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x236b370
bool GameEffects::Effects::GrantFreeUnitByDomain::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236b100
const char * GrantFreeUnitByDomain::GetTypeName() { return "EFFECT_GRANT_UNIT_BY_DOMAIN"; }

// Linux XP2 RVA 0x236b110
void GrantFreeUnitByDomain::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236b120
bool GrantFreeUnitByDomain::Initialize(const GameEffects::EffectParameters & parameters) {
    m_Domain = GameEffects::ArgumentProcessor(parameters).GetStringValue("UnitDomain", "");
    return true;
}

// Linux XP2 RVA 0x236b210
bool GrantFreeUnitByDomain::Apply(GameEffects::UnitReference object) {
    bool result = true;
    const auto owner = object->GetOwner();
    auto & player = GameCore::Context::Globals::GetPlayer(owner);
    const auto domain = GameCore::Definition::Utility::NameToDomainType(
        GameCore::Utilities::MakeHash(m_Domain.c_str()));
    const auto unitType = player.GetStats().GetBestUnitOfDomain(domain);
    if (unitType != GameCore::UnitTypes::NO_UNIT) {
        const auto * plot = object->GetPlot();
        const auto location = plot->GetLocation();
        if (location.IsValid()) {
            const auto * definition = GameCore::Definitions::GetUnitDefinitions().At(
                static_cast<uint32_t>(unitType));
            GameCore::Unit::InitializationParameters parameters;
            parameters.m_eUnitTypeHash = GameCore::Utilities::MakeHash(definition->GetUnitType());
            auto * unit = GameCore::Unit::Manager::Edit().InitUnit(&player, location, parameters);
            if (!unit) {
                result = false;
            } else {
                GameCore::Context::Globals::GetGame()->GetSignals().OnUnitInitialized.Dispatch(unit, nullptr);
                player.EditStats().UnitConstructed(unit);
            }
        }
    }
    return result;
}

// Linux XP2 RVA 0x236b360
bool GrantFreeUnitByDomain::Remove(GameEffects::UnitReference object) { return false; }

} // namespace GameEffects::Effects
