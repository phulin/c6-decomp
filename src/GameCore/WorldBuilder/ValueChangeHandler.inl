#pragma once

#include "GameCore/WorldBuilder/ValueChangeHandler.hpp"

namespace GameCore::WorldBuilder {

// Linux XP2 RVA 0x2d757a0
inline bool ValueChangeHandler::SetOriginal(const GameCore::Player::ComponentID&, ValueEntry&) { return true; }

// Linux XP2 RVA 0x2d757b0
inline bool ValueChangeHandler::SetTarget(const GameCore::Player::ComponentID&, const ValueEntry&) { return true; }

// Linux XP2 RVA 0x2d5af20
inline ValueChangeHandler::ValueChangeHandler(ChangedObjects* pkChangedObjects) : m_pkChangedObjects(pkChangedObjects) {}

// Linux XP2 RVA 0x2d5ccd0
inline bool ValueChangeHandler::Validate(const GameCore::Player::ComponentID&, const char*) { return true; }

// Linux XP2 RVA 0x2d5cce0
// Linux XP2 RVA 0x2d757c0
inline ValueChangeHandler::~ValueChangeHandler() {}

// Linux XP2 RVA 0x2d5de60
inline bool ValueChangeHandler::Validate(const GameCore::Player::ComponentID&, uint) { return true; }

} // namespace GameCore::WorldBuilder
