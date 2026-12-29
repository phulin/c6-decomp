#include "GameCore/Unit/Commands/RaidClan.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "auto/GameCore/Unit/Commands/Request.inl"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d90c40
Request RaidClan::MakeRequest() {
    Request request;
    request.eCommand = Manager::Get().GetHandlerIDFromHash(Types::TREAT_WITH_CLAN_RAID);
    return request;
}

} // namespace GameCore::Unit::Commands
