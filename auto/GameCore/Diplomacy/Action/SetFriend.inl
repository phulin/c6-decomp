#pragma once
#include "GameCore/Diplomacy/Action/SetFriend.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Diplomacy::Action {
inline SetFriend::SetFriend(Types::Type eType)
    : Instance(eType), m_bState(false), m_bStopAsking(false) {}
}
