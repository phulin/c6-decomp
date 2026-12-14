#pragma once

#include "xp2/types.hpp"
#include "GameCore/Unit/Reflection/Constants1.hpp"
#include "Data/typed_variant.hpp"
#include "GameCore/Unit/Reflection/Variants1.hpp"

namespace GameCore::Cache::Unit::EventStream {

enum class Command : int { CREATE = 0, DESTROY = 1, UPDATE = 2 };

// Linux XP2 RVA 0x27ffae0 (implicit default constructor)
// Linux XP2 RVA 0x27ffb90 (implicit destructor)
// Linux XP2 RVA 0x2800130 (implicit move constructor)
// Linux XP2 RVA 0x2800830 (implicit copy constructor)
class Entry {
public:
    GameCore::Cache::Unit::EventStream::Command m_eCommand;  // 0x0
    GameCore::Unit::Reflection::Constants1 m_kConstants;  // 0x4
    GameCore::Unit::Reflection::Variants1 m_kVariants;  // 0x10
    ::Data::TypedVariantMap m_kProperties;  // 0xc8
    unsigned int m_uiMapLayer;  // 0x120
};

} // namespace GameCore::Cache::Unit::EventStream
