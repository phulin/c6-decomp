#pragma once

#include "Libraries.hpp"

namespace Database {

enum OpenFlags { OPEN_READONLY = 1, OPEN_READWRITE = 2, OPEN_CREATE = 4, OPEN_NOMUTEX = 32768, OPEN_FULLMUTEX = 65536, OPEN_URI = 64, };

} // namespace Database
