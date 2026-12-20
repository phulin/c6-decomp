#include "FAutoArchiveHeader.hpp"

// Linux XP2 RVA 0x1fd0e10
uint64 FAutoArchiveHeader::GetID() const { return m_id; }

// Linux XP2 RVA 0x1fe5c50
void FAutoArchiveHeader::SetPriority(byte priority) { m_priority = priority; }
