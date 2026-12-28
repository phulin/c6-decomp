#pragma once
#include "GameCore/Rules/Players/Instance.hpp"
#include "GameCore/WorldBuilder/Manager.hpp"
#include "GameCore/Rules/Players/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Terrain/Manager.hpp"
#include "GameCore/Map/Territory/Container.hpp"
#include "GameCore/Map/Territory/Instance.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/List.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Value.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.hpp"
namespace GameCore::Rules::Players {
inline void Instance::PlayerIntroduced(GameCore::PlayerTypes ePlayer, GameCore::PlayerIntroductionTypes eReason) {
    if (ePlayer != static_cast<GameCore::PlayerTypes>(-1)) {
        {
            GameCore::Reporting::Event::Type event(0xa4b6c9d5, static_cast<uint>(eReason));
            GameCore::Reporting::Value value(0xf06a2af2, static_cast<int32>(ePlayer));
            GameCore::Reporting::Event::Send(event, value);
        }
        const GameCore::Player::Instance* player =
            GameCore::Player::Manager::GetInstance().GetValidPlayer(ePlayer);
        if (player) {
            GameCore::Context::Globals::GetGame()->GetSignals().OnPlayerIntroduced.Dispatch(player, eReason);
        }
    }
}
}
inline void GameCore::Rules::Players::Instance::InitializePostLoad() {
}
namespace GameCore::Rules::Players {
inline Instance::Instance() : m_uiLastReadVersion(0) {}
}
inline void GameCore::Rules::Players::Instance::Write(::Serialization::OStream &) {}
namespace GameCore::Rules::Players {
inline uint Instance::GetID() const { return 0xe6f44243; }
}
