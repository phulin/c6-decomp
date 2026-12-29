#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/IHistoricMomentDispatcher.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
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
