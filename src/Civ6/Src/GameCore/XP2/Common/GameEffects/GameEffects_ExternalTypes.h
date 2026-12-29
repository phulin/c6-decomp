#pragma once

#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

namespace GameEffects {

using PlotIndex = int;

} // namespace GameEffects

namespace GameCore::Game { class Instance; }

namespace GameEffects {

using GameReference = GameCore::Game::Instance *;

} // namespace GameEffects

namespace GameCore::Player { class Instance; }

namespace GameEffects {

using PlayerReference = GameCore::Player::Instance *;

} // namespace GameEffects

namespace GameCore::City { class Instance; }

namespace GameEffects {

using CityReference = GameCore::City::Instance *;

} // namespace GameEffects

namespace GameCore::Unit { class Instance; }

namespace GameEffects {

using UnitReference = GameCore::Unit::Instance *;

} // namespace GameEffects

namespace GameCore::Map::Plot { class Instance; }

namespace GameEffects {

using PlotReference = GameCore::Map::Plot::Instance *;

} // namespace GameEffects

namespace GameCore::District { class Instance; }

namespace GameEffects {

using DistrictReference = GameCore::District::Instance *;

} // namespace GameEffects

namespace GameCore::Governor { class Instance; }

namespace GameEffects {

using GovernorReference = GameCore::Governor::Instance *;

} // namespace GameEffects

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameEffects {

using ReligionReference = std::tuple<GameCore::PlayerTypes, GameCore::ReligionTypes>;

using BeliefReference = std::tuple<GameCore::BeliefTypes, std::tuple<GameCore::PlayerTypes, GameCore::ReligionTypes> >;

using AllianceReference = std::tuple<GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::AllianceTypes>;

using EmergencyReference = std::tuple<GameCore::PlayerTypes, GameCore::EmergencyTypes, int>;

} // namespace GameEffects

namespace GameCore { struct ImprovementInitializationParameters; }
namespace GameCore::Map::Plot { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

namespace GameEffects {

struct ImprovementReference {
    GameCore::Player::CityID CityId;
    int PlotIndex;
    GameCore::ImprovementTypes eImprovement;
    GameCore::PlayerTypes ePlayerId;
    // XP2 declaration 0x23ddeb0
    ImprovementReference();
    // XP2 declaration 0x23dded0
    ImprovementReference(const GameCore::Map::Plot::Instance * plot, const GameCore::ImprovementTypes improvement);
    // XP2 declaration 0x23ddfa0
    ImprovementReference(const GameCore::Map::Plot::Instance * plot, const GameCore::ImprovementTypes improvement, const GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x23ddf40
    ImprovementReference(const GameCore::Player::CityID owner, const GameCore::Map::Plot::Instance * plot, const GameCore::ImprovementTypes eImprovement);
    // XP2 declaration 0x23de010
    ImprovementReference(const GameCore::Player::CityID owner, const GameCore::Map::Plot::Instance * plot, const GameCore::ImprovementTypes improvement, const GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x242ea20
    static GameEffects::ImprovementReference Create(GameCore::Map::Plot::Instance * plot, const GameCore::ImprovementInitializationParameters & kParams);
    // XP2 declaration 0x23de050
    bool operator==(const GameEffects::ImprovementReference & other) const;
    // XP2 declaration 0x23de0a0
    bool operator<(const GameEffects::ImprovementReference & other) const;
};

} // namespace GameEffects

namespace GameCore::Unit { class Instance; }

namespace GameEffects {

struct UnitGoodyHutReference {
    GameEffects::UnitReference Unit;
    GameCore::GoodyHutTypes eGoodyHut;
    // XP2 declaration 0x23de160
    UnitGoodyHutReference();
    // XP2 declaration 0x23de170
    UnitGoodyHutReference(GameEffects::UnitReference unit, GameCore::GoodyHutTypes goody);
    // XP2 declaration 0x242f330
    static GameEffects::UnitGoodyHutReference Create(GameCore::Unit::Instance * unit, GameCore::GoodyHutTypes eAbility);
    // XP2 declaration 0x23de180
    bool operator==(const GameEffects::UnitGoodyHutReference & other) const;
    // XP2 declaration 0x23de1a0
    bool operator<(const GameEffects::UnitGoodyHutReference & other) const;
};

} // namespace GameEffects

namespace GameCore::Map::Plot { class Instance; }

namespace GameEffects {

struct PlotGoodyHutReference {
    GameEffects::PlotReference Plot;
    GameCore::GoodyHutTypes eGoodyHut;
    // XP2 declaration 0x23de1d0
    PlotGoodyHutReference();
    // XP2 declaration 0x23de1e0
    PlotGoodyHutReference(const GameCore::Map::Plot::Instance * plot, GameCore::GoodyHutTypes goody);
    // XP2 declaration 0x242f410
    static GameEffects::PlotGoodyHutReference Create(const GameCore::Map::Plot::Instance * plot, GameCore::GoodyHutTypes eAbility);
    // XP2 declaration 0x23de1f0
    bool operator==(const GameEffects::PlotGoodyHutReference & other) const;
    // XP2 declaration 0x23de210
    bool operator<(const GameEffects::PlotGoodyHutReference & other) const;
};

} // namespace GameEffects

namespace GameCore::Unit { class Instance; }

namespace GameEffects {

struct GreatPersonIndividualReference {
    GameEffects::UnitReference Unit;
    GameCore::GreatPersonIndividualTypes eGreatPersonIndividual;
    // XP2 declaration 0x23de240
    GreatPersonIndividualReference();
    // XP2 declaration 0x23de250
    GreatPersonIndividualReference(GameEffects::UnitReference unit, GameCore::GreatPersonIndividualTypes greatPersonIndividual);
    // XP2 declaration 0x242f9b0
    static GameEffects::GreatPersonIndividualReference Create(GameCore::Unit::Instance * unit, GameCore::GreatPersonIndividualTypes eAbility);
    // XP2 declaration 0x23de260
    bool operator==(const GameEffects::GreatPersonIndividualReference & other) const;
    // XP2 declaration 0x23de280
    bool operator<(const GameEffects::GreatPersonIndividualReference & other) const;
};

enum class CitySubType : int32_t { Base = 0, Governor = 1, GreatWork = 2, };

enum class DistrictSubType : int32_t { Base = 0, Building = 1, };

enum class GameSubType : int32_t { Base = 0, };

enum class GovernorSubType : int32_t { Base = 0, };

enum class PlayerSubType : int32_t { Base = 0, Civic = 1, Government = 2, Policy = 3, Technology = 4, Commemoration = 5, };

enum class UnitSubType : int32_t { Base = 0, Promotion = 1, Ability = 2, };

// Linux XP2 RVA 0x2938ea0
inline EmergencyReference MakeEmergencyReference(GameCore::PlayerTypes p,
        GameCore::EmergencyTypes r, int i) {
    return {p, r, i};
}

}

namespace GameEffects {
inline GreatPersonIndividualReference GreatPersonIndividualReference::Create(
    GameCore::Unit::Instance* unit, GameCore::GreatPersonIndividualTypes individual) {
    return {unit, individual};
}
}

namespace GameEffects {

// Linux XP2 RVA 0x242e7d0
inline GameEffects::BeliefReference MakeBeliefReference(GameCore::PlayerTypes p, GameCore::ReligionTypes r, GameCore::BeliefTypes b) {
    return {b, {p, r}};
}

// Linux XP2 RVA 0x242eb00
inline GameEffects::CityReference MakeCityReference(GameCore::City::Instance * city) { return city; }

// Linux XP2 RVA 0x242ec10
inline GameEffects::DistrictReference MakeDistrictReference(GameCore::District::Instance * district) { return district; }

// Linux XP2 RVA 0x242ea20
inline GameEffects::ImprovementReference ImprovementReference::Create(GameCore::Map::Plot::Instance * plot, const GameCore::ImprovementInitializationParameters & kParams) {
    return ImprovementReference(plot, kParams.m_eType);
}

// Linux XP2 RVA 0x242f410
inline GameEffects::PlotGoodyHutReference PlotGoodyHutReference::Create(const GameCore::Map::Plot::Instance * plot, GameCore::GoodyHutTypes goody) {
    return {plot, goody};
}

// Linux XP2 RVA 0x242f330
inline GameEffects::UnitGoodyHutReference UnitGoodyHutReference::Create(GameCore::Unit::Instance * unit, GameCore::GoodyHutTypes goody) {
    return {unit, goody};
}

} // namespace GameEffects

namespace GameCore::City { class Instance; }
namespace GameCore::Combat { class Results; }
namespace GameCore::District { class Instance; }
namespace GameCore::Governor { class Instance; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Trade { class Route; }
namespace GameCore::Unit { class Instance; }
namespace GameEffects { struct ImprovementReference; }
namespace GameEffects { class ObjectPool; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects {

// XP2 declaration 0x23ddac0
GameEffects::ModifierObjectReference GetModifierObject(int instanceId);
// XP2 declaration 0x23289e0
GameEffects::ObjectPool * GetObjectPool();
// XP2 declaration 0x239e340
GameEffects::AllianceReference MakeAllianceReference(const GameCore::Player::Instance * a, const GameCore::Player::Instance * b, GameCore::AllianceTypes c);
// XP2 declaration 0x242e7d0
GameEffects::BeliefReference MakeBeliefReference(GameCore::PlayerTypes p, GameCore::ReligionTypes r, GameCore::BeliefTypes b);
// XP2 declaration 0x242eb00
GameEffects::CityReference MakeCityReference(GameCore::City::Instance * c);
// XP2 declaration 0x23ddea0
GameEffects::ModifierObjectReference MakeCongressObject();
// XP2 declaration 0x242ec10
GameEffects::DistrictReference MakeDistrictReference(GameCore::District::Instance * d);
// XP2 declaration 0x2938ea0
GameEffects::EmergencyReference MakeEmergencyReference(GameCore::PlayerTypes p, GameCore::EmergencyTypes r, int i);
// XP2 declaration 0x23ddae0
GameEffects::ModifierObjectReference MakeGameObject(GameEffects::GameSubType subType, int32_t subValue);
// XP2 declaration 0x2372b60
GameEffects::ModifierObjectReference MakeObject(GameCore::PlotCoord iPlot, int iTurn);
// XP2 declaration 0x233ef40
GameEffects::ModifierObjectReference MakeObject(const GameCore::TeamTypes eTeam);
// XP2 declaration 0x233e320
GameEffects::ModifierObjectReference MakeObject(const GameCore::City::Instance * pCity);
// XP2 declaration 0x23ddb10
GameEffects::ModifierObjectReference MakeObject(const GameCore::City::Instance * pCity, GameEffects::CitySubType subType, int32_t subValue);
// XP2 declaration 0x233f590
GameEffects::ModifierObjectReference MakeObject(const GameCore::Unit::Instance * pUnit);
// XP2 declaration 0x23dde30
GameEffects::ModifierObjectReference MakeObject(const GameCore::Unit::Instance * pUnit, GameCore::UnitAbilityTypes eAbility);
// XP2 declaration 0x23ddde0
GameEffects::ModifierObjectReference MakeObject(const GameCore::Unit::Instance * pUnit, GameCore::UnitPromotionTypes ePromotion);
// XP2 declaration 0x23dddb0
GameEffects::ModifierObjectReference MakeObject(const GameCore::Unit::Instance * pUnit, GameEffects::UnitSubType subType, int32_t subValue);
// XP2 declaration 0x23ddb50
GameEffects::ModifierObjectReference MakeObject(const GameCore::Trade::Route * route);
// XP2 declaration 0x233fc30
GameEffects::ModifierObjectReference MakeObject(const GameCore::Combat::Results * results);
// XP2 declaration 0x233f260
GameEffects::ModifierObjectReference MakeObject(const GameCore::Combat::Results * pCombatResults, int NumKilledUnits);
// XP2 declaration 0x233e900
GameEffects::ModifierObjectReference MakeObject(const GameCore::Player::Instance * pPlayer);
// XP2 declaration 0x23ddc20
GameEffects::ModifierObjectReference MakeObject(const GameCore::Player::Instance * pPlayer, GameCore::CivicTypes civic);
// XP2 declaration 0x23ddcc0
GameEffects::ModifierObjectReference MakeObject(const GameCore::Player::Instance * pPlayer, GameCore::PolicyTypes policy);
// XP2 declaration 0x23ddc70
GameEffects::ModifierObjectReference MakeObject(const GameCore::Player::Instance * pPlayer, GameCore::GovernmentTypes government);
// XP2 declaration 0x23ddd60
GameEffects::ModifierObjectReference MakeObject(const GameCore::Player::Instance * pPlayer, GameCore::CommemorationTypes commemoration);
// XP2 declaration 0x23ddd10
GameEffects::ModifierObjectReference MakeObject(const GameCore::Player::Instance * pPlayer, GameCore::TechTypes tech);
// XP2 declaration 0x23ddbf0
GameEffects::ModifierObjectReference MakeObject(const GameCore::Player::Instance * pPlayer, GameEffects::PlayerSubType subType, int32_t subValue);
// XP2 declaration 0x23990a0
GameEffects::ModifierObjectReference MakeObject(const GameCore::District::Instance * district);
// XP2 declaration 0x23ddba0
GameEffects::ModifierObjectReference MakeObject(const GameCore::District::Instance * district, GameCore::BuildingTypes building);
// XP2 declaration 0x23ddb70
GameEffects::ModifierObjectReference MakeObject(const GameCore::District::Instance * district, GameEffects::DistrictSubType subType, int32_t subValue);
// XP2 declaration 0x239f940
GameEffects::ModifierObjectReference MakeObject(const GameCore::Governor::Instance * governor, GameEffects::GovernorSubType subType, int32_t subValue);
// XP2 declaration 0x2341a20
GameEffects::ModifierObjectReference MakeObject(const GameEffects::ImprovementReference & improvement);
// XP2 declaration 0x23dde80
GameEffects::ModifierObjectReference MakeObject(const GameEffects::BeliefReference & belief);
// XP2 declaration 0x23dde90
GameEffects::ModifierObjectReference MakeObject(const GameEffects::EmergencyReference & emergency);
// XP2 declaration 0x239e330
GameEffects::ModifierObjectReference MakeObject(const GameEffects::AllianceReference & alliance);
// XP2 declaration 0x239ab20
GameEffects::ModifierObjectReference MakePotentialTradeRouteObject(const GameCore::Player::CityID & start, const GameCore::Player::CityID & end);
// XP2 declaration 0x239a9d0
GameEffects::ModifierObjectReference MakeTradeRouteObject(const GameCore::Player::CityID & start, const GameCore::Player::CityID & end);

} // namespace GameEffects
