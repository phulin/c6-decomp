#pragma once

#include "Libraries.hpp"

#include "GameCore/Cache/District/EventStream/Command.hpp"
#include "GameCore/District/Reflection/Constants1.hpp"
#include "GameCore/District/Reflection/Variants1.hpp"

namespace GameCore::Cache::District::EventStream {

class Entry {
public:
    GameCore::Cache::District::EventStream::Command m_eCommand;
    GameCore::District::Reflection::Constants1 m_kConstants;
    GameCore::District::Reflection::Variants1 m_kVariants;
};

} // namespace GameCore::Cache::District::EventStream
