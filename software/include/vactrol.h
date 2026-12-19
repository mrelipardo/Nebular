#ifndef VACTROL_H
#define VACTROL_H

#include <math.h>

class Vactrol {
private:
    float m_state;
    float m_target;
    float m_alphaAtk; 
    float m_alphaRel; 
    float m_shape;
    float m_sampleRate;

public:
    Vactrol();
    void begin(float sampleRate = 31250.0f, float tauAtk = 0.01f, float tauRel = 0.15f, float shape = 1.5f);
    void setTaus(float tauAtk, float tauRel);
    void setTarget(float v);
    float process();
    float processISR();
};

#endif
