#include "GameCore/Player/Operations/StartObserverMode.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Operations/Manager.hpp"
#include "GameCore/Player/Operations/Request.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Unit/Operations/FoundReligion.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Player::Operations {

// Linux XP2 RVA 0x2b5a590
GameCore::Player::Operations::BaseHandler * StartObserverMode::Create() { return new StartObserverMode; }

} // namespace GameCore::Player::Operations

namespace GameCore::Player::Operations {

// Linux XP2 RVA 0x2b5a600
StartObserverMode::~StartObserverMode() = default;

// Linux XP2 RVA 0x2b5a450
StartObserverMode::StartObserverMode() {
    m_eOperationType = Types::TypeHash::START_OBSERVER_MODE;
}

// Linux XP2 RVA 0x2b5a470
bool StartObserverMode::CanStart(bool bIsExclusionTest, ResultsType * pkResults) const {
    return true;
}

// Linux XP2 RVA 0x2b5a520
bool StartObserverMode::MakeRequest(PlayerTypes ePlayer, const ParameterMap & kParameters, Request * pkRequest) const {
    if (!pkRequest || !BaseHandler::MakeRequest(ePlayer, kParameters, pkRequest)) return false;
    pkRequest->EditParameters() = kParameters;
    return true;
}

// Linux XP2 RVA 0x2b5a570
bool StartObserverMode::Write(::Serialization::OStream & saveTo) const {
    return true;
}

// Linux XP2 RVA 0x2b5a580
bool StartObserverMode::Read(::Serialization::IStream & loadFrom) {
    return true;
}

} // namespace GameCore::Player::Operations
