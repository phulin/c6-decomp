#pragma once

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
namespace GameCore::Message {
inline std::size_t Handle::get() const { return m_handle; }
}
