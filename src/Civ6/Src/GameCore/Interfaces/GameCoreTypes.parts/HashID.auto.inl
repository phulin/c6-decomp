#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
namespace GameCore {
inline bool HashID::IsIndex() const { return ID <= MAX_INDEX; }
}
namespace GameCore {
inline HashID::HashID(uint id) : ID(id) {}
}
namespace GameCore {
inline HashID::HashID(int id) : ID(static_cast<uint>(id)) {}
}
namespace GameCore {
inline bool HashID::IsHash() const { return ID > MAX_INDEX; }
}
namespace GameCore {
inline void HashID::SetInvalid() { ID = UINT32_MAX; }
}
namespace GameCore {
inline bool HashID::IsValid() const { return ID != UINT32_MAX; }
}
namespace GameCore {
inline HashID::operator uint() const { return ID; }
}
