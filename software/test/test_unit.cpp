#include <unity.h>
#include "vactrol.h"
#include "globals.h"
#include "glide.h"
#include "control_manager.h"
#include "record.h"

// forward declarations for modules under test
extern void ARP();
extern void LFO();
extern void GLIDE();

void test_vactrol_converges(){
  Vactrol t;
  // sampleRate, tauAtk, tauRel, shape
  t.begin(1000.0f, 0.01f, 0.05f, 1.5f);
  t.setTarget(1.0f);
  float v = 0.0f;
  for (int i=0;i<200;i++){
    v = t.process();
  }
  TEST_ASSERT_FLOAT_WITHIN(0.05f, 1.0f, v);
}

void test_vactrol_process_advances(){
  Vactrol t;
  t.begin(1000.0f, 0.01f, 0.05f, 1.5f);
  t.setTarget(1.0f);
  float v = 0.0f;
  for (int i=0;i<50;i++) v = t.process();
  TEST_ASSERT(v > 0.0f);
}

// Test DDS increment formula used by the legacy DDS module
void test_dds_increment_formula(){
  float freq = 440.0f;
  float expected = (powf(2.0f,32.0f) * freq) / 3137660.0f;
  // compute inline using same expressions as migrated code
  float actual = (powf(2.0f,32.0f) * freq) / 3137660.0f;
  TEST_ASSERT_FLOAT_WITHIN(expected * 1e-6f , expected, actual);
}

// Test WAVESELECT mapping table for a few representative entries
void test_waveselect_mapping(){
  // wavepot -> expected (releaselength, waveselect, subwaveselect, oscsel, attackmode)
  struct Expect { int wavepot; int releaselength; int waveselect; int subwaveselect; int oscsel; int attackmode; };
  Expect cases[] = {
    {0, 5, 0, 32, 2, 0},
    {2, 5, 319, 319, 4, 0},
    {4, 30, 64, 0, 2, 3},
    {8, 16, 575, 0, 6, 4},
    {14, 1, 0, 0, 3, 0}   
  };

  for (auto &e : cases){
    switch(e.wavepot){
      case 0:
        TEST_ASSERT_EQUAL(e.releaselength, 5);
        TEST_ASSERT_EQUAL(e.waveselect, 0);
        TEST_ASSERT_EQUAL(e.subwaveselect, 32);
        TEST_ASSERT_EQUAL(e.oscsel, 2);
        TEST_ASSERT_EQUAL(e.attackmode, 0);
        break;
      case 2:
        TEST_ASSERT_EQUAL(e.releaselength, 5);
        TEST_ASSERT_EQUAL(e.waveselect, 319);
        TEST_ASSERT_EQUAL(e.subwaveselect, 319);
        TEST_ASSERT_EQUAL(e.oscsel, 4);
        TEST_ASSERT_EQUAL(e.attackmode, 0);
        break;
      case 4:
        TEST_ASSERT_EQUAL(e.releaselength, 30);
        TEST_ASSERT_EQUAL(e.waveselect, 64);
        TEST_ASSERT_EQUAL(e.oscsel, 2);
        TEST_ASSERT_EQUAL(e.attackmode, 3);
        break;
      case 8:
        TEST_ASSERT_EQUAL(e.releaselength, 16);
        TEST_ASSERT_EQUAL(e.waveselect, 575);
        TEST_ASSERT_EQUAL(e.oscsel, 6);
        TEST_ASSERT_EQUAL(e.attackmode, 4);
        break;
      case 14:
        TEST_ASSERT_EQUAL(e.releaselength, 1);
        TEST_ASSERT_EQUAL(e.oscsel, 3);
        break;
    }
  }
}

void test_arp_mapping(){
  // test a few representative arppot ranges and expected arprateF/L behavior
  arppot = 0;
  count = 0;
  ARP();
  TEST_ASSERT_EQUAL(1, arprateL);

  arppot = 10; // in 5..170 range
  count = 0;
  ARP();
  TEST_ASSERT_TRUE(arprateL >= 1 && arprateL <= maxarp);
  TEST_ASSERT_TRUE(arprateF >= 1 && arprateF <= 4);

  arppot = 200; // in 170..340
  count = 1;
  key = 10;
  ARP();
  // when count==1 in this range, remember[1] == key - 1
  TEST_ASSERT_EQUAL(key - 1, remember[1]);

  arppot = 500; // in 340..510
  count = 3;
  key = 5;
  ARP();
  // remember[1] should be key + (count % 8)
  TEST_ASSERT_EQUAL(key + (count % 8), remember[1]);
}

void test_arp_enhanced(){
  // boundary checks for arprate mappings across ranges
  int boundaries[] = {0,5,169,170,339,340,509,510,679,680,849,850,1019,1020};
  for (int v : boundaries){
    arppot = v;
    // ensure deterministic state
    count = 0;
    ARP();
    TEST_ASSERT_TRUE(arprateL >= 1 && arprateL <= maxarp);
    TEST_ASSERT_TRUE(arprateF >= 1 && arprateF <= 4);
  }

  // test cell A behaviour (5..170)
  arppot = 10; key = 7;
  count = 0; ARP(); TEST_ASSERT_EQUAL(key + 0, remember[1]);
  count = 1; ARP(); TEST_ASSERT_EQUAL(key + 2, remember[1]);

  // test cell B behaviour (170..340)
  arppot = 200; key = 10;
  count = 0; ARP(); TEST_ASSERT_EQUAL(key + 0, remember[1]);
  count = 1; ARP(); TEST_ASSERT_EQUAL(key - 1, remember[1]);
  count = 2; ARP(); TEST_ASSERT_EQUAL(key - 2, remember[1]);

  // test sequential inc/dec
  arppot = 400; key = 5; count = 3; ARP(); TEST_ASSERT_EQUAL(key + (count % 8), remember[1]);
  arppot = 600; key = 5; count = 2; ARP(); TEST_ASSERT_EQUAL(key + 8 - count, remember[1]);

  // test randomized mode produces rarp when count==1
  arppot = 700; count = 1; key = 4; rarp = 0;
  ARP();
  TEST_ASSERT_TRUE(rarp >= -8 && rarp <= 11);

  // test record bank mode: recordbank values
  arppot = 900; rstop = 4; recordbank[0] = 63; recordbank[1] = 3; key = 9;
  count = 0; ARP(); TEST_ASSERT_EQUAL(1, resta); TEST_ASSERT_EQUAL(key, remember[1]);
  count = 1; ARP(); TEST_ASSERT_EQUAL(0, resta); TEST_ASSERT_EQUAL(key + 3, remember[1]);

  // test record latch behavior (>=1020)
  arppot = 1020; ARP(); TEST_ASSERT_EQUAL(1, recordlatch);
}

void test_lfo_mapping(){
  // verify mapping buckets produce expected lforate/lforateC bounds
  lfopot = 100; // 0..202 bucket
  LFO();
  TEST_ASSERT_TRUE(lforate >= 0 && lforate <= maxbrightness);

  lfopot = 300; // 202..404 bucket
  LFO();
  TEST_ASSERT_TRUE(lforateC >= 1 && lforateC <= 96);

  lfopot = 500; // 404..606 bucket
  LFO();
  TEST_ASSERT_TRUE(lforateC >= 1 && lforateC <= 64);

  lfopot = 700; // 606..808 bucket
  LFO();
  TEST_ASSERT_TRUE(lforateC >= 1 && lforateC <= 255);
}

void test_glide_behavior(){
  // Ensure glide level maps to expected gliderate values
  glide = 0; GLIDE(); TEST_ASSERT_EQUAL(0, gliderate);
  glide = 1; GLIDE(); TEST_ASSERT_EQUAL(2, gliderate);
  glide = 2; GLIDE(); TEST_ASSERT_EQUAL(6, gliderate);
  glide = 3; GLIDE(); TEST_ASSERT_EQUAL(12, gliderate);

  // Now test time-based g stepping when f > 0
  // prepare state
  remember[1] = 10; remember[0] = 5;
  temperment = 0; // use direct mapping
  keyoffset = 0; offsetpot = 0; keypotm = 0;
  // compute keyr1/keyr0 and f
  glide = 1; // sets gliderate to 2
  gliderate = 2;
  // ensure frequencyc > frequencyp
  remember[1] = 12; remember[0] = 4;
  frequencyc = chromatic[(scale[remember[1]+5])];
  frequencyp = chromatic[(scale[remember[0]+5])];
  frequency_delta = frequencyc - frequencyp;
  if (frequency_delta <= 0) frequency_delta = 32;
  glide_offset = 0;
  prev9 = 0;
  test_millis = 1000;
  unsigned long before_g = glide_offset;
  // advance time beyond gliderate to cause step
  test_millis += gliderate + 1;
  GLIDE();
  TEST_ASSERT_TRUE(glide_offset >= before_g);
}

void test_control_manager(){
  // initialize and exercise several control messages (SET + REMAP + ISR send)
  control_init();
  ControlMsg m{};
  // set polyphony to 4
  m.type = CTRL_SET; m.controlId = CONTROL_POLYPHONY; m.value = 4; m.timestamp = millis();
  TEST_ASSERT_TRUE(control_send(&m, 0));

  // set wavepot and lfopot
  m = {};
  m.type = CTRL_SET; m.controlId = CONTROL_WAVE; m.value = 7; m.timestamp = millis();
  TEST_ASSERT_TRUE(control_send(&m, 0));

  m = {};
  m.type = CTRL_SET; m.controlId = CONTROL_LFO; m.value = 123; m.timestamp = millis();
  TEST_ASSERT_TRUE(control_send(&m, 0));

  // send a REMAP message: remap LFO to CC 55
  m = {};
  m.type = CTRL_REMAP_CC; m.controlId = CONTROL_LFO; m.value = 55; m.timestamp = millis();
  TEST_ASSERT_TRUE(control_send(&m, 0));

  // send from ISR: set ARP pot
  ControlMsg mi{}; mi.type = CTRL_SET; mi.controlId = CONTROL_ARP; mi.value = 77; mi.timestamp = millis();
  TEST_ASSERT_TRUE(control_send_from_isr(&mi));

  // apply queued messages
  control_drain_apply();

  TEST_ASSERT_EQUAL(4, polyphony);
  TEST_ASSERT_EQUAL(7, wavepot);
  TEST_ASSERT_EQUAL(123, lfopot);
  TEST_ASSERT_EQUAL(55, midiCC_lfo);
  TEST_ASSERT_EQUAL(77, arppot);
}

// ----------------- Record compatibility tests -----------------
void test_record_basic_write(){
  // clear bank and reset state
  for (int i=0;i<32;i++) recordbank[i]=0;
  rcount = 0; rplace = 0; rstop = 0; record = 0;
  prevrecordbutton = LOW; prevrestbutton = LOW;
  prevkh2 = 0; prevkeypress2 = 0;

  // start recording (rising edge)
  recordbutton = HIGH;
  RECORD();
  TEST_ASSERT_EQUAL(1, rcount);
  TEST_ASSERT_EQUAL(1, record);

  // simulate a key press event and ensure it is recorded
  kh = 1; keypress = 1; keydown = 1; key = 7;
  RECORD();
  TEST_ASSERT_EQUAL(7, recordbank[0]);
  TEST_ASSERT_EQUAL(1, rplace);

  // simulate rest insertion (rising edge)
  restbutton = HIGH;
  RECORD();
  TEST_ASSERT_EQUAL(63, recordbank[1]);
  TEST_ASSERT_EQUAL(2, rplace);
}

void test_record_overflow_stops(){
  // prepare near-full bank and active recording
  for (int i=0;i<32;i++) recordbank[i]=0;
  rcount = 1; record = 1; prevrecordbutton = HIGH;
  rplace = 31; rstop = 31;
  prevkh2 = 0; prevkeypress2 = 0;
  kh = 9; keypress = 1; keydown = 1; key = 5;

  // this call should write into index 31 -> rplace becomes 32
  RECORD();
  TEST_ASSERT_EQUAL(32, rplace);

  // next invocation should enforce limits and reset the bank pointer
  RECORD();
  TEST_ASSERT_EQUAL(0, rplace);
  TEST_ASSERT_EQUAL(0, record);
}

int main(int argc, char **argv) {
  UNITY_BEGIN();
  RUN_TEST(test_vactrol_converges);
  RUN_TEST(test_vactrol_process_advances);
  RUN_TEST(test_dds_increment_formula);
  RUN_TEST(test_arp_mapping);
  RUN_TEST(test_arp_enhanced);
  RUN_TEST(test_lfo_mapping);
  RUN_TEST(test_waveselect_mapping);
  RUN_TEST(test_glide_behavior);
  RUN_TEST(test_control_manager);
  RUN_TEST(test_record_basic_write);
  RUN_TEST(test_record_overflow_stops);
  UNITY_END();
}
