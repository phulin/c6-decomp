#include "GameEffects/Functions.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/CommemorationType.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/Government.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Trade/Route.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/GameEventHandler.hpp"
#include "GameEffects/ImprovementReference.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Memory/Allocator.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/ObjectPool.hpp"
#include "GameEffects/Objects/Alliance.hpp"
#include "GameEffects/Objects/ArtifactExtraction.hpp"
#include "GameEffects/Objects/Belief.hpp"
#include "GameEffects/Objects/Congress.hpp"
#include "GameEffects/Objects/CombatResults.hpp"
#include "GameEffects/Objects/City.hpp"
#include "GameEffects/Objects/District.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/Objects/Game.hpp"
#include "GameEffects/Objects/Governor.hpp"
#include "GameEffects/Objects/Improvement.hpp"
#include "GameEffects/Objects/Player.hpp"
#include "GameEffects/Objects/PotentialTradeRoute.hpp"
#include "GameEffects/Objects/Team.hpp"
#include "GameEffects/Objects/TradeRoute.hpp"
#include "GameEffects/Objects/Unit.hpp"
#include "GameEffects/Objects/UnitDeath.hpp"

#include <memory>

template<class T>
GameEffects::ModifierObjectReference DefaultMakeObject() {
    GameEffects::Memory::Allocator<T> allocator;
    return GameEffects::GetObjectPool()->Share(
        std::allocate_shared<T>(allocator));
}

template<class T, class Arg0>
GameEffects::ModifierObjectReference DefaultMakeObject(const Arg0& arg0) {
    GameEffects::Memory::Allocator<T> allocator;
    return GameEffects::GetObjectPool()->Share(
        std::allocate_shared<T>(allocator, arg0));
}

template<class T, class Arg0, class Arg1>
GameEffects::ModifierObjectReference DefaultMakeObject(const Arg0& arg0, const Arg1& arg1) {
    GameEffects::Memory::Allocator<T> allocator;
    return GameEffects::GetObjectPool()->Share(
        std::allocate_shared<T>(allocator, arg0, arg1));
}

template<class T, class Arg0, class Arg1, class Arg2>
GameEffects::ModifierObjectReference DefaultMakeObject(
        const Arg0& arg0, const Arg1& arg1, const Arg2& arg2) {
    GameEffects::Memory::Allocator<T> allocator;
    return GameEffects::GetObjectPool()->Share(
        std::allocate_shared<T>(allocator, arg0, arg1, arg2));
}

namespace GameEffects {

// Linux XP2 RVA 0x23292e0
const char * SubRequirementStateIcon(GameEffects::SubRequirementState curState) {
    switch (static_cast<unsigned>(curState)) {
        case 0: return "[ICON_Bolt]";
        case 1: return "[ICON_Checkmark]";
        case 2: return "[ICON_CheckSuccess]";
        case 3: return "[ICON_CheckFail]";
        default: return nullptr;
    }
}

// Linux XP2 RVA 0x233d560
std::string StringOrEmpty(const char * value) {
    if (!value) return {};
    return std::string(value);
}

// Linux XP2 RVA 0x242e7d0
GameEffects::BeliefReference MakeBeliefReference(GameCore::PlayerTypes p, GameCore::ReligionTypes r, GameCore::BeliefTypes b) {
    return {b, {p, r}};
}

// Linux XP2 RVA 0x242eb00
GameEffects::CityReference MakeCityReference(GameCore::City::Instance * city) { return city; }

// Linux XP2 RVA 0x242ec10
GameEffects::DistrictReference MakeDistrictReference(GameCore::District::Instance * district) { return district; }

// Linux XP2 RVA 0x244c060
void MakeHash(uint64_t &) {}

// Linux XP2 RVA 0x233e320
ModifierObjectReference MakeObject(const GameCore::City::Instance * pCity) {
    ModifierObjectReference object = pCity
        ? pCity->GetModifierObject() : ModifierObjectReference();
    if (pCity && !object) {
        object = MakeObject(pCity, CitySubType::Base, 0);
        pCity->SetModifierObject(object);
    }
    return object;
}

// Linux XP2 RVA 0x233e900
ModifierObjectReference MakeObject(const GameCore::Player::Instance * pPlayer) {
    ModifierObjectReference object = pPlayer
        ? pPlayer->GetModifierObject() : ModifierObjectReference();
    if (pPlayer && !object) {
        object = MakeObject(pPlayer, PlayerSubType::Base, 0);
        pPlayer->SetModifierObject(object);
    }
    return object;
}

// Linux XP2 RVA 0x233ef40
ModifierObjectReference MakeObject(const GameCore::TeamTypes eTeam) {
    return DefaultMakeObject<Objects::Team>(eTeam);
}

// Linux XP2 RVA 0x233f260
ModifierObjectReference MakeObject(const GameCore::Combat::Results * pCombatResults,
        int NumKilledUnits) {
    return DefaultMakeObject<Objects::UnitDeath>(pCombatResults, NumKilledUnits);
}

// Linux XP2 RVA 0x233f590
ModifierObjectReference MakeObject(const GameCore::Unit::Instance * pUnit) {
    ModifierObjectReference object = pUnit
        ? pUnit->GetModifierObject() : ModifierObjectReference();
    if (pUnit && !object) {
        object = MakeObject(pUnit, UnitSubType::Base, 0);
        pUnit->SetModifierObject(object);
    }
    return object;
}

// Linux XP2 RVA 0x233fc30
ModifierObjectReference MakeObject(const GameCore::Combat::Results * results) {
    return DefaultMakeObject<Objects::CombatResults>(results);
}

// Linux XP2 RVA 0x2341a20
ModifierObjectReference MakeObject(const ImprovementReference & improvement) {
    return DefaultMakeObject<Objects::Improvement>(improvement);
}

// Linux XP2 RVA 0x2372b60
ModifierObjectReference MakeObject(GameCore::PlotCoord iPlot, int iTurn) {
    return DefaultMakeObject<Objects::ArtifactExtraction>(iPlot, iTurn);
}

// Linux XP2 RVA 0x23990a0
ModifierObjectReference MakeObject(const GameCore::District::Instance * district) {
    return MakeObject(district, DistrictSubType::Base, 0);
}

// Linux XP2 RVA 0x239a9d0
ModifierObjectReference MakeTradeRouteObject(const GameCore::Player::CityID & start,
        const GameCore::Player::CityID & end) {
    return DefaultMakeObject<Objects::TradeRoute>(start, end);
}

// Linux XP2 RVA 0x239ab20
ModifierObjectReference MakePotentialTradeRouteObject(
        const GameCore::Player::CityID & start, const GameCore::Player::CityID & end) {
    return DefaultMakeObject<Objects::PotentialTradeRoute>(start, end);
}

// Linux XP2 RVA 0x239e330
ModifierObjectReference MakeObject(const AllianceReference & alliance) {
    return DefaultMakeObject<Objects::Alliance>(alliance);
}

// Linux XP2 RVA 0x239e340
AllianceReference MakeAllianceReference(const GameCore::Player::Instance * a,
        const GameCore::Player::Instance * b, GameCore::AllianceTypes c) {
    return {GameCore::PlayerTypes(a->GetID()), GameCore::PlayerTypes(b->GetID()), c};
}

// Linux XP2 RVA 0x239f940
ModifierObjectReference MakeObject(const GameCore::Governor::Instance * governor,
        GovernorSubType subType, int32_t subValue) {
    return DefaultMakeObject<Objects::Governor>(governor, subType, subValue);
}

// Linux XP2 RVA 0x23ddac0
ModifierObjectReference GetModifierObject(int instanceId) {
    return GetObjectPool()->FindObject(instanceId);
}

// Linux XP2 RVA 0x23ddae0
ModifierObjectReference MakeGameObject(GameSubType subType, int32_t subValue) {
    return DefaultMakeObject<Objects::Game>(subType, subValue);
}

// Linux XP2 RVA 0x23ddb10
ModifierObjectReference MakeObject(const GameCore::City::Instance * pCity,
        CitySubType subType, int32_t subValue) {
    if (subType == CitySubType::Governor) return {};
    return DefaultMakeObject<Objects::City>(pCity, subType, subValue);
}

// Linux XP2 RVA 0x23ddb50
ModifierObjectReference MakeObject(const GameCore::Trade::Route * route) {
    return DefaultMakeObject<Objects::TradeRoute>(route);
}

// Linux XP2 RVA 0x23ddb70
ModifierObjectReference MakeObject(const GameCore::District::Instance * district,
        DistrictSubType subType, int32_t subValue) {
    return DefaultMakeObject<Objects::District>(district, subType, subValue);
}

// Linux XP2 RVA 0x23ddba0
ModifierObjectReference MakeObject(const GameCore::District::Instance * district,
        GameCore::BuildingTypes building) {
    const auto * definition = GameCore::Definitions::GetBuildingDefinitions().Find(
        static_cast<uint32_t>(building));
    if (!definition) return {};
    return MakeObject(district, DistrictSubType::Building,
        static_cast<int32_t>(definition->GetTypeHash()));
}

// Linux XP2 RVA 0x23ddbf0
ModifierObjectReference MakeObject(const GameCore::Player::Instance * pPlayer,
        PlayerSubType subType, int32_t subValue) {
    return DefaultMakeObject<Objects::Player>(pPlayer, subType, subValue);
}

// Linux XP2 RVA 0x23ddc20
ModifierObjectReference MakeObject(const GameCore::Player::Instance * pPlayer,
        GameCore::CivicTypes civic) {
    const auto * definition = GameCore::Definitions::GetCivicDefinitions().Find(
        static_cast<uint32_t>(civic));
    if (!definition) return {};
    return MakeObject(pPlayer, PlayerSubType::Civic,
        static_cast<int32_t>(definition->GetTypeHash()));
}

// Linux XP2 RVA 0x23ddc70
ModifierObjectReference MakeObject(const GameCore::Player::Instance * pPlayer,
        GameCore::GovernmentTypes government) {
    const auto * definition = GameCore::Definitions::GetGovernmentDefinitions().Find(
        static_cast<uint32_t>(government));
    if (!definition) return {};
    return MakeObject(pPlayer, PlayerSubType::Government,
        static_cast<int32_t>(definition->GetTypeHash()));
}

// Linux XP2 RVA 0x23ddcc0
ModifierObjectReference MakeObject(const GameCore::Player::Instance * pPlayer,
        GameCore::PolicyTypes policy) {
    const auto * definition = GameCore::Definitions::GetPolicyDefinitions().Find(
        static_cast<uint32_t>(policy));
    if (!definition) return {};
    return MakeObject(pPlayer, PlayerSubType::Policy,
        static_cast<int32_t>(definition->GetTypeHash()));
}

// Linux XP2 RVA 0x23ddd10
ModifierObjectReference MakeObject(const GameCore::Player::Instance * pPlayer,
        GameCore::TechTypes tech) {
    const auto * definition = GameCore::Definitions::GetTechnologyDefinitions().Find(
        static_cast<uint32_t>(tech));
    if (!definition) return {};
    return MakeObject(pPlayer, PlayerSubType::Technology,
        static_cast<int32_t>(definition->GetTypeHash()));
}

// Linux XP2 RVA 0x23ddd60
ModifierObjectReference MakeObject(const GameCore::Player::Instance * pPlayer,
        GameCore::CommemorationTypes commemoration) {
    const auto * definition = GameCore::Definitions::GetCommemorationTypeDefinitions().Find(
        static_cast<uint32_t>(commemoration));
    if (!definition) return {};
    return MakeObject(pPlayer, PlayerSubType::Commemoration,
        static_cast<int32_t>(definition->GetTypeHash()));
}

// Linux XP2 RVA 0x23dddb0
ModifierObjectReference MakeObject(const GameCore::Unit::Instance * pUnit,
        UnitSubType subType, int32_t subValue) {
    return DefaultMakeObject<Objects::Unit>(pUnit, subType, subValue);
}

// Linux XP2 RVA 0x23ddde0
ModifierObjectReference MakeObject(const GameCore::Unit::Instance * pUnit,
        GameCore::UnitPromotionTypes ePromotion) {
    const auto * definition = GameCore::Definitions::GetUnitPromotionDefinitions().Find(
        static_cast<uint32_t>(ePromotion));
    if (!definition) return {};
    return MakeObject(pUnit, UnitSubType::Promotion,
        static_cast<int32_t>(definition->GetTypeHash()));
}

// Linux XP2 RVA 0x23dde30
ModifierObjectReference MakeObject(const GameCore::Unit::Instance * pUnit,
        GameCore::UnitAbilityTypes eAbility) {
    const auto * definition = GameCore::Definitions::GetUnitAbilityDefinitions().Find(
        static_cast<uint32_t>(eAbility));
    if (!definition) return {};
    return MakeObject(pUnit, UnitSubType::Promotion,
        static_cast<int32_t>(definition->GetTypeHash()));
}

// Linux XP2 RVA 0x23dde80
ModifierObjectReference MakeObject(const BeliefReference & belief) {
    return DefaultMakeObject<Objects::Belief>(belief);
}

// Linux XP2 RVA 0x23dde90
ModifierObjectReference MakeObject(const EmergencyReference & emergency) {
    return DefaultMakeObject<Objects::Emergency>(emergency);
}

// Linux XP2 RVA 0x23ddea0
ModifierObjectReference MakeCongressObject() {
    return DefaultMakeObject<Objects::Congress>();
}

// Linux XP2 RVA 0x2938ea0
EmergencyReference MakeEmergencyReference(GameCore::PlayerTypes p,
        GameCore::EmergencyTypes r, int i) {
    return {p, r, i};
}

} // namespace GameEffects
