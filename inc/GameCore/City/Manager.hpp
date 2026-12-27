#pragma once

#include "Libraries.hpp"

class FAutoArchive;
class FAutoArchiveHeader;
namespace GameCore::City { class Instance; }
namespace GameCore::District { class Instance; }
namespace GameCore::Player { class CityID; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }

#include "GameCore/BuildingTypes.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/GreatWorkBuildingArray.hpp"
#include "GameCore/CityTransferTypes.hpp"
#include "GameCore/DefenseTypes.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "GameCore/GreatWorkListIndex.hpp"
#include "GameCore/MilitaryFormationTypes.hpp"
#include "GameCore/NamedRiverTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/UnitTypes.hpp"
#include "uint.hpp"

namespace GameCore::City {

class Manager : public GameCore::City::CManager {
public:
    // XP2 declaration 0x28b93e0
    static void ChangeDamage(GameCore::District::Instance * pkDistrict, int iDamageDelta, GameCore::DefenseTypes eDefenseType, GameCore::PlayerTypes eDamagedByWho);
    // XP2 declaration 0x28b9400
    static void SetComplete(GameCore::District::Instance * pkDistrict, bool bState, bool bOriginalConstruction);
    // XP2 declaration 0x28b94f0
    static void Heal(GameCore::City::Instance * pkCity);
    // XP2 declaration 0x28b9740
    static GameCore::Unit::Instance * CreateUnit(GameCore::City::Instance * pkCity, GameCore::UnitTypes eUnitType, const GameCore::PlotCoord & kLocation, GameCore::MilitaryFormationTypes eMilitaryFormation, bool bAllowUniqueOverride);
    // XP2 declaration 0x28b9f30
    static void RemoveOnePerRiverDistrictFromCities(GameCore::DistrictTypes eDistrict, GameCore::NamedRiverTypes eRiver, const GameCore::Player::CityID & kDistrictCompleteCity);
    // XP2 declaration 0x28ba390
    static GameCore::City::Instance * Transfer(GameCore::City::Instance * pkCity, GameCore::PlayerTypes eNewOwner, GameCore::CityTransferTypes eTransferType);
    // XP2 declaration 0x28bbff0
    static void MoveCapital(GameCore::PlayerTypes ePlayer, GameCore::City::Instance * pkNewCapital);
    // XP2 declaration 0x28bbdf0
    static void FindandMovetoNewCapital(GameCore::PlayerTypes ePlayer, GameCore::City::GreatWorkBuildingArray & kGreatWorks, eastl::vector<GameCore::GreatWorkListIndex, eastl::allocator> & aMovedGreatWorks);
    // XP2 declaration 0x28bc380
    static void Destroy(GameCore::City::Instance * pkCity, bool toStayCity);
    // XP2 declaration 0x28bc540
    static bool DestroyCityAndMoveCapital(GameCore::City::Instance * pkCity, bool toStayCity);
    // XP2 declaration 0x28bc3c0
    static void Destroy(GameCore::District::Instance * pkDistrict, bool toStayCity);
    // XP2 declaration 0x28bc470
    static FAutoArchive * CreateCity(FAutoArchiveHeader & archiveHeader, ::Serialization::IStream & archiveData);
    // XP2 declaration 0x28bc500
    static bool DestroyCity(FAutoArchiveHeader & destroyArchive);
    // XP2 declaration 0x28bc600
    static FAutoArchive * CreateDistrict(FAutoArchiveHeader & archiveHeader, ::Serialization::IStream & archiveData);
    // XP2 declaration 0x28bc690
    static bool DestroyDistrict(FAutoArchiveHeader & destroyArchive);
    // XP2 declaration 0x28ba120
    static int GetGameAverageCitySize();
    // XP2 declaration 0x28ba200
    static int GetNumBuildings(GameCore::BuildingTypes eBuilding);
    // XP2 declaration 0x28ba220
    static uint GetNumOriginalAICities(bool neverHuman);
};

} // namespace GameCore::City
