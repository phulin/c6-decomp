#include "GameEffects/Collections/PlayerBuiltCities.hpp"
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

// Linux XP2 RVA 0x239e570
bool GameEffects::Collections::PlayerBuiltCities::IsStreamingCollection() const {
    return true;
}

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239e560
void PlayerBuiltCities::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Collections

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239e550
const char * PlayerBuiltCities::GetTypeName() { return "COLLECTION_PLAYER_BUILT_CITIES"; }

} // namespace GameEffects::Collections
