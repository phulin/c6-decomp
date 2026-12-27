#pragma once
#include "GameCore/Unit/Commands/RaidClan.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
namespace GameCore::Unit::Commands {
inline Request RaidClan::MakeRequest() {
    Request request;
    request.eCommand = Manager::Get().GetHandlerIDFromHash(Types::TREAT_WITH_CLAN_RAID);
    return request;
}
}
