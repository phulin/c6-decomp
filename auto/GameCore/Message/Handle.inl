#pragma once
#include "GameCore/Message/Handle.hpp"
namespace GameCore::Message {
inline std::size_t Handle::get() const { return m_handle; }
}
