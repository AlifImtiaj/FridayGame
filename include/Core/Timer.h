#pragma once

namespace Friday
{
class Timer {
private:
    float m_length, m_time;
    bool m_timeout = false;
public:
    Timer(float length);
    void Step(float deltaTime);
    bool IsTimeout() const { return m_timeout; }
    float GetTime() const { return m_time; }
    float GetLength() const { return m_length; }
    void Reset() { m_time = 0; m_timeout = false;}
};
}