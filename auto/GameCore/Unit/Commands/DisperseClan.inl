#pragma once
#include "GameCore/Unit/Commands/DisperseClan.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
namespace GameCore::Unit::Commands {
inline Request DisperseClan::MakeRequest() {
    Request request;
    request.eCommand = Manager::Get().GetHandlerIDFromHash(Types::TREAT_WITH_CLAN_DISPERSE);
    return request;
}
}
