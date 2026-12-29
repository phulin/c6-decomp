#pragma once
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
namespace GameEffects {
inline const char* TypeInfo::GetCommonName() const { return m_CommonName.c_str(); }
}
namespace GameEffects {
inline const char* TypeInfo::GetDescription() const { return m_Description.c_str(); }
}
namespace GameEffects {
inline const char* TypeInfo::GetTags() const { return m_Tags.c_str(); }
}
namespace GameEffects {
inline TypeInfo& TypeInfo::GameCapability(const char* value) {
    if (value) {
        if (!m_GameCapabilities.empty()) m_GameCapabilities.append(",");
        m_GameCapabilities.append(value);
    }
    return *this;
}
}
namespace GameEffects {
inline const char* TypeInfo::GetGameCapabilities() const { return m_GameCapabilities.c_str(); }
}
namespace GameEffects {
inline const char* TypeInfo::GetContextInterfaces() const { return m_ContextInterfaces.c_str(); }
}
namespace GameEffects {
inline const char* TypeInfo::GetSubjectInterfaces() const { return m_SubjectInterfaces.c_str(); }
}
namespace GameEffects {
inline const TypeInfo::ArgumentList& TypeInfo::GetArguments() const { return m_Arguments; }
}
