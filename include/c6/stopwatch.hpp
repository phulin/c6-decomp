#pragma once

#if 0 // XP2 scaffold
// GameCore::Stopwatch
namespace GameCore {
class Stopwatch {
private:
    enum  { DEFAULT_ID = 0, };
    using TimerValueType = double;
public:
    // XP2 declaration 0x2d520f0  stock constructor
    Stopwatch(const char * szMessage, const uint nID, const Types::IOPath * szLogFile, uint logFlags, bool bDisable, bool bShowNesting);
    // XP2 declaration 0x2d52180
    Stopwatch(double dtsecondsThreshold, const char * szMessage, const uint nID, const Types::IOPath * szLogFile, uint logFlags, bool bDisable, bool bShowNesting);
    // XP2 declaration 0x2d521d0
    Stopwatch(GameCore::Interfaces::ILogFile1 * pkLogFile, const char * szMessage, const uint nID, bool bDisable, bool bShowNesting);
    // XP2 declaration 0x2d52230
    Stopwatch(double dtsecondsThreshold, GameCore::Interfaces::ILogFile1 * pkLogFile, const char * szMessage, const uint nID, bool bDisable, bool bShowNesting);
    // XP2 declaration 0x2d52290
    ~Stopwatch();
    // XP2 declaration 0x2d52150
    void Start();
    // XP2 declaration 0x2d522b0
    void End();
    // XP2 declaration 0x2b5cb20
    void SetMessage(const char * szMessage);
    // XP2 declaration 0x2d525a0
    double GetDeltaInSeconds() const;
    // XP2 declaration 0x2a0d780
    void SetDisabled(bool bState);
    // No separate body
    void SetEnabled(bool);
    // No separate body
    void SetThreshold(double);
    // No separate body
    uint GetID() const;
    // No separate body
    void SetID(uint);
    // No separate body
    int GetData0() const;
    // XP2 declaration 0x2b5cb30
    void SetData0(int iData);
    // No separate body
    int GetData1() const;
    // No separate body
    void SetData1(int);
    // No separate body
    void SendEventOnCompletion(bool);
    // XP2 declaration 0x2d525b0
    static void SetGlobalDisabled(bool bState);
    // XP2 declaration 0x2d525c0
    static void SetGlobalEnabled(bool bState);
    // XP2 declaration 0x2d525e0
    static bool GetGlobalDisabled();
    // XP2 declaration 0x2d525f0  stock game-access
    static bool GetGlobalEnabled();
    // XP2 declaration 0x2d52600
    static GameCore::Stopwatch::TimerValueType PeekTimer();
    // XP2 declaration 0x2d52610
    static GameCore::Stopwatch::TimerValueType GetTimerDelta(double dFrom);
    // XP2 declaration 0x2d525d0
    static void SetLoggingDepth(int iDepth);
protected:
    // XP2 declaration 0x2d522f0
    void Log(const char * szMessage, double dtSeconds);
private:
    const char * m_szMessage;  // offset 0x0
    uint m_nID;  // offset 0x8
    const Types::IOPath * m_szLogFile;  // offset 0x10
    GameCore::Interfaces::ILogFile1 * m_pkLogFile;  // offset 0x18
    double m_dtseconds;  // offset 0x20
    double m_dtsecondsThreshold;  // offset 0x28
    uint m_logFlags;  // offset 0x30
    int m_nesting;  // offset 0x34
    int m_iData0;  // offset 0x38
    int m_iData1;  // offset 0x3c
    bool m_bStarted;  // offset 0x40
    bool m_bDisable;  // offset 0x41
    bool m_bShowNesting;  // offset 0x42
    bool m_bSendEvent;  // offset 0x43
    double m_dStartTime;  // offset 0x48
    static bool ms_bGlobalDisable;
    static int ms_iLoggingDepth;
};
}
#endif // XP2 scaffold
