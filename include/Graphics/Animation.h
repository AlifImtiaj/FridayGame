#pragma once
#include "Core/Timer.h"

namespace Friday {
class Animation {
private:
    Timer m_timer;
    int m_frameCount;

public:
    Animation();
    Animation(int frameCount, float length);

    float GetLength() const { return m_timer.GetLength(); }
    int CurrentFrame() const;

    void Step(float deltaTime);
    
    void Reset() { m_timer.Reset(); }

};
}