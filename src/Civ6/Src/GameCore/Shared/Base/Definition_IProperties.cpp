#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition {

class PropertyManagerAccessor {
protected:
    GameCore::Definition::PropertyManager * m_pkPropertyManager;
public:
    // XP2 declaration 0x2641510
    PropertyManagerAccessor();
    // XP2 declaration 0x2641140
    ~PropertyManagerAccessor();
    // XP2 declaration 0x2641150
    GameCore::Definition::PropertyManager * Get();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
namespace GameCore::Definition {
inline PropertyManagerAccessor::PropertyManagerAccessor() : m_pkPropertyManager(nullptr) {}
}
namespace GameCore::Definition {
inline PropertyManagerAccessor::~PropertyManagerAccessor() { delete m_pkPropertyManager; }
}

#include <cstring>
#include "CivTech/Libs/String/Common/String_Buffer.h"

namespace Platform {
int strcmp(const char*, const char*);
double strtod(const char*, char**);
long strtol(const char*, char**, int);
}

namespace GameCore::Definition {

static ::Data::TypedVariant ms_kEmptyVariant;
static PropertyManagerAccessor ms_kProperyManagerAccessor;

// Linux XP2 RVA 0x2641480
static bool IsNumber(const char* text, bool* isFloat) {
    const std::size_t length = String::Length(text);
    bool point = false;
    for (std::size_t i = 0; i < length; ++i) {
        const char c = text[i];
        if (!point && c == '.') point = true;
        else if (i == 0 && (c == '+' || c == '-')) continue;
        else if (c < '0' || c > '9') return false;
    }
    *isFloat = point;
    return true;
}

// Linux XP2 RVA 0x2641230
const GameCore::Definition::Property& IProperties::GetProperty(uint hID) const {
    return m_pkProperties ? m_pkProperties->GetVariant(hID) : ms_kEmptyVariant;
}

// Linux XP2 RVA 0x2641270
void IProperties::_ResolveProperties(::Database::IDatabaseQuery1* pQuery,
                                    const char* szKeyName) {
    if (!szKeyName || !*szKeyName) return;

    pQuery->Bind(1, szKeyName, true);
    while (pQuery->Step()) {
        const char* szType = pQuery->GetText(0);
        const char* szValue = pQuery->GetText(1);
        if (!szType || !szValue) continue;

        if (!m_pkProperties) {
            m_pkProperties = new (Platform::GetMemBlockType(),
                C6_SRC_SHARED_BASE("Definition_IProperties.cpp"),
                123, 51, 0) ::Data::TypedVariantVectorMap(ms_kProperyManagerAccessor.Get());
        }

        const uint hID = m_pkProperties->GetManager()->RegisterKey(szType);
        if (Platform::strcmp(szValue, "true") == 0) {
            m_pkProperties->SetVariant(hID, true);
        } else if (Platform::strcmp(szValue, "false") == 0) {
            m_pkProperties->SetVariant(hID, false);
        } else {
            bool isFloat = false;
            if (IsNumber(szValue, &isFloat)) {
                if (isFloat) {
                    m_pkProperties->SetVariant(hID, static_cast<float>(Platform::strtod(szValue, nullptr)));
                } else {
                    m_pkProperties->SetVariant(hID, static_cast<int>(Platform::strtol(szValue, nullptr, 10)));
                }
            } else {
                m_pkProperties->SetVariant(hID, szValue);
            }
        }
    }

    pQuery->Reset();
}

IProperties::IProperties() : m_pkProperties(nullptr) {}
}
namespace GameCore::Definition {
IProperties::~IProperties() { delete m_pkProperties; }
}
namespace GameCore::Definition {
const GameCore::Definition::Property* IProperties::FindProperty(uint hID) const {
    return m_pkProperties ? m_pkProperties->FindVariant(hID) : nullptr;
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2641150
PropertyManager * PropertyManagerAccessor::Get() {
    if (!m_pkPropertyManager) {
        m_pkPropertyManager = new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE("Definition_IProperties.cpp"),
            30, 51, 0) PropertyManager();
    }
    return m_pkPropertyManager;
}

} // namespace GameCore::Definition
