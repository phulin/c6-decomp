#pragma once

#include "xp2/types.hpp"

#include <cstdint>
#include <memory>

namespace c6::plot_yield { struct Property; }

namespace GameCore::Definition {
using Property = c6::plot_yield::Property;

struct PropertyMap {
    virtual ~PropertyMap() = default;
    [[nodiscard]] virtual const Property* FindProperty(std::uint32_t id) const = 0;
    [[nodiscard]] virtual const Property& GetProperty(std::uint32_t id) const = 0;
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

protected:
    std::unique_ptr<PropertyMap> m_pkProperties;

public:
    // XP2 declaration 0x2641270
    void _ResolveProperties(Database::IDatabaseQuery1 * pQuery, const char * szKeyName);
};
}
