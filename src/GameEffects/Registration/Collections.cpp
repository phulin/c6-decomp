// Registers every collection type on startup, in XP2's order. XP2 keeps each
// registration beside its type and compiles them all as one file.
#include "GameEffects/AutoRegister.hpp"
#include "au/GameEffects/Registration/Collections.cpp.h"

#define REGISTER(type) \
    namespace GameEffects::Collections { class type; } \
    extern template class GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, \
        GameEffects::Factories::CollectionFactory<GameEffects::Collections::type>>; \
    static GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, \
        GameEffects::Factories::CollectionFactory<GameEffects::Collections::type>> s_##type;

namespace GameEffects { class IModifierCollectionFactory; }
namespace GameEffects::Factories { template<class> class CollectionFactory; }

REGISTER(Owner)
REGISTER(AllArtifactExtractions)
REGISTER(AllCapitalCities)
REGISTER(AllCapturedCities)
REGISTER(AllPlayers)
REGISTER(AllPlotYields)
REGISTER(AllTeams)
REGISTER(AllUnitDeaths)
REGISTER(AllUnits)
REGISTER(CityPlotYields)
REGISTER(CombatResults)
REGISTER(MajorOpposingPlayers)
REGISTER(MajorOpposingTeams)
REGISTER(MajorPlayers)
REGISTER(MajorTeams)
REGISTER(OwnerCity)
REGISTER(OwnerPlayer)
REGISTER(OwnerUnit)
REGISTER(PlayerCapitalCity)
REGISTER(PlayerCombat)
REGISTER(PlayerImprovements)
REGISTER(PlayerPlotYields)
REGISTER(PlayerUnits)
REGISTER(SinglePlotYields)
REGISTER(TeamCapitalCities)
REGISTER(TeamCapturedCities)
REGISTER(TeamPlayers)
REGISTER(TeamUnits)
REGISTER(UnitCombat)
REGISTER(AllCities)
REGISTER(AllDistricts)
REGISTER(AllianceCities)
REGISTER(AllianceCombats)
REGISTER(AllianceDistricts)
REGISTER(AlliancePlayers)
REGISTER(AllianceTradeRoutes)
REGISTER(AllianceTrainedUnits)
REGISTER(AllianceUnits)
REGISTER(CityDistricts)
REGISTER(CityTrainedUnits)
REGISTER(EmergencyCapitalCities)
REGISTER(EmergencyCities)
REGISTER(EmergencyCombats)
REGISTER(EmergencyDistricts)
REGISTER(EmergencyPlayers)
REGISTER(EmergencyTradeRoutes)
REGISTER(EmergencyUnits)
REGISTER(PlayerAlliances)
REGISTER(PlayerBuiltCities)
REGISTER(PlayerCapturedCities)
REGISTER(PlayerCities)
REGISTER(PlayerCityStateUnits)
REGISTER(PlayerDistricts)
REGISTER(PlayerGovernors)
REGISTER(PlayerTrainedUnits)
REGISTER(PlayerUnitCombatResults)
REGISTER(TeamCities)
REGISTER(TeamDistricts)
REGISTER(UnitNearestOwnerCity)
