#include "GameCore/AI/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/City/EventManager.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/NameManager.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "GameCore/Rules/Placement/ExpelOptions.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/FoundCity.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/Validation.hpp"
#include "au/GameCore/City/EventManager.cpp.h"

namespace GameCore::City {



// Linux XP2 RVA 0x28870c0
void EventManager::Initialize(GameCore::City::Instance * pCity) {
    m_pCity = pCity;
    m_resourcesTradedHandle = Context::Globals::GetGame()->GetSignals().OnResourceTraded.Subscribe(
        [this](GameCore::ResourceTypes resource, GameCore::Player::CityID fromCity, GameCore::Player::CityID toCity) {
            OnResourceTraded(resource, fromCity, toCity);
        });
}

// Linux XP2 RVA 0x2887170
void EventManager::Uninitialize() {
    m_resourcesTradedHandle.Unsubscribe();
}

} // namespace GameCore::City

// Linux XP2 RVA 0x2887180
void GameCore::City::EventManager::OnResourceTraded(GameCore::ResourceTypes, const GameCore::Player::CityID &, const GameCore::Player::CityID &) {}

namespace GameCore::City {
EventManager::~EventManager() = default;
}

namespace GameCore::City {
EventManager::EventManager() = default;
}
