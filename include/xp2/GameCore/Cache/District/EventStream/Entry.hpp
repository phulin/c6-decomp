#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::District::EventStream {

class Entry {
public:
    // XP2 declaration 0x27264b0
    Entry();
    // XP2 declaration 0x2726540
    ~Entry();
    // XP2 declaration 0x2726b20
    Entry(GameCore::Cache::District::EventStream::Entry &&);
    // XP2 declaration 0x27274b0
    Entry(const GameCore::Cache::District::EventStream::Entry &);
private:
    GameCore::Cache::District::EventStream::Command m_eCommand;  // 0x0
    xp2::Type<"GameCore::District::Reflection::Constants1"> m_kConstants;  // 0x4
    xp2::Type<"GameCore::District::Reflection::Variants1"> m_kVariants;  // 0x18
};

} // namespace xp2::GameCore::Cache::District::EventStream
