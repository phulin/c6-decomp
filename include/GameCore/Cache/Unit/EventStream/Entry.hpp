#pragma once

#include "xp2/types.hpp"
#include "GameCore/Unit/Reflection/Constants1.hpp"
#include "Data/typed_variant.hpp"

namespace GameCore::Cache::Unit::EventStream {

class Entry {
public:
    // XP2 declaration 0x27ffae0
    Entry();
    // XP2 declaration 0x27ffb90
    ~Entry();
    // XP2 declaration 0x2800130
    Entry(GameCore::Cache::Unit::EventStream::Entry &&);
    // XP2 declaration 0x2800830
    Entry(const GameCore::Cache::Unit::EventStream::Entry &);
private:
    GameCore::Cache::Unit::EventStream::Command m_eCommand;  // 0x0
    GameCore::Unit::Reflection::Constants1 m_kConstants;  // 0x4
    xp2::Type<"GameCore::Unit::Reflection::Variants1"> m_kVariants;  // 0x10
    ::Data::TypedVariantMap m_kProperties;  // 0xc8
    unsigned int m_uiMapLayer;  // 0x120
};

} // namespace GameCore::Cache::Unit::EventStream
