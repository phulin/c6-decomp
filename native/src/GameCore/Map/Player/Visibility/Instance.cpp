#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "AutoVariableString.hpp"
#include "FAutoVariableBase.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Map/Player/Visibility/PlayerTypeCount.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Map::Player::Visibility {

// Linux XP2 RVA 0x2bbaa40
Instance::Layer::~Layer() { Destroy(); }

// Linux XP2 RVA 0x2bbb120
void Instance::OnLayerDesync(FAutoVariableBase *) {
    InitializeVisibilityLayer();
}

// Linux XP2 RVA 0x2bbc980
Instance::Layer::Layer(GameCore::Map::Player::Visibility::Instance::Layer && source) { MoveCopy(std::move(source)); }

} // namespace GameCore::Map::Player::Visibility
