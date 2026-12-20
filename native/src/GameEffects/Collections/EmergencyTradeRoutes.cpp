#include "GameEffects/Collections/EmergencyTradeRoutes.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239d0b0
void EmergencyTradeRoutes::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Collections

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239d0a0
const char * EmergencyTradeRoutes::GetTypeName() { return "COLLECTION_EMERGENCY_TRADE_ROUTES"; }

} // namespace GameEffects::Collections
