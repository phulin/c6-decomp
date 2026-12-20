#include "GameCore/Stopwatch.hpp"

// Linux XP2 RVA 0x2b5cb20
void GameCore::Stopwatch::SetMessage(const char * value) { this->m_szMessage = value; }

// Linux XP2 RVA 0x2b5cb30
void GameCore::Stopwatch::SetData0(int value) { this->m_iData0 = value; }
