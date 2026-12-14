#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Reflection {

class ReflectionWriterManager {
public:
    // XP2 declaration 0x290d850
    ReflectionWriterManager();
    // XP2 declaration 0x290d860
    ~ReflectionWriterManager();
private:
    xp2::Type<"GameCore::Reflection::ReflectionWriterManager::WriterMap"> m_kWriters;  // 0x0
};

} // namespace xp2::GameCore::Reflection
