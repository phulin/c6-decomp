#include "GameCore/Definition/PropertyManagerAccessor.hpp"
#include "Data/TypedVariantManager.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Definition/PropertyManagerAccessor.cpp.h"

namespace GameCore::Definition {





// Linux XP2 RVA 0x2641150
PropertyManager * PropertyManagerAccessor::Get() {
    if (!m_pkPropertyManager) {
        m_pkPropertyManager = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Definition_IProperties.cpp",
            30, 51, 0) PropertyManager();
    }
    return m_pkPropertyManager;
}

} // namespace GameCore::Definition
