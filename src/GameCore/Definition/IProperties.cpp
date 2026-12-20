#include "GameCore/Definition/IProperties.hpp"
#include "Database/Interfaces.hpp"
#include "GameCore/Definition/PropertyManagerAccessor.hpp"
#include "GameCore/Definition/Functions.hpp"

#include <cstdlib>
#include <cstring>

namespace GameCore::Definition {

// Linux XP2 RVA 0x26411d0
IProperties::IProperties() = default;

// Linux XP2 RVA 0x26411f0
IProperties::~IProperties() = default;

IProperties::IProperties(const IProperties& source) {
    if (source.m_pkProperties) m_pkProperties = std::make_unique<PropertyMap>(*source.m_pkProperties);
}

IProperties& IProperties::operator=(const IProperties& source) {
    if (this != &source) {
        m_pkProperties = source.m_pkProperties ? std::make_unique<PropertyMap>(*source.m_pkProperties) : nullptr;
    }
    return *this;
}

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


PropertyMap::PropertyMap(PropertyManager* owner) : manager(owner) {}

const Property& PropertyMap::GetProperty(std::uint32_t id) const { return GetVariant(id); }
const Property* PropertyMap::FindProperty(std::uint32_t id) const { return FindVariant(id); }

// Linux XP2 RVA 0x2641270
void IProperties::_ResolveProperties(Database::IDatabaseQuery1* query, const char* keyName) {
    if (!keyName || !*keyName) return;
    query->Bind(1, keyName, true);
    while (query->Step()) {
        const auto* name = query->GetText(0);
        const auto* value = query->GetText(1);
        if (!name || !value) continue;
        if (!m_pkProperties) {
            static PropertyManagerAccessor accessor;
            m_pkProperties = std::make_unique<PropertyMap>(accessor.Get());
        }
        const auto key = m_pkProperties->manager->RegisterKey(name);
        bool isFloat = false;
        if (std::strcmp(value, "true") == 0) m_pkProperties->SetVariant(key, true);
        else if (std::strcmp(value, "false") == 0) m_pkProperties->SetVariant(key, false);
        else if (!IsNumber(value, &isFloat)) m_pkProperties->SetVariant(key, value);
        else if (isFloat) m_pkProperties->SetVariant(key, static_cast<float>(std::strtod(value, nullptr)));
        else m_pkProperties->SetVariant(key, static_cast<std::int32_t>(std::strtol(value, nullptr, 10)));
    }
    query->Reset();
}

void ResolveViewProperties(std::shared_ptr<IProperties>& properties,
                           Database::IDatabaseQuery1* query, const char* keyName) {
    if (!keyName || !*keyName) return;
    if (!properties) properties = std::make_shared<IProperties>();
    properties->_ResolveProperties(query, keyName);
}

} // namespace GameCore::Definition
