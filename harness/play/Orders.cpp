#include "Orders.hpp"

#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Messages/PlayerOperation.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Operations/Request.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Play.hpp"

namespace Play {

using namespace GameCore;

::Data::TypedVariantMap Settings(const Values& values) {
    ::Data::TypedVariantMap settings;
    for (const auto& value : values) settings.SetVariant(value.first, value.second);
    return settings;
}

bool MakeOrder(const Unit::Instance& unit, Unit::Operations::Types::TypeHash type, const Values& values,
               Unit::Operations::Request& request) {
    const auto& manager = Unit::Operations::Manager::Get();
    return manager.MakeRequest(type, Settings(values), &request) && manager.CanStart(&unit, request, nullptr, false, nullptr);
}

bool CanBuild(const City::BuildQueue& queue, const City::Operations::Request& request) {
    return queue.CanProduce(request, true, nullptr) && queue.CanProduce(request, false, nullptr);
}

void Operate(Player::Instance& player, PlayerOperations::TypeHash type, const Values& values) {
    Player::Operations::Request request;
    request.m_eType = type;
    request.m_eInsertMode = Player::Operations::Request::EXCLUSIVE;
    for (const auto& value : values) request.EditParameters().SetVariant(value.first, value.second);
    Send(player, Messages::PlayerOperation(player.GetID(), request));
}

Player::ComponentID CityName(const Player::Instance& player, const City::Instance& city) {
    return Player::ComponentID(player.GetID(), city.GetID(), Player::ComponentID::CITY);
}

} // namespace Play
