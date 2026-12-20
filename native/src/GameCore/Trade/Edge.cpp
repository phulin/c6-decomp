#include "FAutoVariableAccess.inl"
#include "GameCore/Trade/Edge.hpp"
#include "FAutoArchive.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Pathfinder/ResultNodeArray.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Trade {

// Linux XP2 RVA 0x2bf9570
FAutoArchive & Edge::GetAutoArchive() { return m_syncArchive; }

} // namespace GameCore::Trade

namespace GameCore::Trade {

// Linux XP2 RVA 0x2bf8c30
Edge::~Edge() = default;

// Linux XP2 RVA 0x2bf9100
GameCore::Trade::Edge & Edge::operator=(const GameCore::Trade::Edge & other) { return Assign(other); }

} // namespace GameCore::Trade

// Linux XP2 RVA 0x2bfcc80
int GameCore::Trade::Edge::GetID() { return m_iID.get(); }
