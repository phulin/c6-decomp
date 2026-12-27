#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/Property.hpp"
#include "GameCore/Definition/PropertyMap.hpp"
#include "uint.hpp"

namespace GameCore::Definition {

class IProperties {
protected:
    GameCore::Definition::PropertyMap * m_pkProperties;
public:
    // XP2 declaration 0x26411d0
    IProperties();
    // XP2 declaration 0x26411f0
    // XP2 declaration 0x2641210
    virtual ~IProperties();
    // XP2 declaration 0x2641230
    const GameCore::Definition::Property & GetProperty(uint hID) const;
    // XP2 declaration 0x2641250
    const GameCore::Definition::Property * FindProperty(uint hID) const;
protected:
    // XP2 declaration 0x2641270
    void _ResolveProperties(::Database::IDatabaseQuery1 * pQuery, const char * szKeyName);
};

} // namespace GameCore::Definition
