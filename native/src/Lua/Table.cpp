#include "Lua/Table.inl"

// Linux XP2 RVA 0x27755a0
Lua::Table::~Table() = default;

// Field conversions used by GameCore::Lua::Utility::GetNumberOrHash (0x2ce8360).
template Lua::Table::Field::operator unsigned int() const;
template Lua::Table::Field::operator const char*() const;
