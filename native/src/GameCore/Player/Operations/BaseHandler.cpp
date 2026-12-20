#include "GameCore/Player/Operations/BaseHandler.hpp"
#include "GameCore/Player/Operations/Request.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x26a4db0
bool GameCore::Player::Operations::BaseHandler::CanBeInterrupted() const {
    return false;
}

// Linux XP2 RVA 0x2b56010
bool GameCore::Player::Operations::BaseHandler::Deactivate() {
    return true;
}

// Linux XP2 RVA 0x2b56090
void GameCore::Player::Operations::BaseHandler::Start() {
}
