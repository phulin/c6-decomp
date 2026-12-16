#pragma once

#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Diplomacy/Deal/Item/Terms.hpp"

namespace DealTermSetup {

template<class T>
void ConfigureAmount(T& item, Simulation::Deals::Int from, Simulation::Deals::Int to,
                     Simulation::Deals::Int duration, Simulation::Deals::Int amount) {
    item.SetPlayers(from, to);
    item.SetDuration(duration);
    item.SetAmount(amount);
}

template<class T>
T& AppendAmount(GameCore::Diplomacy::Deal::Instance& deal, Simulation::Deals::Int from,
                Simulation::Deals::Int to, Simulation::Deals::Int duration,
                Simulation::Deals::Int amount) {
    auto& item = deal.Append<T>();
    ConfigureAmount(item, from, to, duration, amount);
    return item;
}

inline void ConfigureResource(GameCore::Diplomacy::Deal::Item::Resources& item,
                              Simulation::Deals::Int from, Simulation::Deals::Int to,
                              Simulation::Deals::Int duration, Simulation::Deals::Int amount,
                              Simulation::Deals::Int resource) {
    ConfigureAmount(item, from, to, duration, amount);
    item.SetResource(resource);
}

inline void ConfigureAgreement(GameCore::Diplomacy::Deal::Item::Agreements& item,
                               Simulation::Deals::Int from, Simulation::Deals::Int to,
                               Simulation::Deals::Int duration, Simulation::Deals::Id action) {
    item.SetPlayers(from, to);
    item.SetDuration(duration);
    item.SetAgreementType(action);
}

inline GameCore::Diplomacy::Deal::Item::Resources& AppendResource(
        GameCore::Diplomacy::Deal::Instance& deal, Simulation::Deals::Int from,
        Simulation::Deals::Int to, Simulation::Deals::Int duration,
        Simulation::Deals::Int amount, Simulation::Deals::Int resource) {
    auto& item = deal.Append<GameCore::Diplomacy::Deal::Item::Resources>();
    ConfigureResource(item, from, to, duration, amount, resource);
    return item;
}

inline GameCore::Diplomacy::Deal::Item::Agreements& AppendAgreement(
        GameCore::Diplomacy::Deal::Instance& deal, Simulation::Deals::Int from,
        Simulation::Deals::Int to, Simulation::Deals::Int duration, Simulation::Deals::Id action) {
    auto& item = deal.Append<GameCore::Diplomacy::Deal::Item::Agreements>();
    ConfigureAgreement(item, from, to, duration, action);
    return item;
}

} // namespace DealTermSetup
