#pragma once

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

#if 0 // XP2 scaffold
// GameCore::Definition::IProperties
    // XP2 declaration 0x2641270
    void _ResolveProperties(Database::IDatabaseQuery1 * pQuery, const char * szKeyName);
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::PropertyManagerAccessor
namespace GameCore::Definition {
class PropertyManagerAccessor {
public:
    // XP2 declaration 0x2641510
    PropertyManagerAccessor();
    // XP2 declaration 0x2641140
    ~PropertyManagerAccessor();
    // XP2 declaration 0x2641150
    GameCore::Definition::PropertyManager * Get();
protected:
    GameCore::Definition::PropertyManager * m_pkPropertyManager;  // offset 0x0
};
}
#endif // XP2 scaffold
