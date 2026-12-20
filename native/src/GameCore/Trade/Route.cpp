#include "GameCore/Trade/Route.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"

namespace GameCore::Trade {

// Linux XP2 RVA 0x2c117a0
Route::~Route() = default;

} // namespace GameCore::Trade

// Linux XP2 RVA 0x2c0db10
int GameCore::Trade::Route::GetID() const { return m_iID; }

// Linux XP2 RVA 0x2c11a20
GameCore::ResourceTypes GameCore::Trade::Route::GetResourceTypeAttached() const { return m_eResourceType; }

// Linux XP2 RVA 0x2c11a30
int GameCore::Trade::Route::GetResourceAmountAttached() const { return m_iResourceQuantity; }

// Linux XP2 RVA 0x2c0d2b0
void GameCore::Trade::Route::SetFinalizing() { m_bFinalizing = true; }
