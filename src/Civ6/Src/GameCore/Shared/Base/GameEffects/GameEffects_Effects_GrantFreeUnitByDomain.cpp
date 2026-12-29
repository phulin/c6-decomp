#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantFreeUnitByDomain.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/InitializationParameters.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitByDomain>> autoregGrantFreeUnitByDomain;
}
