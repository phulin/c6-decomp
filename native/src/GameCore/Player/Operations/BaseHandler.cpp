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

namespace GameCore::Player::Operations {

// Linux XP2 RVA 0x26a4d70
// Linux XP2 RVA 0x2b56080
BaseHandler::~BaseHandler() = default;

// Linux XP2 RVA 0x2b55fc0
BaseHandler::BaseHandler() : m_eOperationType(Types::INVALID), m_ePlayer(PlayerTypes::NO_PLAYER) {}

// Linux XP2 RVA 0x2b55fe0
void BaseHandler::Initialize(PlayerTypes ePlayer, const ParameterMap & kParameters) {
    m_ePlayer = ePlayer;
    m_kParameters = kParameters;
}

// Linux XP2 RVA 0x2b55ff0
void BaseHandler::Initialize(PlayerTypes ePlayer, const Request & kRequest) {
    m_ePlayer = ePlayer;
    m_kParameters = kRequest.GetParameters();
}

// Linux XP2 RVA 0x2b56020
bool BaseHandler::MakeRequest(PlayerTypes ePlayer, const ParameterMap & kParameters, Request * pkRequest) const {
    if (!pkRequest) return false;
    pkRequest->m_eType = GetType();
    return true;
}

// Linux XP2 RVA 0x2b56040
bool BaseHandler::Write(::Serialization::OStream & saveTo) const {
    return true;
}

// Linux XP2 RVA 0x2b56050
bool BaseHandler::Read(::Serialization::IStream & loadFrom) {
    return true;
}

// Linux XP2 RVA 0x2b56070
Types::TypeHash BaseHandler::GetType() const {
    return m_eOperationType;
}

} // namespace GameCore::Player::Operations
