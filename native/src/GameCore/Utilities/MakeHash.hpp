#pragma once

namespace Crypto { class CRC; }

namespace GameCore::Utilities {

const Crypto::CRC& GetLazyHasher();
unsigned int MakeHash(const char* name);

} // namespace GameCore::Utilities
