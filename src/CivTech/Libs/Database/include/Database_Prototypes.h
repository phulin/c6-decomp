#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database {

enum OpenFlags { OPEN_READONLY = 1, OPEN_READWRITE = 2, OPEN_CREATE = 4, OPEN_NOMUTEX = 32768, OPEN_FULLMUTEX = 65536, OPEN_URI = 64, };

} // namespace Database

namespace Database {

enum LogTypes { TYPE_MESSAGE = 0, TYPE_WARNING = 1, TYPE_ERROR = 2, };

} // namespace Database

namespace Database {

enum class ColumnTypes : int { COLTYPE_NULL = 5, COLTYPE_INT = 1, COLTYPE_REAL = 2, COLTYPE_TEXT = 3, COLTYPE_BOOL = 6, };

} // namespace Database
