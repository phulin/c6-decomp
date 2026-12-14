#pragma once

#include "XP2/Types.hpp"
#include "GameCore/District/Reflection/Variants1.hpp"
#include "GameCore/District/Reflection/Constants1.hpp"

namespace GameCore::Cache::District::EventStream {

enum class Command : int { CREATE = 0, DESTROY = 1, UPDATE = 2 };

class Entry {
public:
    Entry();
    ~Entry();
    Entry(GameCore::Cache::District::EventStream::Entry &&);
    Entry(const GameCore::Cache::District::EventStream::Entry &);

    GameCore::Cache::District::EventStream::Command m_eCommand;  // 0x0
    GameCore::District::Reflection::Constants1 m_kConstants;  // 0x4
    GameCore::District::Reflection::Variants1 m_kVariants;  // 0x18
};

} // namespace GameCore::Cache::District::EventStream
