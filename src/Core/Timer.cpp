#include "Core/Timer.h"

namespace Friday {
Timer::Timer(float length) : m_length(length), m_time(0), m_timeout(false) {
}

void Timer::Step(float deltaTime) {
    m_time += deltaTime;
    if (m_time >= m_length) {
        m_time -= m_length;
        m_timeout = true;
    }
}
}