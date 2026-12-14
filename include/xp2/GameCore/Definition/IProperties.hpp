#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class IProperties {
protected:
    // XP2 declaration 0x2641270
    void _ResolveProperties(Database::IDatabaseQuery1 * pQuery, const char * szKeyName);
private:
    GameCore::Definition::PropertyMap * m_pkProperties;  // 0x8
};

} // namespace xp2::GameCore::Definition
