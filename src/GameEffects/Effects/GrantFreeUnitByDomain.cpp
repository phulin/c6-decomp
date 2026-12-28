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
#include "au/GameEffects/Effects/GrantFreeUnitByDomain.cpp.h"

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
    GameEffects::ArgumentProcessor args(parameters);
    m_Domain = args.GetStringValue("UnitDomain", "");
    return true;
}

// Linux XP2 RVA 0x236b210
bool GrantFreeUnitByDomain::Apply(GameEffects::UnitReference object) {
    const GameCore::PlayerTypes owner = object->GetOwner();
    GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(owner);
    const GameCore::DomainTypes eUnitDomain = GameCore::Definition::Utility::NameToDomainType(
        GameCore::Utilities::MakeHash(m_Domain.c_str()));
    const GameCore::UnitTypes eBestUnit = kPlayer.GetStats().GetBestUnitOfDomain(eUnitDomain);
    if (eBestUnit != GameCore::UnitTypes::NO_UNIT) {
        const GameCore::Map::Plot::Instance * plot = object->GetPlot();
        GameCore::PlotCoord spawnLocation = plot->GetLocation();
        GameCore::Unit::Instance * pkUnit = nullptr;
        if (spawnLocation.IsValid()) {
            const GameCore::Definition::Unit * kUnitInfo = GameCore::Definitions::GetUnitDefinitions().At(
                static_cast<uint32_t>(eBestUnit));
            GameCore::Unit::InitializationParameters params;
            params.m_eUnitTypeHash = GameCore::Utilities::MakeHash(kUnitInfo->GetUnitType());
            pkUnit = GameCore::Unit::Manager::Edit().InitUnit(
                &kPlayer, spawnLocation, params);
            if (pkUnit != nullptr) {
                GameCore::Context::Globals::GetGame()->GetSignals().OnUnitInitialized.Dispatch(pkUnit, nullptr);
                kPlayer.EditStats().UnitConstructed(pkUnit);
            } else {
                return false;
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x236b360
bool GrantFreeUnitByDomain::Remove(GameEffects::UnitReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantFreeUnitByDomain.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitByDomain>> autoregGrantFreeUnitByDomain;
}
