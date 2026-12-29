#include "Graphics/Animation.h"

namespace Friday {
Animation::Animation() : m_timer(0), m_frameCount(0) {}

Animation::Animation(int frameCount, float length) : m_timer(length), m_frameCount(frameCount) {
}
int Animation::CurrentFrame() const {
    return static_cast<int>(m_timer.GetTime() / m_timer.GetLength() * m_frameCount);
}
void Animation::Step(float deltaTime) {
    m_timer.Step(deltaTime);
}
}