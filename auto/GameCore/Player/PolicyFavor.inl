#pragma once
#include "GameCore/Player/PolicyFavor.hpp"
namespace GameCore::Player {
inline PolicyFavor::PolicyFavor()
    : m_ePolicy(PolicyTypes(-1)), m_iFavorPerTurn(0) {}
}
