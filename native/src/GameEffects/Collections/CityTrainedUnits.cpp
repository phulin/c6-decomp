#include "GameEffects/Collections/CityTrainedUnits.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Collections/AllCapitalCities.hpp"
#include "GameEffects/Collections/AllCapturedCities.hpp"
#include "GameEffects/Collections/AllTeams.hpp"
#include "GameEffects/Collections/MajorOpposingTeams.hpp"
#include "GameEffects/Collections/OwnerPlayer.hpp"
#include "GameEffects/Collections/OwnerUnit.hpp"
#include "GameEffects/Collections/PlayerCapturedCities.hpp"
#include "GameEffects/Collections/TeamCapitalCities.hpp"
#include "GameEffects/Collections/TeamCapturedCities.hpp"
#include "GameEffects/Collections/TeamCities.hpp"
#include "GameEffects/Collections/TeamDistricts.hpp"
#include "GameEffects/Collections/TeamUnits.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x239b790
bool GameEffects::Collections::CityTrainedUnits::IsStreamingCollection() const {
    return true;
}

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239b780
void CityTrainedUnits::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Collections

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239b770
const char * CityTrainedUnits::GetTypeName() { return "COLLECTION_CITY_TRAINED_UNITS"; }

} // namespace GameEffects::Collections
