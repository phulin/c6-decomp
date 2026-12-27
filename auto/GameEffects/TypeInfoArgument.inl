#pragma once
#include "GameEffects/TypeInfoArgument.hpp"
namespace GameEffects {
inline TypeInfoArgument::~TypeInfoArgument() = default;
}
namespace GameEffects {
inline const char* TypeInfoArgument::GetName() const { return m_Name.c_str(); }
}
namespace GameEffects {
inline const char* TypeInfoArgument::GetCommonName() const { return m_CommonName.c_str(); }
}
namespace GameEffects {
inline const char* TypeInfoArgument::GetDescription() const { return m_Description.c_str(); }
}
namespace GameEffects {
inline const char* TypeInfoArgument::GetArgumentType() const { return m_ArgumentType.c_str(); }
}
namespace GameEffects {
inline const char* TypeInfoArgument::GetDefaultValue() const { return m_DefaultValue.c_str(); }
}
namespace GameEffects {
inline bool TypeInfoArgument::HasDefaultValue() const { return !m_DefaultValue.empty(); }
}
namespace GameEffects {
inline TypeInfoArgument& TypeInfoArgument::IsRequired() { m_Required = true; return *this; }
}
namespace GameEffects {
inline bool TypeInfoArgument::GetIsRequired() const { return m_Required; }
}
namespace GameEffects {
inline const char* TypeInfoArgument::GetMinValue() const { return m_MinValue.c_str(); }
}
namespace GameEffects {
inline const char* TypeInfoArgument::GetMaxValue() const { return m_MaxValue.c_str(); }
}
namespace GameEffects {
inline const char* TypeInfoArgument::GetDatabaseKind() const { return m_DatabaseKind.c_str(); }
}
