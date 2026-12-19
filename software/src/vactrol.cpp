#include "vactrol.h"
#include <math.h>

Vactrol::Vactrol() 
  : m_state(0.0f), m_target(0.0f), m_alphaAtk(0.1f), m_alphaRel(0.01f), 
    m_shape(1.5f), m_sampleRate(31250.0f) {}

void Vactrol::begin(float sampleRate, float tauAtk, float tauRel, float shape){
  m_sampleRate = sampleRate;
  m_shape = shape;
  setTaus(tauAtk, tauRel);
}

void Vactrol::setTaus(float tauAtk, float tauRel){
  // Evitar división por cero
  if (tauAtk <= 0.0f) tauAtk = 0.0001f;
  if (tauRel <= 0.0f) tauRel = 0.0001f;
  
  // Cálculo de coeficientes asimétricos
  m_alphaAtk = 1.0f - expf(-1.0f / (m_sampleRate * tauAtk));
  m_alphaRel = 1.0f - expf(-1.0f / (m_sampleRate * tauRel));
}

void Vactrol::setTarget(float v){
    // Clamp manual (más rápido que fmin/fmax en algunos casos)
    m_target = (v < 0.0f) ? 0.0f : (v > 1.0f ? 1.0f : v);
}

float Vactrol::process(){
  // 1. Aplicar asimetría: El vactrol "se apaga" más lento de lo que "se enciende"
  float alpha = (m_target > m_state) ? m_alphaAtk : m_alphaRel;
  
  m_state += (m_target - m_state) * alpha;

  // 2. Shaping optimizado
  if (m_shape == 1.0f) return m_state;
  if (m_shape == 2.0f) return m_state * m_state; // Mucho más rápido que powf
  
  return powf(m_state, m_shape);
}

float Vactrol::processISR(){
  // Aplicamos la misma lógica de asimetría pero sin el powf costoso
  float alpha = (m_target > m_state) ? m_alphaAtk : m_alphaRel;
  m_state += (m_target - m_state) * alpha;
  
  // En el ISR del ESP32-S3, una multiplicación simple es segura y da carácter
  if (m_shape == 2.0f) return m_state * m_state;
  
  return m_state;
}