#pragma once

#include "Data/TypedVariant.hpp"

#include <cstdint>
#include <memory>


namespace GameCore::Definition {
using Property = ::Data::TypedVariant;

struct PropertyMap : Data::TypedVariantVectorMap {
    explicit PropertyMap(PropertyManager* manager);
    PropertyManager* manager;
    virtual ~PropertyMap() = default;
    [[nodiscard]] virtual const Property* FindProperty(std::uint32_t id) const;
    [[nodiscard]] virtual const Property& GetProperty(std::uint32_t id) const;
};

class IProperties {
public:
    IProperties();
    virtual ~IProperties();
    static void* operator new(std::size_t size);
    static void operator delete(void* storage) noexcept;
    static void operator delete(IProperties*, std::destroying_delete_t) noexcept;
    [[nodiscard]] const Property& GetProperty(std::uint32_t id) const;
    [[nodiscard]] const Property* FindProperty(std::uint32_t id) const;

private:
    // Only simulator catalogs stored by value need independent property copies.
    friend struct Boost;
    friend struct Civic;
    friend struct Project;
    friend struct Technology;
    friend struct Building_XP2;
    friend struct GameSpeed;
    friend struct Governor;
    friend struct Improvement_XP2;
    friend struct Resource_Consumption;
    friend struct StartEra;
    friend struct UnitOperation;
    IProperties(const IProperties&);
    IProperties& operator=(const IProperties&);

protected:
    IProperties(IProperties&&) noexcept = default;
    IProperties& operator=(IProperties&&) noexcept = default;
    std::unique_ptr<PropertyMap> m_pkProperties;

public:
    void _ResolveProperties(Database::IDatabaseQuery1 * pQuery, const char * szKeyName);
};

// Copyable simulator views share the properties of the definition they reference.
void ResolveViewProperties(std::shared_ptr<IProperties>&, Database::IDatabaseQuery1*, const char*);
} // namespace GameCore::Definition
