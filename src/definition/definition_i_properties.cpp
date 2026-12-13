#include "c6/definition/definition_i_properties.hpp"
#include "c6/plot_yield.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x26411d0
IProperties::IProperties() = default;

// Linux XP2 RVA 0x26411f0
IProperties::~IProperties() = default;

void* IProperties::operator new(std::size_t size) { return ::operator new(size); }
void IProperties::operator delete(void* storage) noexcept { ::operator delete(storage); }

// Linux XP2 RVA 0x2641210
void IProperties::operator delete(IProperties* object, std::destroying_delete_t) noexcept {
    std::destroy_at(object);
    ::operator delete(object);
}

// Linux XP2 RVA 0x2641230
const Property& IProperties::GetProperty(std::uint32_t id) const {
    static const Property empty{};
    return m_pkProperties ? m_pkProperties->GetProperty(id) : empty;
}

// Linux XP2 RVA 0x2641250
const Property* IProperties::FindProperty(std::uint32_t id) const {
    return m_pkProperties ? m_pkProperties->FindProperty(id) : nullptr;
}

} // namespace GameCore::Definition

#if 0 // XP2 scaffold
// GameCore::Definition::IProperties
// XP2 pending 0x2641270
void GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1 * pQuery, const char * szKeyName) {
    throw "TODO: reconstruct 0x2641270";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::PropertyManagerAccessor
// XP2 pending 0x2641510
GameCore::Definition::PropertyManagerAccessor::PropertyManagerAccessor() {
    throw "TODO: reconstruct 0x2641510";
}
// XP2 pending 0x2641140
GameCore::Definition::PropertyManagerAccessor::~PropertyManagerAccessor() {
    throw "TODO: reconstruct 0x2641140";
}
// XP2 pending 0x2641150
GameCore::Definition::PropertyManager * GameCore::Definition::PropertyManagerAccessor::Get() {
    throw "TODO: reconstruct 0x2641150";
}
#endif // XP2 scaffold
