#pragma once

#include "Reconstruction/inc/Libraries.hpp"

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

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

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
// XP2 declaration 0x244c060
void MakeHash(uint64_t & seed);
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
// XP2 declaration 0x233d560
std::string StringOrEmpty(const char * szText);
// XP2 declaration 0x23292e0
const char * SubRequirementStateIcon(GameEffects::SubRequirementState curState) noexcept;

} // namespace GameEffects
