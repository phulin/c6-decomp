#include "GameCore/Game/History/IHistoricMomentDispatcher.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Message/SignalBase/CollectorDefault.inl"
#include "GameCore/BeliefTypes.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/CityTransferTypes.hpp"
#include "GameCore/CivicTypes.hpp"
#include "GameCore/CoastalLowlandTypes.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Congress/Resolution.hpp"
#include "GameCore/EmergencyTypes.hpp"
#include "GameCore/EraTypes.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/GovernorPromotionTypes.hpp"
#include "GameCore/GreatWorkTypes.hpp"
#include "GameCore/HeroClassTypes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/NamedRiverTypes.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/RandomEventTypes.hpp"
#include "GameCore/ReligionTypes.hpp"
#include "GameCore/ResourceTypes.hpp"
#include "GameCore/RockBandResultTypes.hpp"
#include "GameCore/TechTypes.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameCore/Game/History/Listen.cpp.h"

namespace GameCore::Game::History {

using DefaultCollector = Message::SignalBase::CollectorDefault<void>;

template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (Unit::Instance *, HeroClassTypes), DefaultCollector>&,
    std::function<void (Unit::Instance *, HeroClassTypes)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (PlayerTypes, ResourceTypes), DefaultCollector>&,
    std::function<void (PlayerTypes, ResourceTypes)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (Unit::Instance *, Map::Plot::Instance *, GreatWorkTypes), DefaultCollector>&,
    std::function<void (const Unit::Instance *, const Map::Plot::Instance *, GreatWorkTypes)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (PlayerTypes, ReligionTypes, BeliefTypes), DefaultCollector>&,
    std::function<void (PlayerTypes, ReligionTypes, BeliefTypes)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (City::Instance *, bool), DefaultCollector>&,
    std::function<void (const City::Instance *, bool)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (City::Instance *, ReligionTypes, ReligionTypes), DefaultCollector>&,
    std::function<void (const City::Instance *, ReligionTypes, ReligionTypes)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (const City::Instance *, int), DefaultCollector>&,
    std::function<void (const City::Instance *, int)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (const City::Instance *, ResourceTypes), DefaultCollector>&,
    std::function<void (const City::Instance *, ResourceTypes)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (const City::Instance *, PlayerTypes, CityTransferTypes), DefaultCollector>&,
    std::function<void (const City::Instance *, PlayerTypes, CityTransferTypes)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (Player::Instance *, CivicTypes), DefaultCollector>&,
    std::function<void (Player::Instance *, CivicTypes)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (Player::CityID, CoastalLowlandTypes), DefaultCollector>&,
    std::function<void (Player::CityID, CoastalLowlandTypes)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (PlayerTypes, int, bool), DefaultCollector>&,
    std::function<void (PlayerTypes, int, bool)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (PlayerTypes, const City::Instance *), DefaultCollector>&,
    std::function<void (PlayerTypes, const City::Instance *)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (PlayerTypes, EmergencyTypes, int), DefaultCollector>&,
    std::function<void (PlayerTypes, EmergencyTypes, int)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (EraTypes, EraTypes), DefaultCollector>&,
    std::function<void (EraTypes, EraTypes)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (const Governor::Instance *, GovernorPromotionTypes), DefaultCollector>&,
    std::function<void (const Governor::Instance *, GovernorPromotionTypes)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (const Governor::Instance *), DefaultCollector>&,
    std::function<void (const Governor::Instance *)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (PlayerTypes, ReligionTypes), DefaultCollector>&,
    std::function<void (PlayerTypes, ReligionTypes)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (PlayerTypes, PlotCoord), DefaultCollector>&,
    std::function<void (PlayerTypes, PlotCoord)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (RandomEventTypes), DefaultCollector>&,
    std::function<void (RandomEventTypes)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (PlayerTypes, NamedRiverTypes, RandomEventTypes), DefaultCollector>&,
    std::function<void (PlayerTypes, NamedRiverTypes, RandomEventTypes)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (Player::Instance *, TechTypes), DefaultCollector>&,
    std::function<void (Player::Instance *, TechTypes)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (const City::Instance &, PlayerTypes, bool), DefaultCollector>&,
    std::function<void (const City::Instance &, PlayerTypes, bool)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (const Unit::Instance *), DefaultCollector>&,
    std::function<void (const Unit::Instance *)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (Unit::Instance *, const City::Instance *), DefaultCollector>&,
    std::function<void (const Unit::Instance *, const City::Instance *)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (Unit::Instance *, const PlotCoord &, int, RockBandResultTypes), DefaultCollector>&,
    std::function<void (const Unit::Instance *, const PlotCoord &, int, RockBandResultTypes)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (Congress::Manager &, const Congress::Resolution &, PlayerTypes), DefaultCollector>&,
    std::function<void (Congress::Manager &, const Congress::Resolution &, PlayerTypes)>);
template void IHistoricMomentDispatcher::Listen(
    Message::Signal<void (Congress::Manager &, const Congress::Resolution &), DefaultCollector>&,
    std::function<void (Congress::Manager &, const Congress::Resolution &)>);

} // namespace GameCore::Game::History
