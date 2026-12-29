#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariant; }

namespace GameCore::Definition {

using Property = ::Data::TypedVariant;

} // namespace GameCore::Definition

namespace Data { class TypedVariantKeyedContainer; }

namespace GameCore::Definition {

using PropertyMap = ::Data::TypedVariantKeyedContainer;

} // namespace GameCore::Definition

namespace Data { class TypedVariantManager; }

namespace GameCore::Definition {

using PropertyManager = ::Data::TypedVariantManager;

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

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
